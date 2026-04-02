/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * Description: adsfi sample (camera surround swc + NV12 tcp + mviz H.265)
 */

#ifndef MDC_SAMPLE_H
#define MDC_SAMPLE_H

#include <atomic>
#include <cctype>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <deque>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

// socket
#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <signal.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/uio.h>
#include <time.h>
#include <unistd.h>

// mviz
#include <publisher.h>

// haf / venc
#include "adsfi/adb/include/core/core.h"
#include "adsfi/adb/include/video/haf_venc.h"

// mdc camera driver
#include "ara/rm/rm.h"
#include "camera.h"
#include "driver/ascend_hal.h"

// swc
#include "camera_surround_swc_logger.h"
#include "mdc/camerasurroundswc/cameradecodedserviceinterface_server.h"
#include "mdc/camerasurroundswc/camerasurroundswc_swc.h"

namespace mdc {

using SPL_LOG_SPACE = mdc::camera_surround_swc::CameraSurroundSwcLogger;

// detail: 映射/解析/工具
namespace detail {

// ---- Slot -> CameraId ----
static inline std::string ToUpperNoSpace(std::string s) {
  std::string out;
  out.reserve(s.size());
  for (char c : s) {
    if (c == ' ' || c == '\t' || c == '\r' || c == '\n') continue;
    out.push_back(static_cast<char>(::toupper(static_cast<unsigned char>(c))));
  }
  return out;
}

static inline bool SlotToCameraId(const std::string& slot_in,
                                  uint32_t& camIdOut) {
  static const std::unordered_map<std::string, uint32_t> kMap = {
      {"A1", 0}, {"A2", 1}, {"B1", 4}, {"B2", 5},  {"B3", 6},
      {"B4", 7}, {"C1", 8}, {"C2", 9}, {"C3", 10}, {"C4", 11},
  };
  const std::string slot = ToUpperNoSpace(slot_in);
  auto it = kMap.find(slot);
  if (it == kMap.end()) return false;
  camIdOut = it->second;
  return true;
}

static inline std::string MakeFrameId(uint32_t camId) {
  // A1(0) -> 71, ... C4(11) -> 82
  return std::string("mdc_camera_instance_") + std::to_string(71 + camId);
}

static inline int GetVencChannelId(uint32_t camId) {
  // A1(0)->25, A2(1)->26, ... 以此类推
  return 25 + static_cast<int>(camId);
}

// ---- camera.conf 结构 ----
struct CamConf {
  std::string slotId;
  std::string moduleName;
  uint32_t cameraId{0};

  uint32_t fov{0};
  uint32_t fps{0};
  uint32_t width{0};
  uint32_t height{0};
  uint32_t streamDepth{0};
  uint32_t clusterId{0};

