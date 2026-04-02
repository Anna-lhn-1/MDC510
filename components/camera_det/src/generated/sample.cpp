/*
 * camera_det sample.cpp (DEBUG)
 */

#include "mdc/sample.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <opencv2/core/core.hpp>
#include <opencv2/dnn.hpp>
#include <opencv2/imgproc.hpp>
#include <sstream>

namespace {

// local clamp (fix build error)
template <typename T>
static inline T clampv(T v, T lo, T hi) {
  return (v < lo) ? lo : ((v > hi) ? hi : v);
}

static inline void PrintDetPerFrame(const std::string& frameId,
                                    const char* src_name,
                                    const std::vector<Det2D>& dets) {
  // 每一帧都打印：frameId + (cls,x,y,l,h,score)
  // 这里 x/y/l/h 使用网络输出的 (cx,cy,w,h)（中心点 + 宽高）
  // 若你希望左上角坐标，可在此处换算：x1=cx-w/2, y1=cy-h/2
  if (dets.empty()) {
    std::cout << "[det_out] src=" << src_name << " frame=" << frameId
              << " cls=-1 score=0\n";
    std::cout.flush();
    return;
  }
  for (size_t i = 0; i < dets.size(); ++i) {
    const auto& d = dets[i];
    char buf[256];
    std::snprintf(buf, sizeof(buf),
                  "[det_out] src=%s frame=%s cls=%d score=%.3f", src_name,
                  frameId.c_str(), d.cls, d.conf);
    std::cout << buf << "\n";
  }
  std::cout.flush();
}

static inline std::string ExtractCamSuffix(const std::string& frameId) {
  // e.g. "mdc_camera_instance_79" -> "79"
  std::string suffix;
  for (int i = static_cast<int>(frameId.size()) - 1; i >= 0; --i) {
    char c = frameId[static_cast<size_t>(i)];
    if (std::isdigit(static_cast<unsigned char>(c)))
      suffix.insert(suffix.begin(), c);
    else
      break;
  }
  return suffix;
}

static inline std::string MakeDetTopic(const std::string& frameId) {
  std::string sfx = ExtractCamSuffix(frameId);
  if (!sfx.empty()) return "camera_det_topic_" + sfx;
  return "camera_det_topic_" + frameId;  // fallback unique
}

// Load ../conf/camera_det.conf
// File format: write frameIds directly, one per line (or anywhere in file):
//   mdc_camera_instance_80
//   mdc_camera_instance_81
// Lines starting with '#' are comments.
// Rule: ONLY frameIds in this file will enter inference. Others will be dropped
// before enqueue.
static inline std::shared_ptr<std::unordered_set<std::string>>
LoadEnabledFrameIdsFromDetConf(const std::string& path, bool& ok) {
  ok = false;
  std::ifstream ifs(path);
  if (!ifs.is_open()) return nullptr;

  std::string s((std::istreambuf_iterator<char>(ifs)),
                std::istreambuf_iterator<char>());
  if (s.empty()) {
    ok = true;
    return std::make_shared<std::unordered_set<std::string>>();
  }

  auto enabled = std::make_shared<std::unordered_set<std::string>>();
  const std::string prefix = "mdc_camera_instance_";

  // Strip comments (# ... endline) by simple scan
  std::string t;
  t.reserve(s.size());
  bool in_comment = false;
  for (size_t i = 0; i < s.size(); ++i) {
    char c = s[i];
    if (in_comment) {
      if (c == '\n' || c == '\r') {
        in_comment = false;
        t.push_back(c);
      }
      continue;
    }
    if (c == '#') {
      in_comment = true;
      continue;
    }
    t.push_back(c);
  }

  for (size_t i = 0; i + prefix.size() <= t.size(); ++i) {
    if (t.compare(i, prefix.size(), prefix) != 0) continue;
    size_t j = i + prefix.size();
    if (j >= t.size() || !std::isdigit((unsigned char)t[j])) continue;
    while (j < t.size() && std::isdigit((unsigned char)t[j])) ++j;
    enabled->insert(t.substr(i, j - i));
    i = j;  // skip forward
  }

  ok = true;
  return enabled;
}

static inline const char* SrcName(RxSrc src) {
  switch (src) {
    case RxSrc::SURROUND:
      return "surround";
    case RxSrc::FRONT:
      return "front";
    default:
      return "unknown";
  }
}

}  // namespace

