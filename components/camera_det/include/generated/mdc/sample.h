/*
 * camera_det sample (DEBUG build)
 * - TCP RX: surround(1000) + front(1001)
 * - MViz publish per frameID
 * - TCP TX detdata -> 192.168.13.11:1000
 *
 * Debug additions:
 * - 每路 RX 统计：ok/drop(throttle)/drop(nobuf)
 * - 打印每个新 frameID（首次出现）+ 周期性打印帧信息（含 src=surround/front）
 * - det 线程打印 src + frameID，便于确认“到底接到了哪些相机”
 *
 * Build fixes:
 * - 不依赖 Haf3dDetectionOut，使用自定义 Det2D
 * - clampv 已实现（在 cpp）
 */

#ifndef MDC_SAMPLE_H
#define MDC_SAMPLE_H

#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <publisher.h>
#include <signal.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <deque>
#include <functional>
#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// ADSFI / Ascend
#include "/usr/local/mdc_sdk_llvm/dp_gea/mdc_cross_compiler/sysroot/usr/local/Ascend/runtime/include/acl/dvpp/hi_dvpp_vdec.h"
#include "/usr/local/mdc_sdk_llvm/dp_gea/mdc_cross_compiler/sysroot/usr/local/Ascend/runtime/include/acl/dvpp/hi_dvpp_venc.h"
#include "adsfi/adb/include/core/core.h"
#include "adsfi/adb/include/core/logger.h"
#include "adsfi/adb/include/core/timer.h"
#include "adsfi/adb/include/dnn/dnn.h"
#include "adsfi/adb/include/imageprocess/convert_color.h"
#include "adsfi/adb/include/imageprocess/image.h"
#include "adsfi/adb/include/imageprocess/resize.h"
#include "adsfi/adb/include/video/haf_venc.h"

// camera_det
#include "camera_det_logger.h"
#include "driver/ascend_hal.h"
#include "mdc/camera_det_base/camera_det_base_swc.h"
#include "mdc/camera_det_base/cameradecodedserviceinterface_client.h"
#include "mdc/camera_det_base/object2darrayintf_server.h"
#include "mdc/camera_det_util.h"
#include "mdc/image_nn_inference.h"

#ifndef MSG_NOSIGNAL
#define MSG_NOSIGNAL 0
#endif

// ------------------ simple det struct (avoid env-dependent types)
// ------------------
struct Det2D {
  float cx = 0;
  float cy = 0;
  float w = 0;
  float h = 0;
  int cls = -1;
  float conf = 0;
};

// ------------------ small helpers ------------------
static inline bool send_all_det(int fd, const void* buf, size_t len) {
  const uint8_t* p = static_cast<const uint8_t*>(buf);
  while (len > 0) {
    ssize_t n = ::send(fd, p, len, MSG_NOSIGNAL);
    if (n < 0) {
      if (errno == EINTR) continue;
      return false;
    }
    if (n == 0) return false;
    p += n;
    len -= static_cast<size_t>(n);
  }
  return true;
}

static inline uint32_t htonf32(float f) {
  uint32_t u;
  static_assert(sizeof(float) == 4, "f32 only");
  std::memcpy(&u, &f, 4);
  return htonl(u);
}

static inline void push_u32(std::vector<uint8_t>& b, uint32_t v) {
  v = htonl(v);
  size_t p = b.size();
  b.resize(p + 4);
  std::memcpy(&b[p], &v, 4);
}
static inline void push_f32(std::vector<uint8_t>& b, float f) {
  uint32_t u = htonf32(f);
  size_t p = b.size();
  b.resize(p + 4);
  std::memcpy(&b[p], &u, 4);
}
static inline void push_bytes(std::vector<uint8_t>& b, const void* src,
                              size_t n) {
  size_t p = b.size();
  b.resize(p + n);
  std::memcpy(&b[p], src, n);
}

// ------------------ detdata tcp protocol (example) ------------------
static constexpr uint32_t kDET_MAGIC = 0x44455431u;  // 'DET1'
static constexpr const char* kDET_SINK_IP = "192.168.13.11";
static constexpr uint16_t kDET_SINK_PORT = 1000;

// ------------------ incoming NV12 tcp header ------------------
#pragma pack(push, 1)
struct FrameHeaderV1 {
  uint32_t magic;    // 'YUV1' = 0x31565559
  uint32_t version;  // 1 or 2
  uint32_t seq;
  uint32_t width;
  uint32_t height;
  uint32_t format;     // 0=NV12
  uint32_t data_size;  // NV12 size
  uint32_t stamp_sec;
  uint32_t stamp_nsec;
};
#pragma pack(pop)