  std::string frameId;
  int vencCh{-1};
};

// ---- camera.conf 解析（非严格 JSON）----
static inline bool LoadFileToString(const std::string& path, std::string& out) {
  std::ifstream ifs(path);
  if (!ifs) return false;
  std::ostringstream ss;
  ss << ifs.rdbuf();
  out = ss.str();
  return true;
}

static inline std::vector<std::string> ExtractTopLevelBlocks(
    const std::string& text) {
  std::vector<std::string> blocks;
  int depth = 0;
  size_t start = std::string::npos;
  for (size_t i = 0; i < text.size(); ++i) {
    char c = text[i];
    if (c == '{') {
      if (depth == 0) start = i;
      depth++;
    } else if (c == '}') {
      if (depth > 0) depth--;
      if (depth == 0 && start != std::string::npos) {
        blocks.emplace_back(text.substr(start, i - start + 1));
        start = std::string::npos;
      }
    }
  }
  return blocks;
}

static inline bool ExtractStringField(const std::string& blk,
                                      const std::string& keyRegex,
                                      std::string& out) {
  std::regex r(keyRegex, std::regex::icase);
  std::smatch m;
  if (!std::regex_search(blk, m, r)) return false;
  if (m.size() < 2) return false;
  out = m[1].str();
  return true;
}

static inline bool ExtractUintField(const std::string& blk,
                                    const std::string& keyRegex,
                                    uint32_t& out) {
  std::regex r(keyRegex, std::regex::icase);
  std::smatch m;
  if (!std::regex_search(blk, m, r)) return false;
  if (m.size() < 2) return false;
  out = static_cast<uint32_t>(std::stoul(m[1].str()));
  return true;
}

static inline std::vector<CamConf> ParseCameraConf(const std::string& path) {
  std::vector<CamConf> out;

  std::string text;
  if (!LoadFileToString(path, text)) {
    std::cerr << "[camconf] open failed: " << path << "\n";
    return out;
  }

  auto blocks = ExtractTopLevelBlocks(text);
  if (blocks.empty()) {
    std::cerr << "[camconf] no blocks found: " << path << "\n";
    return out;
  }

  std::set<uint32_t> usedCamIds;
  for (const auto& blk : blocks) {
    CamConf c;

    // 必须用带分隔符的 raw-string，避免 `)"` 提前结束
    if (!ExtractStringField(blk, R"REGEX(Slot\s*ID\s*=\s*"([^"]+)")REGEX",
                            c.slotId)) {
      std::cerr << "[camconf] skip block: missing Slot ID\n";
      continue;
    }
    (void)ExtractStringField(blk, R"REGEX(moduleName\s*=\s*"([^"]+)")REGEX",
                             c.moduleName);

    uint32_t camIdInFile = 0;
    bool hasCamId =
        ExtractUintField(blk, R"(cameraId\s*=\s*([0-9]+))", camIdInFile);

    uint32_t camIdDerived = 0;
    if (!SlotToCameraId(c.slotId, camIdDerived)) {
      std::cerr << "[camconf] unknown Slot ID=" << c.slotId << ", skipped.\n";
      continue;
    }
    if (hasCamId && camIdInFile != camIdDerived) {
      std::cerr << "[camconf] WARN SlotID=" << c.slotId
                << " cameraId in file=" << camIdInFile
                << " != derived=" << camIdDerived << " -> use derived.\n";
    }
    c.cameraId = camIdDerived;

    (void)ExtractUintField(blk, R"(fov\s*=\s*([0-9]+))", c.fov);
    (void)ExtractUintField(blk, R"(fps\s*=\s*([0-9]+))", c.fps);
    (void)ExtractUintField(blk, R"(width\s*=\s*([0-9]+))", c.width);
    (void)ExtractUintField(blk, R"(height\s*=\s*([0-9]+))", c.height);
    (void)ExtractUintField(blk, R"(streamDepth\s*=\s*([0-9]+))",
                           c.streamDepth);  // 10U -> 10
    (void)ExtractUintField(blk, R"(clusterId\s*=\s*([0-9]+))", c.clusterId);

    if (usedCamIds.count(c.cameraId)) {
      std::cerr << "[camconf] WARN duplicate cameraId=" << c.cameraId
                << " (SlotID=" << c.slotId << ") skip.\n";
      continue;
    }
    usedCamIds.insert(c.cameraId);

    // 默认值兜底
    if (c.moduleName.empty()) c.moduleName = "HUAWEI_BU18TM41_OX03C10";
    if (c.fov == 0) c.fov = 200;
    if (c.fps == 0) c.fps = 30;
    if (c.width == 0) c.width = 1920;
    if (c.height == 0) c.height = 1280;
    if (c.streamDepth == 0) c.streamDepth = 2U;

    c.frameId = MakeFrameId(c.cameraId);
    c.vencCh = GetVencChannelId(c.cameraId);

    out.push_back(c);
  }

  return out;
}

// ---- H.265 AnnexB 起始码裁剪（可选）----
static inline std::vector<uint8_t> TrimToFirstStartCode(
    const std::vector<uint8_t>& src) {
  const size_t n = src.size();
  if (n < 4) return {};
  for (size_t i = 0; i + 3 < n; ++i) {
    if (src[i] == 0x00 && src[i + 1] == 0x00 && src[i + 2] == 0x01) {
      return std::vector<uint8_t>(src.begin() + i, src.end());
    }
    if (i + 3 < n && src[i] == 0x00 && src[i + 1] == 0x00 &&
        src[i + 2] == 0x00 && src[i + 3] == 0x01) {
      return std::vector<uint8_t>(src.begin() + i, src.end());
    }
  }
  return {};
}

// ---- VENC 管理（camId -> encoder）----
struct VencCtx {
  std::unique_ptr<Adsfi::HafVenc> enc;
  uint32_t w{0};
  uint32_t h{0};
  int ch{-1};
};

class VencManager {
 public:
  Adsfi::HafVenc* GetOrCreate(uint32_t camId, uint32_t w, uint32_t h) {
    auto it = map_.find(camId);
    if (it != map_.end() && it->second.enc) return it->second.enc.get();

    const int ch = GetVencChannelId(camId);
    auto enc = std::make_unique<Adsfi::HafVenc>(
        static_cast<int>(w), static_cast<int>(h), ch,
        Adsfi::VIDEO_CODE_TYPE_H265, 5000);

    Adsfi::HafStatus ret = enc->Init();
    if (ret != Adsfi::HAF_SUCCESS) {
      std::cerr << "[venc] Init failed cam=" << camId << " ch=" << ch
                << " ret=" << ret << "\n";
      return nullptr;
    }
    enc->SetGOP(1);

    VencCtx ctx;
    ctx.w = w;
    ctx.h = h;
    ctx.ch = ch;
    ctx.enc = std::move(enc);
    map_[camId] = std::move(ctx);

    std::cout << "[venc] init ok cam=" << camId << " ch=" << ch << " " << w
              << "x" << h << "\n";
    return map_[camId].enc.get();
  }

  void Reset() { map_.clear(); }

 private:
  std::map<uint32_t, VencCtx> map_;
};

}  // namespace detail

//  net: 模块化 TCP Sender
namespace net {

#pragma pack(push, 1)
struct FrameHeader {
  uint32_t magic;    // 'YUV1'
  uint32_t version;  // 2
  uint32_t seq;
  uint32_t width;
  uint32_t height;
  uint32_t format;  // 0 NV12
  uint32_t data_size;
  uint32_t stamp_sec;
  uint32_t stamp_nsec;
  char frame_id[32];
};
#pragma pack(pop)

static inline FrameHeader MakeHeader(uint32_t seq, uint32_t w, uint32_t h,
                                     uint32_t data_size, uint32_t sec,
                                     uint32_t nsec,
                                     const std::string& frame_id) {
  FrameHeader hnet{};
  const uint32_t MAGIC = 0x31565559u;  // 'YUV1'
  hnet.magic = htonl(MAGIC);
  hnet.version = htonl(2u);
  hnet.seq = htonl(seq);
  hnet.width = htonl(w);
  hnet.height = htonl(h);
  hnet.format = htonl(0u);
  hnet.data_size = htonl(data_size);
  hnet.stamp_sec = htonl(sec);
  hnet.stamp_nsec = htonl(nsec);
  std::snprintf(hnet.frame_id, sizeof(hnet.frame_id), "%s", frame_id.c_str());
  return hnet;
}

struct Buffer {
  uint8_t* ptr{nullptr};
  uint32_t len{0};
  std::function<void(uint8_t*)> deleter;

  Buffer() = default;
  Buffer(uint8_t* p, uint32_t l, std::function<void(uint8_t*)> d)
      : ptr(p), len(l), deleter(std::move(d)) {}

  Buffer(const Buffer&) = delete;
  Buffer& operator=(const Buffer&) = delete;

  Buffer(Buffer&& o) noexcept {
    ptr = o.ptr;
    len = o.len;
    deleter = std::move(o.deleter);
    o.ptr = nullptr;
    o.len = 0;
  }
  Buffer& operator=(Buffer&& o) noexcept {
    if (this != &o) {
      Release();
      ptr = o.ptr;
      len = o.len;
      deleter = std::move(o.deleter);
      o.ptr = nullptr;
      o.len = 0;
    }
    return *this;
  }

  ~Buffer() { Release(); }

  void Release() {
    if (ptr) {
      if (deleter) deleter(ptr);
      ptr = nullptr;
      len = 0;
    }
  }
};

struct Nv12Frame {
  uint32_t cam_id{0};
  uint32_t width{0};
  uint32_t height{0};
  uint32_t stamp_sec{0};
  uint32_t stamp_nsec{0};
  std::string frame_id;  // mdc_camera_instance_xx
  Buffer buf;
};

struct SendResult {
  bool ok{false};
  int err_no{0};
  uint32_t seq{0};
  uint32_t cam_id{0};
  uint32_t bytes{0};
  uint32_t dropped_in_batch{0};
};

class TcpNv12Sender {
 public:
  TcpNv12Sender() = default;
  ~TcpNv12Sender() { Stop(); }

  void Configure(std::string ip, uint16_t port, int target_hz = 100,
                 size_t max_queue = 64) {
    ip_ = std::move(ip);
    port_ = port;
    if (target_hz <= 0) target_hz = 100;
    period_ = std::chrono::milliseconds(1000 / target_hz);
    max_queue_ = (max_queue == 0) ? 64 : max_queue;
  }

  void SetResultCallback(std::function<void(const SendResult&)> cb) {
    cb_ = std::move(cb);
  }

  void Start() {
    if (running_.exchange(true)) return;
    th_ = std::thread(&TcpNv12Sender::Loop, this);
  }

  void Stop() {
    if (!running_.exchange(false)) return;
    {
      std::lock_guard<std::mutex> lk(mtx_);
      stop_flag_ = true;
    }
    cv_.notify_all();
    if (th_.joinable()) th_.join();
    CloseSocket();
    ClearQueue();
    stop_flag_ = false;
  }

  bool Enqueue(Nv12Frame&& f) {
    if (!running_.load()) return false;
    std::lock_guard<std::mutex> lk(mtx_);
    if (q_.size() >= max_queue_) {
      // 丢最旧，保留最新（低延迟）
      q_.pop_front();
    }
    q_.push_back(std::move(f));
    cv_.notify_one();
    return true;
  }

 private:
  bool EnsureConn() {
    if (sock_ >= 0) return true;

    int fd = ::socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) return false;

    int one = 1;
    ::setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one));
    ::setsockopt(fd, SOL_SOCKET, SO_KEEPALIVE, &one, sizeof(one));

    timeval tv{2, 0};
    ::setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port_);
    if (::inet_pton(AF_INET, ip_.c_str(), &addr.sin_addr) != 1) {
      ::close(fd);
      return false;
    }
    if (::connect(fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
      ::close(fd);
      return false;
    }

    sock_ = fd;
    std::cout << "[tcpsender] connected " << ip_ << ":" << port_ << "\n";
    return true;
  }