namespace mdc {

// ====================== net::TcpNv12Receiver ======================
void net::TcpNv12Receiver::Loop() {
  if (!running_flag_) return;

  lfd_ = tcp_listen(port_, 4);
  if (lfd_ < 0) {
    mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogError()
        << "[tcp_rx] listen failed tag=" << tag_ << " port=" << port_
        << " errno=" << errno;
    return;
  }

  mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogInfo()
      << "[tcp_rx] (" << tag_ << ") listening 0.0.0.0:" << port_;

  while (running_flag_->load() && !stop_.load()) {
    if (cfd_ < 0) {
      sockaddr_in peer{};
      socklen_t plen = sizeof(peer);
      cfd_ = ::accept(lfd_, reinterpret_cast<sockaddr*>(&peer), &plen);
      if (cfd_ < 0) {
        if (errno == EINTR) continue;
        if (!running_flag_->load() || stop_.load()) break;
        mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogError()
            << "[tcp_rx] (" << tag_ << ") accept failed port=" << port_
            << " errno=" << errno;
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        continue;
      }
      char ipbuf[64] = {0};
      ::inet_ntop(AF_INET, &peer.sin_addr, ipbuf, sizeof(ipbuf));
      mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogInfo()
          << "[tcp_rx] (" << tag_ << ") accepted " << ipbuf << ":"
          << ntohs(peer.sin_port) << " -> :" << port_;
    }

    FrameHeaderV1 h1{};
    if (!read_n(cfd_, &h1, sizeof(h1))) {
      mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogWarn()
          << "[tcp_rx] (" << tag_
          << ") peer closed/header read error :" << port_;
      ::close(cfd_);
      cfd_ = -1;
      continue;
    }

    const uint32_t MAGIC = 0x31565559u;
    uint32_t magic = ntohl(h1.magic);
    uint32_t version = ntohl(h1.version);
    uint32_t seq = ntohl(h1.seq);
    uint32_t w = ntohl(h1.width);
    uint32_t h = ntohl(h1.height);
    uint32_t format = ntohl(h1.format);
    uint32_t data_sz = ntohl(h1.data_size);
    uint32_t sec = ntohl(h1.stamp_sec);
    uint32_t nsec = ntohl(h1.stamp_nsec);

    std::string frameId;
    if (version >= 2) {
      char fid_raw[32];
      if (!read_n(cfd_, fid_raw, sizeof(fid_raw))) {
        mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogWarn()
            << "[tcp_rx] (" << tag_ << ") read frame_id failed :" << port_;
        ::close(cfd_);
        cfd_ = -1;
        continue;
      }
      frameId.assign(fid_raw, fid_raw + sizeof(fid_raw));
      auto pos0 = frameId.find('\0');
      if (pos0 != std::string::npos) frameId.resize(pos0);
      trim_right(frameId);
    } else {
      frameId = "mdc_camera_instance_unknown";
    }

    if (magic != MAGIC || format != 0) {
      ++bad_hdr_;
      mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogWarn()
          << "[tcp_rx] (" << tag_ << ") bad header port=" << port_
          << " magic=" << magic << " ver=" << version << " fmt=" << format
          << " frameId=" << frameId << " w=" << w << " h=" << h
          << " sz=" << data_sz;
      if (data_sz > 0 && data_sz < (1920u * 1280u * 2u)) {
        std::vector<uint8_t> sink(data_sz);
        (void)read_n(cfd_, sink.data(), data_sz);
      }
      continue;
    }

    if (data_sz == 0 || data_sz > kNV12Bytes) {
      ++bad_hdr_;
      mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogWarn()
          << "[tcp_rx] (" << tag_ << ") invalid data_sz=" << data_sz
          << " frameId=" << frameId << " port=" << port_;
      if (data_sz > 0 && data_sz < (1920u * 1280u * 2u)) {
        std::vector<uint8_t> sink(data_sz);
        (void)read_n(cfd_, sink.data(), data_sz);
      }
      continue;
    }

    // debug: first time frameId
    if (seen_frameids_.insert(frameId).second) {
      mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogInfo()
          << "[tcp_rx] (" << tag_ << ") NEW frameId=" << frameId
          << " ver=" << version << " w=" << w << " h=" << h;
    }

    // enable filter: if enabled_frameids_ is provided and not empty, drop
    // frames not in list
    if (enabled_frameids_ && !enabled_frameids_->empty()) {
      if (enabled_frameids_->find(frameId) == enabled_frameids_->end()) {
        ++drop_disabled_;
        std::vector<uint8_t> sink(data_sz);
        (void)read_n(cfd_, sink.data(), data_sz);
        if ((drop_disabled_ % 120) == 0) {
          mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogInfo()
              << "[tcp_rx] (" << tag_ << ") DROP(disabled) frameId=" << frameId
              << " src=" << tag_ << " disabled_cnt=" << drop_disabled_;
        }
        continue;
      }
    }

    // per-camera throttle
    uint64_t cam_stamp_us =
        uint64_t(sec) * 1000000ULL + uint64_t(nsec) / 1000ULL;
    bool drop = false;
    uint64_t diff = 0;
    {
      std::lock_guard<std::mutex> lk(g_gate_mtx);
      uint64_t& last = g_last_cam_stamp_map[frameId];
      if (last != 0 && cam_stamp_us > last) {
        diff = cam_stamp_us - last;
        if (diff < kPerCamMinIntervalUs) drop = true;
      }
      if (!drop) last = cam_stamp_us;
    }
    if (drop) {
      ++drop_throttle_;
      if ((drop_throttle_ % 300) == 0) {
        mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogWarn()
            << "[tcp_rx] (" << tag_ << ") DROP(throttle) frameId=" << frameId
            << " diff_us=" << diff;
      }
      std::vector<uint8_t> sink(data_sz);
      (void)read_n(cfd_, sink.data(), data_sz);
      continue;
    }

    int buf_idx = AcquireBuf();
    if (buf_idx < 0) {
      for (int k = 0; k < 8 && buf_idx < 0; ++k) {
        if (!free_one_buf_by_dropping_oldest()) break;
        buf_idx = AcquireBuf();
      }
    }
    if (buf_idx < 0) {
      ++drop_nobuf_;
      std::vector<uint8_t> sink(data_sz);
      (void)read_n(cfd_, sink.data(), data_sz);
      if ((drop_nobuf_ % 60) == 0) {
        mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogWarn()
            << "[tcp_rx] (" << tag_ << ") DROP(no buf) frameId=" << frameId
            << " sz=" << data_sz;
      }
      continue;
    }

    if (!read_n(cfd_, g_pool[buf_idx].p.get(), data_sz)) {
      ReleaseBuf(buf_idx);
      mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogWarn()
          << "[tcp_rx] (" << tag_ << ") read payload failed :" << port_;
      ::close(cfd_);
      cfd_ = -1;
      continue;
    }
    g_pool[buf_idx].sz = data_sz;

    ImgItem item;
    item.buf_idx = buf_idx;
    item.img = std::make_shared<Adsfi::ImageData>();
    item.src = src_id_;
    auto& img = *item.img;

    img.timestamp.sec = static_cast<int32_t>(sec);
    img.timestamp.nsec = static_cast<int32_t>(nsec);
    img.frameID = frameId;  // IMPORTANT for multi-cam
    img.width = static_cast<int32_t>(w);
    img.height = static_cast<int32_t>(h);
    img.bufferType = Adsfi::HAF_BUFFER_CPU;
    img.imageType = Adsfi::HAF_IMAGE_YUV420SP_NV12_UINT8;
    img.seq = static_cast<uint32_t>(seq);
    img.rawData = g_pool[buf_idx].p.get();
    img.dataSize = g_pool[buf_idx].sz;

    item.cam_stamp_us = cam_stamp_us;
    item.cb_recv_us = now_us();
    push_img(std::move(item));
    ++ok_cnt_;

    // periodic rx log
    if ((ok_cnt_ % 60) == 0) {
      mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogInfo()
          << "[tcp_rx] (" << tag_ << ") ok src=" << tag_
          << " frameId=" << frameId << " ver=" << version << " seq=" << seq
          << " stamp=" << sec << "." << nsec << " w=" << w << " h=" << h
          << " sz=" << data_sz << " q=" << g_queue.size();
    }

    // every 5s print stats
    auto now_tp = std::chrono::steady_clock::now();
    if (now_tp - last_stat_tp_ > std::chrono::seconds(5)) {
      last_stat_tp_ = now_tp;
      mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogInfo()
          << "[tcp_rx] (" << tag_ << ") STAT ok=" << ok_cnt_
          << " drop_throttle=" << drop_throttle_
          << " drop_nobuf=" << drop_nobuf_
          << " drop_disabled=" << drop_disabled_ << " bad_hdr=" << bad_hdr_
          << " unique_frameId=" << seen_frameids_.size();
    }
  }

  if (cfd_ >= 0) {
    ::close(cfd_);
    cfd_ = -1;
  }
  if (lfd_ >= 0) {
    ::close(lfd_);
    lfd_ = -1;
  }
}

// ====================== net::TcpDetSender ======================
bool net::TcpDetSender::EnsureSockLocked() {
  if (sock_ >= 0) return true;

  auto now = std::chrono::steady_clock::now();
  if (now < next_reconnect_) return false;
  next_reconnect_ = now + std::chrono::seconds(1);

  int fd = ::socket(AF_INET, SOCK_STREAM, 0);
  if (fd < 0) return false;

  int one = 1;
  ::setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one));
  timeval snd_to{0, 50 * 1000};
  ::setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &snd_to, sizeof(snd_to));
  ::setsockopt(fd, SOL_SOCKET, SO_KEEPALIVE, &one, sizeof(one));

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
  mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogInfo()
      << "[det_tx] connected to " << ip_ << ":" << port_;
  return true;
}