static inline bool read_n(int fd, void* buf, size_t len) {
  uint8_t* p = static_cast<uint8_t*>(buf);
  while (len > 0) {
    ssize_t n = ::recv(fd, p, len, MSG_WAITALL);
    if (n < 0) {
      if (errno == EINTR) continue;
      return false;
    }
    if (n == 0) return false;
    p += n;
    len -= static_cast<size_t>(n);
  }
  return true;
}

static inline int tcp_listen(uint16_t port, int backlog = 4) {
  int fd = ::socket(AF_INET, SOCK_STREAM, 0);
  if (fd < 0) return -1;
  int one = 1;
  ::setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));

  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_port = htons(port);
  addr.sin_addr.s_addr = INADDR_ANY;

  if (::bind(fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
    ::close(fd);
    return -1;
  }
  if (::listen(fd, backlog) < 0) {
    ::close(fd);
    return -1;
  }
  return fd;
}

static inline uint64_t now_us() {
  using namespace std::chrono;
  return duration_cast<microseconds>(steady_clock::now().time_since_epoch())
      .count();
}

// per-camera throttle: 10Hz (by frameID)
static constexpr uint64_t kPerCamMinIntervalUs =
    0ULL;  // 0=不节流；如需30Hz可设≈33000us

// fixed pool (1920x1280 NV12)
static const size_t kNV12Bytes = size_t(1920) * 1280 * 3 / 2;

struct FrameBuf {
  std::unique_ptr<uint8_t[]> p;
  size_t sz = 0;
};

static std::vector<FrameBuf> g_pool;
static std::mutex g_pool_mtx;
static std::deque<int> g_free;

static inline void InitPool(size_t n = 64) {
  std::lock_guard<std::mutex> lk(g_pool_mtx);
  g_pool.resize(n);
  g_free.clear();
  for (size_t i = 0; i < n; ++i) {
    g_pool[i].p.reset(new uint8_t[kNV12Bytes]);
    g_pool[i].sz = 0;
    g_free.push_back((int)i);
  }
}

static inline int AcquireBuf() {
  std::lock_guard<std::mutex> lk(g_pool_mtx);
  if (g_free.empty()) return -1;
  int idx = g_free.front();
  g_free.pop_front();
  return idx;
}

static inline void ReleaseBuf(int idx) {
  if (idx < 0) return;
  std::lock_guard<std::mutex> lk(g_pool_mtx);
  g_free.push_back(idx);
}

enum class RxSrc : uint8_t { SURROUND = 0, FRONT = 1, UNKNOWN = 255 };

struct ImgItem {
  std::shared_ptr<Adsfi::ImageData> img;
  int buf_idx = -1;
  uint64_t cam_stamp_us = 0;
  uint64_t cb_recv_us = 0;
  uint64_t push_us = 0;
  RxSrc src = RxSrc::UNKNOWN;
};

static std::mutex gq_mtx;
static std::condition_variable gq_cv;
static std::deque<ImgItem> g_queue;
static size_t g_queue_cap = 256;

static inline void drop_one_oldest_locked() {
  if (g_queue.empty()) return;
  ImgItem old = std::move(g_queue.front());
  g_queue.pop_front();
  ReleaseBuf(old.buf_idx);  // IMPORTANT: release buffer when dropping
}

static inline void push_img(ImgItem&& item) {
  std::unique_lock<std::mutex> lk(gq_mtx);
  while (g_queue.size() >= g_queue_cap) {
    drop_one_oldest_locked();
  }
  item.push_us = now_us();
  g_queue.push_back(std::move(item));
  lk.unlock();
  gq_cv.notify_one();
}

static inline ImgItem pop_img_blocking(std::atomic<bool>& running) {
  std::unique_lock<std::mutex> lk(gq_mtx);
  gq_cv.wait(lk, [&] { return !running.load() || !g_queue.empty(); });
  if (!running.load() && g_queue.empty()) return {};
  ImgItem item = std::move(g_queue.front());
  g_queue.pop_front();
  return item;
}

static inline bool free_one_buf_by_dropping_oldest() {
  ImgItem old;
  {
    std::lock_guard<std::mutex> lk(gq_mtx);
    if (g_queue.empty()) return false;
    old = std::move(g_queue.front());
    g_queue.pop_front();
  }
  ReleaseBuf(old.buf_idx);
  return true;
}