  void CloseSocket() {
    if (sock_ >= 0) {
      ::close(sock_);
      sock_ = -1;
    }
  }

  bool SendAllIov(struct iovec* iov, int iovcnt) {
    while (iovcnt > 0) {
      ssize_t n = ::writev(sock_, iov, iovcnt);
      if (n < 0) {
        if (errno == EINTR) continue;
        return false;
      }
      if (n == 0) return false;

      ssize_t left = n;
      while (iovcnt > 0 && left > 0) {
        if (static_cast<size_t>(left) >= iov[0].iov_len) {
          left -= static_cast<ssize_t>(iov[0].iov_len);
          ++iov;
          --iovcnt;
        } else {
          iov[0].iov_base = static_cast<char*>(iov[0].iov_base) + left;
          iov[0].iov_len -= static_cast<size_t>(left);
          left = 0;
        }
      }
    }
    return true;
  }

  void ClearQueue() {
    std::lock_guard<std::mutex> lk(mtx_);
    q_.clear();
  }

  void Loop() {
    using clock = std::chrono::steady_clock;
    auto next_deadline = clock::now();

    uint32_t seq = 0;
    int backoff_ms = 200;
    const int backoff_max = 5000;

    while (running_.load()) {
      Nv12Frame f;
      uint32_t dropped_in_batch = 0;

      {
        std::unique_lock<std::mutex> lk(mtx_);
        cv_.wait_for(lk, std::chrono::milliseconds(50), [&]() {
          return stop_flag_ || !q_.empty() || !running_.load();
        });
        if (!running_.load() || stop_flag_) break;
        if (q_.empty()) continue;

        // 保留最新：取 back，其它丢弃
        dropped_in_batch =
            (q_.size() > 1) ? static_cast<uint32_t>(q_.size() - 1) : 0;
        f = std::move(q_.back());
        q_.clear();
      }

      if (!EnsureConn()) {
        SendResult r{false, errno, seq, f.cam_id, f.buf.len, dropped_in_batch};
        if (cb_) cb_(r);
        std::this_thread::sleep_for(std::chrono::milliseconds(backoff_ms));
        backoff_ms = std::min(backoff_ms * 2, backoff_max);
        continue;
      }

      FrameHeader hdr = MakeHeader(seq, f.width, f.height, f.buf.len,
                                   f.stamp_sec, f.stamp_nsec, f.frame_id);

      struct iovec iov[2];
      iov[0].iov_base = &hdr;
      iov[0].iov_len = sizeof(hdr);
      iov[1].iov_base = f.buf.ptr;
      iov[1].iov_len = f.buf.len;

      bool ok = SendAllIov(iov, 2);
      if (!ok) {
        int e = errno;
        CloseSocket();
        SendResult r{false, e, seq, f.cam_id, f.buf.len, dropped_in_batch};
        if (cb_) cb_(r);
        std::this_thread::sleep_for(std::chrono::milliseconds(backoff_ms));
        backoff_ms = std::min(backoff_ms * 2, backoff_max);
        continue;
      }

      SendResult r{true, 0, seq, f.cam_id, f.buf.len, dropped_in_batch};
      if (cb_) cb_(r);

      backoff_ms = 200;
      ++seq;

      next_deadline += period_;
      auto now = clock::now();
      if (now > next_deadline) next_deadline = now + period_;
      std::this_thread::sleep_until(next_deadline);
    }
  }