void net::TcpDetSender::CloseLocked() {
  if (sock_ >= 0) {
    ::close(sock_);
    sock_ = -1;
  }
}

void net::TcpDetSender::Send(const Adsfi::ImageData& img,
                             const std::vector<Det2D>& dets) {
  std::lock_guard<std::mutex> lk(mtx_);
  if (!EnsureSockLocked()) return;

  std::vector<uint8_t> buf;
  buf.reserve(64 + dets.size() * 24);

  push_u32(buf, kDET_MAGIC);
  push_u32(buf, 1u);
  push_u32(buf, seq_++);
  push_u32(buf, static_cast<uint32_t>(img.timestamp.sec));
  push_u32(buf, static_cast<uint32_t>(img.timestamp.nsec));
  push_u32(buf, static_cast<uint32_t>(img.width));
  push_u32(buf, static_cast<uint32_t>(img.height));
  push_u32(buf, static_cast<uint32_t>(dets.size()));

  char frame_id[32] = {0};
  if (!img.frameID.empty())
    std::snprintf(frame_id, sizeof(frame_id), "%s", img.frameID.c_str());
  push_bytes(buf, frame_id, sizeof(frame_id));

  for (const auto& d : dets) {
    push_f32(buf, d.cx);
    push_f32(buf, d.cy);
    push_f32(buf, d.w);
    push_f32(buf, d.h);
    push_u32(buf, static_cast<uint32_t>(d.cls));
    push_f32(buf, d.conf);
  }

  if (!send_all_det(sock_, buf.data(), buf.size())) {
    mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogWarn()
        << "[det_tx] send failed, will reconnect. errno=" << errno;
    CloseLocked();
  }
}