namespace mdc {
namespace net {

// shared per-frameId throttle state
static std::mutex g_gate_mtx;
static std::unordered_map<std::string, uint64_t> g_last_cam_stamp_map;

static inline void trim_right(std::string& s) {
  while (!s.empty()) {
    unsigned char c = (unsigned char)s.back();
    if (c == 0 || c == ' ' || c == '\t' || c == '\r' || c == '\n') {
      s.pop_back();
      continue;
    }
    break;
  }
}

// -------- TCP RX module --------
class TcpNv12Receiver {
 public:
  TcpNv12Receiver() = default;
  ~TcpNv12Receiver() { Stop(); }

  void Configure(
      uint16_t port, const std::string& name_tag, RxSrc src_id,
      std::shared_ptr<const std::unordered_set<std::string>> enabled_frameids) {
    port_ = port;
    tag_ = name_tag;
    src_id_ = src_id;
    enabled_frameids_ = std::move(enabled_frameids);
  }

  void Start(std::atomic<bool>* running_flag) {
    running_flag_ = running_flag;
    if (th_.joinable()) return;
    stop_.store(false);
    th_ = std::thread(&TcpNv12Receiver::Loop, this);
  }

  void Stop() {
    stop_.store(true);
    if (cfd_ >= 0) {
      ::shutdown(cfd_, SHUT_RDWR);
      ::close(cfd_);
      cfd_ = -1;
    }
    if (lfd_ >= 0) {
      ::close(lfd_);
      lfd_ = -1;
    }
    if (th_.joinable()) th_.join();
  }

 private:
  void Loop();

 private:
  uint16_t port_{0};
  std::string tag_{"rx"};
  RxSrc src_id_{RxSrc::UNKNOWN};

  std::atomic<bool>* running_flag_{nullptr};
  std::atomic<bool> stop_{false};
  std::thread th_;
  int lfd_{-1};
  int cfd_{-1};

  // debug counters
  uint64_t ok_cnt_{0};
  uint64_t drop_throttle_{0};
  uint64_t drop_nobuf_{0};
  uint64_t bad_hdr_{0};
  std::unordered_set<std::string> seen_frameids_;
  std::shared_ptr<const std::unordered_set<std::string>> enabled_frameids_{
      nullptr};
  uint64_t drop_disabled_{0};
  std::chrono::steady_clock::time_point last_stat_tp_{
      std::chrono::steady_clock::now()};
};

// -------- TCP TX module (detdata) --------
class TcpDetSender {
 public:
  TcpDetSender(const std::string& ip = kDET_SINK_IP,
               uint16_t port = kDET_SINK_PORT)
      : ip_(ip), port_(port) {}
  ~TcpDetSender() { Close(); }

  void Configure(const std::string& ip, uint16_t port) {
    std::lock_guard<std::mutex> lk(mtx_);
    ip_ = ip;
    port_ = port;
    CloseLocked();
  }

  void Close() {
    std::lock_guard<std::mutex> lk(mtx_);
    CloseLocked();
  }

  void Send(const Adsfi::ImageData& img, const std::vector<Det2D>& dets);

 private:
  bool EnsureSockLocked();
  void CloseLocked();

 private:
  std::string ip_;
  uint16_t port_{0};
  int sock_{-1};
  uint32_t seq_{0};
  std::chrono::steady_clock::time_point next_reconnect_{
      std::chrono::steady_clock::now()};
  std::mutex mtx_;
};

}  // namespace net

namespace {
using SPL_LOG_SPACE = mdc::camera_det::CameraDetLogger;
}

class Sample {
 public:
  Sample();
  ~Sample();

  bool Init();
  void Run();
  void Stop();

 private:
  void CameraDecodedServiceInterfaceClientRun();

  static bool InitHandle();
  static void StopHandle();

  std::unique_ptr<mdc::camera_det_base::CameraDetBaseSwC> swcPtr_;
  std::atomic<bool> workFlag_;
  std::unique_ptr<std::thread> CameraDecodedServiceInterfaceClientThreadPtr_{
      nullptr};

  net::TcpNv12Receiver surround_rx_;
  net::TcpNv12Receiver front_rx_;

  std::shared_ptr<std::unordered_set<std::string>> enabled_frameids_{nullptr};
};

}  // namespace mdc

#endif  // MDC_SAMPLE_H