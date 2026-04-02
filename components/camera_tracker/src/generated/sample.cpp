/*
 * Copyright (c) Huawei Technologies Co., Ltd.
 * Description: adsfi sample (recv DET1 -> print & forward @30Hz)
 */

#include "mdc/sample.h"

#include <functional>

// ==== 网络/IO ====
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>

#include <chrono>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace mdc {

// ============ DET1 协议常量 ============
static constexpr uint32_t kDET_MAGIC = 0x44455431u;  // 'DET1'
static constexpr uint16_t kDET_LISTEN_PORT = 1000;   // 与发送端一致

// ============ 辅助函数：创建非阻塞 listen fd ============
static int det_listen_nonblock(uint16_t port) {
  int fd = ::socket(AF_INET, SOCK_STREAM, 0);
  if (fd < 0) return -1;

  int yes = 1;
  ::setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;  // 0.0.0.0
  addr.sin_port = htons(port);
  if (::bind(fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
    ::close(fd);
    return -1;
  }
  if (::listen(fd, 1) < 0) {
    ::close(fd);
    return -1;
  }
  int flags = fcntl(fd, F_GETFL, 0);
  fcntl(fd, F_SETFL, flags | O_NONBLOCK);
  return fd;
}

Sample::Sample()
    : swcPtr_(std::make_unique<mdc::camera_track_base::CameraTrackBaseSwC>()),
      workFlag_(true) {}

Sample::~Sample() {
  if (workFlag_) {
    Stop();
  }
}

bool Sample::InitHandle() {
  SPL_LOG_SPACE::GetLoggerIns("SPL")->LogInfo()
      << "Some operations during initialization.";
  return true;
}

void Sample::StopHandle() {
  SPL_LOG_SPACE::GetLoggerIns("SPL")->LogInfo()
      << "Some operations during stopping";
  return;
}

bool Sample::Init() {
  // 加速 std::cout
  std::ios::sync_with_stdio(false);
  std::cout.tie(nullptr);

  SPL_LOG_SPACE::InitAppLogging();
  SPL_LOG_SPACE::InitLoggerCtx("SPL", "sample log contex");
  if (!swcPtr_) {
    SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
        << "Failed to create the SWC object.";
    return false;
  }
  swcPtr_->SetInitCallback([this]() -> bool { return this->InitHandle(); });
  swcPtr_->SetStopCallback([this]() { this->StopHandle(); });

  if (!swcPtr_->Init()) {
    SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
        << "SWC initialization failed.";
    return false;
  }
  return true;
}

void Sample::Run() {
  Object2dArrayIntfClientThreadPtr_ = std::make_unique<std::thread>(
      std::bind(&Sample::Object2dArrayIntfClientRun, this));
}

void Sample::Object2dArrayIntfClientRun() {
  if (!swcPtr_) {
    SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
        << "The swc object is empty.";
    return;
  }

  // 监听 DET1（非阻塞）
  int det_lfd = det_listen_nonblock(kDET_LISTEN_PORT);
  if (det_lfd < 0) {
    std::cout << "[DET] listen failed on :" << kDET_LISTEN_PORT
              << " errno=" << errno << '\n';
  } else {
    std::cout << "[DET] listening on 0.0.0.0:" << kDET_LISTEN_PORT << '\n';
  }
  int det_cfd = -1;

  // 精确接收 N 字节
  auto recv_exact = [](int fd, void* buf, size_t len) -> bool {
    auto* p = static_cast<uint8_t*>(buf);
    while (len > 0) {
      ssize_t n = ::recv(fd, p, len, 0);
      if (n < 0) {
        if (errno == EINTR) continue;
        if (errno == EAGAIN || errno == EWOULDBLOCK) continue;
        return false;
      }
      if (n == 0) return false;  // 对端关闭
      p += n;
      len -= static_cast<size_t>(n);
    }
    return true;
  };
  auto ntohf32 = [](uint32_t unet) -> float {
    uint32_t uhost = ntohl(unet);
    float f;
    std::memcpy(&f, &uhost, 4);
    return f;
  };

  // 下游端口
  const auto serverPorts = swcPtr_->GetObject2dArrayIntfServerVec();

  const auto PERIOD = std::chrono::milliseconds(33);
  auto next_tick = std::chrono::steady_clock::now() + PERIOD;

  // 最新一帧缓存
  std::shared_ptr<adsfi::Object2dArrayDataType> cached;
  bool cache_valid = false;

  // 为了少占 CPU 的 accept / poll 间隔
  const auto IDLE_SLEEP = std::chrono::milliseconds(5);

  while (workFlag_) {
    // —— 非阻塞 accept —— //
    if (det_lfd >= 0 && det_cfd < 0) {
      sockaddr_in peer{};
      socklen_t plen = sizeof(peer);
      det_cfd = ::accept(det_lfd, reinterpret_cast<sockaddr*>(&peer), &plen);
      if (det_cfd >= 0) {
        // 短超时，配合 recv_exact 防卡死
        timeval tv{0, 200000};  // 200ms
        ::setsockopt(det_cfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

        char ipbuf[64] = {0};
        ::inet_ntop(AF_INET, &peer.sin_addr, ipbuf, sizeof(ipbuf));
        std::cout << "[DET] accepted from " << ipbuf << ":"
                  << ntohs(peer.sin_port) << '\n';
      }
    }

    // —— 尝试从网络更新缓存（非阻塞：用 select 先看是否可读） —— //
    if (det_cfd >= 0) {
      fd_set rfds;
      FD_ZERO(&rfds);
      FD_SET(det_cfd, &rfds);
      timeval tv{0, 0};  // 立即返回（轮询）
      int rv = ::select(det_cfd + 1, &rfds, nullptr, nullptr, &tv);
      if (rv > 0 && FD_ISSET(det_cfd, &rfds)) {
        try {
          // 读头：8*4 + 32
          uint32_t h[8];
          char frame_id[32];
          if (!recv_exact(det_cfd, h, sizeof(h)))
            throw std::runtime_error("recv header failed");
          if (!recv_exact(det_cfd, frame_id, sizeof(frame_id)))
            throw std::runtime_error("recv frame_id failed");

          const uint32_t magic = ntohl(h[0]);
          const uint32_t ver = ntohl(h[1]);
          const uint32_t seq = ntohl(h[2]);
          const uint32_t sec = ntohl(h[3]);
          const uint32_t nsec = ntohl(h[4]);
          const uint32_t width = ntohl(h[5]);
          const uint32_t height = ntohl(h[6]);
          const uint32_t count = ntohl(h[7]);

          if (magic != kDET_MAGIC) throw std::runtime_error("bad magic");
          if (count > 5000) throw std::runtime_error("obj count too large");

          // 将 frame_id[32] 转成 std::string（去掉尾部 \0）
          std::string frameIdStr;
          {
            size_t len = 0;
            while (len < sizeof(frame_id) && frame_id[len] != '\0') {
              ++len;
            }
            frameIdStr.assign(frame_id, frame_id + len);
          }

          // 读每目标 24B（6×4 字节）
          std::vector<uint32_t> obj_buf(count * 6);
          for (uint32_t i = 0; i < count; ++i) {
            if (!recv_exact(det_cfd, &obj_buf[i * 6 + 0], 16))
              throw std::runtime_error("recv box failed");
            if (!recv_exact(det_cfd, &obj_buf[i * 6 + 4], 4))
              throw std::runtime_error("recv cls failed");
            if (!recv_exact(det_cfd, &obj_buf[i * 6 + 5], 4))
              throw std::runtime_error("recv conf failed");
          }

          // 组缓存
          auto msg = std::make_shared<adsfi::Object2dArrayDataType>();
          msg->header.seq = seq;
          msg->header.stamp.sec = static_cast<int32_t>(sec);
          msg->header.stamp.nsec = static_cast<int32_t>(nsec);
          // 这里把上一级传下来的 frameId 填进去
          msg->header.frameId =
              frameIdStr.empty() ? "camera_tracker" : frameIdStr;

          msg->object.reserve(count);
          for (uint32_t i = 0; i < count; ++i) {
            adsfi::Object2d o{};
            o.cls = static_cast<int>(ntohl(obj_buf[i * 6 + 4]));
            o.clsConfidence = ntohf32(obj_buf[i * 6 + 5]);
            o.rect2d.center.x = ntohf32(obj_buf[i * 6 + 0]);
            o.rect2d.center.y = ntohf32(obj_buf[i * 6 + 1]);
            o.rect2d.size.x = ntohf32(obj_buf[i * 6 + 2]);
            o.rect2d.size.y = ntohf32(obj_buf[i * 6 + 3]);
            msg->object.emplace_back(std::move(o));
          }

          // === 打印收到的 DET1 帧（带 frameId + 所有目标） ===
          {
            std::cout.setf(std::ios::fixed);
            std::cout << std::setprecision(4);

            std::cout << "\n======== [DET1 RX] frame ========\n";
            std::cout << "frameId : " << frameIdStr << "\n";
            std::cout << "magic   : 0x" << std::hex << magic << std::dec
                      << "\n";
            std::cout << "version : " << ver << "\n";
            std::cout << "seq     : " << seq << "\n";
            std::cout << "stamp   : " << sec << "s " << nsec << "ns\n";
            std::cout << "image   : " << width << " x " << height << "\n";
            std::cout << "count   : " << count << "\n";

            for (uint32_t i = 0; i < count; ++i) {
              const int cls = static_cast<int>(ntohl(obj_buf[i * 6 + 4]));
              const float conf = ntohf32(obj_buf[i * 6 + 5]);
              const float cx = ntohf32(obj_buf[i * 6 + 0]);
              const float cy = ntohf32(obj_buf[i * 6 + 1]);
              const float sx = ntohf32(obj_buf[i * 6 + 2]);
              const float sy = ntohf32(obj_buf[i * 6 + 3]);
              std::cout << "  - [" << frameIdStr << "] obj[" << i
                        << "]: cls=" << cls << " conf=" << conf << " center=("
                        << cx << "," << cy << ")"
                        << " size=(" << sx << "," << sy << ")\n";
            }
            std::cout << "=================================\n";
          }

          cached = std::move(msg);
          cache_valid = true;

        } catch (const std::exception& e) {
          std::cout << "[DET] recv/parse failed, close. reason=" << e.what()
                    << '\n';
          ::close(det_cfd);
          det_cfd = -1;
          // cache_valid 保持不变，沿用上一帧
        }
      }
    } else {
      // 没连接时稍微歇一下，避免空转
      std::this_thread::sleep_for(IDLE_SLEEP);
    }

    // —— 到点固定 30Hz 下发（无新帧则复用缓存，并刷新时间戳） —— //
    auto now = std::chrono::steady_clock::now();
    if (now < next_tick) {
      std::this_thread::sleep_until(next_tick);
    }
    next_tick += PERIOD;

    if (cache_valid && cached) {
      // 刷新 header 时间戳到“当前”，保证下游看到稳定 30Hz
      timespec ts{};
      clock_gettime(CLOCK_REALTIME, &ts);
      auto out = std::make_shared<adsfi::Object2dArrayDataType>(*cached);
      out->header.stamp.sec = static_cast<int32_t>(ts.tv_sec);
      out->header.stamp.nsec = static_cast<int32_t>(ts.tv_nsec);

      for (const auto& portName : serverPorts) {
        if (auto server = swcPtr_->GetObject2dArrayIntfServer(portName)) {
          server->SendObject2dArrayData(out);
        }
      }
    }
  }

  if (det_cfd >= 0) ::close(det_cfd);
  if (det_lfd >= 0) ::close(det_lfd);
}

void Sample::Stop() {
  workFlag_ = false;

  if (Object2dArrayIntfClientThreadPtr_ &&
      Object2dArrayIntfClientThreadPtr_->joinable()) {
    Object2dArrayIntfClientThreadPtr_->join();
  }
  Object2dArrayIntfClientThreadPtr_.reset();

  SPL_LOG_SPACE::GetLoggerIns("SPL")->LogInfo()
      << "Thread resources reclaimed successfully..";
  if (!swcPtr_) {
    SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
        << "The swc object is empty.";
    return;
  }
  swcPtr_->Stop();
}

void Sample::ReceiveAdsfiObject2dArrayDataHandle(
    const adsfi::Object2dArrayDataType& /*data*/) {
  // 如需同时打印 SWC 的对象数组，可在这里补充 std::cout 输出
}

}  // namespace mdc