// ====================== Detection App ======================
constexpr int kImageWidth = 1920;
constexpr int kImageHeight = 1280;
constexpr int kModelW = 640;
constexpr int kModelH = 640;

class CameraDetectionApp {
 public:
  ~CameraDetectionApp() {
    Stop();
    for (auto& t : threadPool_)
      if (t.joinable()) t.join();
    (void)HafRelease(context_);
  }

  bool Initialize() {
    ::signal(SIGPIPE, SIG_IGN);
    if (HafInitialize(context_, contextParam_) != Adsfi::HAF_SUCCESS) {
      HAF_LOG_ERROR << "HafInitialize failed.";
      return false;
    }
    bool viz_ok = mdc::visual::Connect();
    HAF_LOG_INFO << "[viz] connected=" << viz_ok;
    return true;
  }

  bool Start(int infer_threads = 3) {
    if (!Initialize()) return false;

    InitPool(12);

    run_.store(true);
    stop_.store(false);

    infer_threads = std::max(1, std::min(infer_threads, 6));
    for (int i = 0; i < infer_threads; ++i) {
      threadPool_.emplace_back(&CameraDetectionApp::ObjectDetectionThread, this,
                               (uint32_t)i);
    }

    mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogInfo()
        << "[det] inference threads=" << infer_threads;
    return true;
  }