 private:
  std::string ip_{"192.168.13.1"};
  uint16_t port_{1000};
  std::chrono::milliseconds period_{10};
  size_t max_queue_{64};

  std::atomic<bool> running_{false};
  std::thread th_;
  std::mutex mtx_;
  std::condition_variable cv_;
  std::deque<Nv12Frame> q_;
  bool stop_flag_{false};

  int sock_{-1};

  std::function<void(const SendResult&)> cb_;
};

}  // namespace net

// ============================= Sample 类 =============================
class Sample {
 public:
  Sample();
  ~Sample();

  bool Init();
  void Run();
  void Stop();

 private:
  void CameraDecodedServiceInterfaceServerRun();

  static bool InitHandle();
  static void StopHandle();

 private:
  std::unique_ptr<mdc::camerasurroundswc::CamerasurroundswcSwC> swcPtr_;
  std::atomic<bool> workFlag_;
  std::unique_ptr<std::thread> CameraDecodedServiceInterfaceServerThreadPtr_{
      nullptr};

  // cameraId -> conf
  std::unordered_map<uint32_t, detail::CamConf> camConfById_;

  // cameraId -> mviz publisher（topic=frameId）
  std::unordered_map<uint32_t, std::shared_ptr<mdc::visual::Publisher>>
      imagePubs_;

  // VENC manager
  detail::VencManager vencMgr_;

  // Haf context
  Adsfi::HafContext hafCtx_{nullptr, "", 0};

  // TCP sender（独立线程）
  net::TcpNv12Sender tcpSender_;

  uint32_t imgSeq_{0};
};

}  // namespace mdc

#endif  // MDC_SAMPLE_H