  void Stop() {
    stop_.store(true);
    run_.store(false);
    gq_cv.notify_all();
  }

  bool IsStop() const { return stop_.load(); }

 private:
  static inline void FillHeaderFromImage(mdc::visual::Header& hdr,
                                         const Adsfi::ImageData& img) {
    hdr.seq = img.seq;
    hdr.frameId = img.frameID;  // multi-cam key
    hdr.stamp.sec = img.timestamp.sec;
    hdr.stamp.nsec = img.timestamp.nsec;
  }

  bool PrepareDvppMemory(CameraDetection::ImageNnInference& nnInfer) {
    Adsfi::ImageData input;
    input.width = kImageWidth;
    input.height = kImageHeight;
    input.imageType = Adsfi::HAF_IMAGE_YUV420SP_NV12_UINT8;

    Adsfi::ImageData output;
    output.width = kModelW;
    output.height = kModelH;

    return nnInfer.PrepareDvppMemory(input, output);
  }

  bool PrepareImage4Model(CameraDetection::ImageNnInference& nnInfer,
                          Adsfi::ImageData& image,
                          Adsfi::ImageData& resizeOutImage) {
    image.imageType = Adsfi::HAF_IMAGE_YUV420SP_NV12_UINT8;
    image.bufferType = Adsfi::HAF_BUFFER_CPU;
    return nnInfer.ImageResize(image, resizeOutImage);
  }

  bool ModelUpdateInput(CameraDetection::ImageNnInference& nnInfer,
                        Adsfi::ImageData& image) {
    size_t index = 0U;
    constexpr int32_t RGB_SCALE = 3;
    return (nnInfer.DNNModelUpdateInput(image.rawData,
                                        image.width * image.height * RGB_SCALE,
                                        index) == Adsfi::HAF_SUCCESS);
  }

  struct Box {
    float cx, cy, w, h;
    float score;
    int class_id;
  };

  void PostProcess_v8(int32_t oriHeight, int32_t oriWidth,
                      const float* resultPtr_0, std::vector<Det2D>& out_dets) {
    const float conf_threshold = 0.6f;
    const float iou_threshold = 0.4f;
    const int num_classes = 9;
    const int n = 8400;

    const float rx = static_cast<float>(kModelW) / static_cast<float>(oriWidth);
    const float ry =
        static_cast<float>(kModelH) / static_cast<float>(oriHeight);

    std::vector<Box> boxes;
    boxes.reserve(256);

    for (int i = 0; i < n; ++i) {
      float cx = resultPtr_0[0 * n + i];
      float cy = resultPtr_0[1 * n + i];
      float w = resultPtr_0[2 * n + i];
      float h = resultPtr_0[3 * n + i];

      float best_score = 0.0f;
      int best_id = -1;
      for (int cls = 0; cls < num_classes; ++cls) {
        float score = resultPtr_0[(4 + cls) * n + i];
        if (score > best_score) {
          best_score = score;
          best_id = cls;
        }
      }
      if (best_score > conf_threshold) {
        boxes.push_back(Box{cx, cy, w, h, best_score, best_id});
      }
    }

    std::vector<cv::Rect> rects;
    std::vector<float> scores;
    rects.reserve(boxes.size());
    scores.reserve(boxes.size());

    for (const auto& b : boxes) {
      float x1 = b.cx - b.w * 0.5f;
      float y1 = b.cy - b.h * 0.5f;
      float x2 = b.cx + b.w * 0.5f;
      float y2 = b.cy + b.h * 0.5f;
      rects.emplace_back(cv::Point((int)x1, (int)y1),
                         cv::Point((int)x2, (int)y2));
      scores.emplace_back(b.score);
    }

    std::vector<int> indices;
    cv::dnn::NMSBoxes(rects, scores, conf_threshold, iou_threshold, indices);

    out_dets.clear();
    out_dets.reserve(indices.size());

    for (int idx : indices) {
      auto b = boxes[(size_t)idx];

      float x1 = b.cx - b.w * 0.5f;
      float y1 = b.cy - b.h * 0.5f;
      float x2 = b.cx + b.w * 0.5f;
      float y2 = b.cy + b.h * 0.5f;

      x1 /= rx;
      y1 /= ry;
      x2 /= rx;
      y2 /= ry;
      x1 = clampv(x1, 0.0f, (float)oriWidth);
      y1 = clampv(y1, 0.0f, (float)oriHeight);
      x2 = clampv(x2, 0.0f, (float)oriWidth);
      y2 = clampv(y2, 0.0f, (float)oriHeight);

      Det2D d;
      d.cx = (x1 + x2) * 0.5f;
      d.cy = (y1 + y2) * 0.5f;
      d.w = std::fabs(x2 - x1);
      d.h = std::fabs(y2 - y1);
      d.cls = b.class_id;
      d.conf = b.score;
      out_dets.emplace_back(d);
    }
  }

  bool PostPerception(CameraDetection::ImageNnInference& nnInfer,
                      int32_t oriHeight, int32_t oriWidth,
                      std::vector<Det2D>& dets) {
    void* outBuffer{};
    size_t bufferSize{};
    size_t index = 0;
    if (nnInfer.DNNModelGetOutputBuffer(index, &outBuffer, bufferSize) !=
        Adsfi::HAF_SUCCESS) {
      HAF_LOG_ERROR << "NN get output buffer failed index=" << index;
      return false;
    }
    float* resultPtr_0 = static_cast<float*>(outBuffer);
    PostProcess_v8(oriHeight, oriWidth, resultPtr_0, dets);
    return true;
  }

  bool ImageInference(CameraDetection::ImageNnInference& nnInfer,
                      std::shared_ptr<Adsfi::ImageData>& img,
                      std::vector<Det2D>& dets) {
    Adsfi::ImageData resizeOutImage;
    if (!PrepareImage4Model(nnInfer, *img, resizeOutImage)) return false;
    if (!ModelUpdateInput(nnInfer, resizeOutImage)) return false;
    if (nnInfer.DNNModelProcess() != Adsfi::HAF_SUCCESS) return false;
    if (!PostPerception(nnInfer, img->height, img->width, dets)) return false;
    return true;
  }

  mdc::visual::Publisher GetOrCreatePublisher(const std::string& frameId,
                                              std::string& out_topic) {
    std::lock_guard<std::mutex> lk(cam_pubs_mtx_);
    auto it = cam_pubs_.find(frameId);
    if (it != cam_pubs_.end()) {
      out_topic = it->second.first;
      return it->second.second;
    }

    std::string topic = MakeDetTopic(frameId);
    out_topic = topic;

    auto pub =
        mdc::visual::Publisher::Advertise<mdc::visual::ObjectArray>(topic);
    cam_pubs_[frameId] = {topic, pub};
    mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogInfo()
        << "[viz] Advertise topic=" << topic << " frameId=" << frameId;
    return pub;
  }

  // detdata send gate (global 30Hz)
  static constexpr int kSEND_HZ = 30;
  const std::chrono::milliseconds kSEND_PERIOD_{1000 / kSEND_HZ};
  std::chrono::steady_clock::time_point next_send_tp_{
      std::chrono::steady_clock::now()};
  std::mutex send_gate_mtx_;
  bool allow_send_now_() {
    std::lock_guard<std::mutex> lk(send_gate_mtx_);
    auto now = std::chrono::steady_clock::now();
    if (now < next_send_tp_) return false;
    do {
      next_send_tp_ += kSEND_PERIOD_;
    } while (next_send_tp_ < now);
    return true;
  }

  void ObjectDetectionThread(uint32_t instanceId) {
    const auto channelMax = 255U;
    const auto channelId = static_cast<int32_t>(instanceId % channelMax);
    CameraDetection::ImageNnInference nnInfer(modelFile_.c_str(), channelId);

    if (!PrepareDvppMemory(nnInfer)) {
      mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogError()
          << "[det] PrepareDvppMemory failed tid=" << instanceId;
      Stop();
      return;
    }
    if (!nnInfer.Initialize()) {
      mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogError()
          << "[det] nnInfer.Initialize failed tid=" << instanceId;
      Stop();
      return;
    }

    uint64_t det_cnt = 0;
    uint64_t infer_sum_us = 0;
    uint64_t infer_n = 0;

    while (!IsStop()) {
      auto item = pop_img_blocking(run_);
      if (!run_.load() || !item.img) break;

      std::vector<Det2D> dets;
      uint64_t t0_us = now_us();
      bool ok = ImageInference(nnInfer, item.img, dets);
      uint64_t t1_us = now_us();
      uint64_t infer_us = (t1_us > t0_us) ? (t1_us - t0_us) : 0;
      if (!ok) {
        mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogError()
            << "[det] inference failed tid=" << instanceId
            << " src=" << SrcName(item.src) << " frameId=" << item.img->frameID;
        ReleaseBuf(item.buf_idx);
        Stop();
        break;
      }

      infer_sum_us += infer_us;
      infer_n += 1;
      mdc::visual::ObjectArray objectArray{};
      FillHeaderFromImage(objectArray.header, *item.img);

      for (const auto& d : dets) {
        mdc::visual::Object obj{};
        obj.classification = d.cls;
        obj.classificationConfidence = d.conf;
        obj.textDisplay = "det";
        obj.boxImage.x = d.cx - d.w / 2;
        obj.boxImage.y = d.cy - d.h / 2;
        obj.boxImage.width = d.w;
        obj.boxImage.height = d.h;
        objectArray.objectList.emplace_back(std::move(obj));
      }

      std::string topic;
      auto pub = GetOrCreatePublisher(objectArray.header.frameId, topic);
      (void)pub.Publish(objectArray);

      // if ((++det_cnt % kDetDetailEveryN) == 0) {
      mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogInfo()
          << "[det] tid=" << instanceId << " src=" << SrcName(item.src)
          << " frameId=" << objectArray.header.frameId << " topic=" << topic
          << " dets=" << dets.size() << " infer_avg_ms="
          << (infer_n ? (infer_sum_us / infer_n) / 1000.0 : 0.0)
          << " q=" << g_queue.size();
      PrintDetPerFrame(objectArray.header.frameId, SrcName(item.src),
                       dets);  //  kDetDetailMax);
      // }

      if (allow_send_now_()) det_sender_.Send(*item.img, dets);
      ReleaseBuf(item.buf_idx);
    }
  }

 private:
  static constexpr uint32_t kDetDetailEveryN =
      30;  // 每N帧打印一次det详情(按线程计数)
  static constexpr uint32_t kDetDetailMax = 5;  // 每次最多打印多少个目标

  std::string modelFile_ = "/home/sshuser/yolov8s-det_all.om";

  Adsfi::HafContext context_{};
  Adsfi::HafContextParameters contextParam_{"", 0,
                                            Adsfi::HafDeviceAttr::HAF_VECTCORE};

  std::vector<std::thread> threadPool_;
  std::atomic<bool> stop_{false};
  std::atomic<bool> run_{false};

  net::TcpDetSender det_sender_{kDET_SINK_IP, kDET_SINK_PORT};

  std::unordered_map<std::string,
                     std::pair<std::string, mdc::visual::Publisher>>
      cam_pubs_;
  std::mutex cam_pubs_mtx_;
};

static std::unique_ptr<CameraDetectionApp> g_app;

// ================== Sample ==================

Sample::Sample()
    : swcPtr_(std::make_unique<mdc::camera_det_base::CameraDetBaseSwC>()),
      workFlag_(true) {}

Sample::~Sample() {
  if (workFlag_) Stop();
}

bool Sample::InitHandle() {
  mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogInfo()
      << "InitHandle.";
  return true;
}

void Sample::StopHandle() {
  mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogInfo()
      << "StopHandle.";
}

bool Sample::Init() {
  mdc::camera_det::CameraDetLogger::InitAppLogging();
  mdc::camera_det::CameraDetLogger::InitLoggerCtx("SPL", "camera_det log ctx");

  if (!swcPtr_) {
    mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogError()
        << "Failed to create SWC.";
    return false;
  }

  swcPtr_->SetInitCallback(std::bind(&Sample::InitHandle));
  swcPtr_->SetStopCallback(std::bind(&Sample::StopHandle));

  if (!swcPtr_->Init()) {
    mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogError()
        << "SWC init failed.";
    return false;
  }

  // Load enabled frameId list from ../conf/camera_det.conf (STRICT MODE)
  // Only frameIds listed in this file will enter inference.
  {
    bool ok = false;
    enabled_frameids_ =
        LoadEnabledFrameIdsFromDetConf("../conf/camera_det.conf", ok);
    if (!ok || !enabled_frameids_) {
      mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogError()
          << "[conf] ../conf/camera_det.conf open/parse failed. Detector will "
             "DROP ALL frames until file is fixed.";
      enabled_frameids_ =
          std::make_shared<std::unordered_set<std::string>>();  // empty => drop
                                                                // all
    } else {
      if (enabled_frameids_->empty()) {
        mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogWarn()
            << "[conf] camera_det.conf loaded but frameId list is EMPTY => "
               "DROP ALL frames (strict).";
      } else {
        std::ostringstream oss;
        oss << "[conf] enabled frameIds (" << enabled_frameids_->size()
            << "): ";
        for (const auto& fid : *enabled_frameids_) oss << fid << " ";
        mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogInfo()
            << oss.str();
      }
    }
  }

  g_app = std::make_unique<CameraDetectionApp>();
  if (!g_app->Start(8)) {
    mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogError()
        << "CameraDetectionApp start failed.";
    return false;
  }

  return true;
}

void Sample::Run() {
  CameraDecodedServiceInterfaceClientThreadPtr_ = std::make_unique<std::thread>(
      std::bind(&Sample::CameraDecodedServiceInterfaceClientRun, this));
}

void Sample::CameraDecodedServiceInterfaceClientRun() {
  surround_rx_.Configure(1000, "surround", RxSrc::SURROUND, enabled_frameids_);
  front_rx_.Configure(1001, "front", RxSrc::FRONT, enabled_frameids_);
  surround_rx_.Start(&workFlag_);
  front_rx_.Start(&workFlag_);

  mdc::camera_det::CameraDetLogger::GetLoggerIns("SPL")->LogInfo()
      << "[tcp_rx] started surround(1000) + front(1001)";

  while (workFlag_) std::this_thread::sleep_for(std::chrono::milliseconds(200));

  surround_rx_.Stop();
  front_rx_.Stop();
}

void Sample::Stop() {
  workFlag_ = false;

  if (g_app) {
    g_app->Stop();
    g_app.reset();
  }
  gq_cv.notify_all();

  if (CameraDecodedServiceInterfaceClientThreadPtr_ &&
      CameraDecodedServiceInterfaceClientThreadPtr_->joinable()) {
    CameraDecodedServiceInterfaceClientThreadPtr_->join();
  }
  CameraDecodedServiceInterfaceClientThreadPtr_ = nullptr;

  if (swcPtr_) swcPtr_->Stop();
}

}  // namespace mdc