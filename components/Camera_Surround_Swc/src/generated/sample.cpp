/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2021. All rights reserved.
 * Description: adsfi sample
 */

#include "mdc/sample.h"

#include <chrono>
#include <functional>

namespace mdc {

Sample::Sample()
    : swcPtr_(std::make_unique<mdc::camerasurroundswc::CamerasurroundswcSwC>()),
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
  SPL_LOG_SPACE::InitAppLogging();
  SPL_LOG_SPACE::InitLoggerCtx("SPL", "sample log contex");

  if (!swcPtr_) {
    SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
        << "Failed to create the SWC object.";
    return false;
  }
  swcPtr_->SetInitCallback(std::bind(&Sample::InitHandle));
  swcPtr_->SetStopCallback(std::bind(&Sample::StopHandle));
  if (!swcPtr_->Init()) {
    SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
        << "SWC initialization failed.";
    return false;
  }

  ::signal(SIGPIPE, SIG_IGN);

  // mviz connect
  bool vis_ok = mdc::visual::Connect();
  std::cout << (vis_ok ? "mdc::visual::Connect Yes!"
                       : "mdc::visual::Connect No!")
            << "\n";

  // 1) 读取 ../conf/camera.conf
  const std::string confPath = "../conf/camera.conf";
  auto confs = detail::ParseCameraConf(confPath);

  // fallback：若配置为空就默认 C1/C2/C3
  if (confs.empty()) {
    std::cerr << "[camconf] ERROR: no valid config, fallback to C1/C2/C3\n";
    std::vector<std::string> slots = {"C1", "C2", "C3"};
    for (auto& s : slots) {
      detail::CamConf c;
      c.slotId = s;
      (void)detail::SlotToCameraId(s, c.cameraId);
      c.moduleName = "HUAWEI_BU18TM41_OX03C10";
      c.fov = 200;
      c.fps = 30;
      c.width = 1920;
      c.height = 1280;
      c.streamDepth = (s == "C1") ? 2U : 10U;
      c.clusterId = 0U;
      c.frameId = detail::MakeFrameId(c.cameraId);
      c.vencCh = detail::GetVencChannelId(c.cameraId);
      confs.push_back(c);
    }
  }

  // 2) 保存并打印“自动反馈”：cameraId / frameId / vencCh
  camConfById_.clear();
  std::cout << "========== Camera Mapping (Slot->CamId->FrameId->VencCh) "
               "==========\n";
  for (const auto& c : confs) {
    std::cout << "SlotID=" << c.slotId << " cameraId=" << c.cameraId
              << " frameId=" << c.frameId << " vencCh=" << c.vencCh << " "
              << c.width << "x" << c.height << " fps=" << c.fps
              << " streamDepth=" << c.streamDepth << "\n";
    camConfById_[c.cameraId] = c;
  }

  // 3) mviz publisher：topic = frameId
  imagePubs_.clear();
  for (const auto& kv : camConfById_) {
    const auto& c = kv.second;
    auto pub = std::make_shared<mdc::visual::Publisher>(
        mdc::visual::Publisher::Advertise<mdc::visual::Image>(c.frameId));
    imagePubs_[c.cameraId] = pub;
    std::cout << "[mviz] Advertise topic=" << c.frameId
              << " for cam=" << c.cameraId << "\n";
  }

  // 4) HafInitialize
  Adsfi::HafContextParameters contextParam = {
      "", 0, Adsfi::HafDeviceAttr::HAF_VECTCORE};
  Adsfi::HafStatus ret = HafInitialize(hafCtx_, contextParam);
  if (ret != Adsfi::HAF_SUCCESS) {
    std::cerr << "[haf] HafInitialize failed ret=" << ret << "\n";
    return false;
  }

  // 5) TCP Sender 配置（独立线程 + 回调打印结果）
  tcpSender_.Configure("192.168.13.1", 1000, 100, 64);
  tcpSender_.SetResultCallback([](const net::SendResult& r) {
    if (!r.ok) {
      std::cerr << "[tcpsender] FAIL cam=" << r.cam_id << " seq=" << r.seq
                << " bytes=" << r.bytes << " dropped=" << r.dropped_in_batch
                << " errno=" << r.err_no << "\n";
    }
  });

  return true;
}

void Sample::Run() {
  // 先启动 TCP sender 线程
  tcpSender_.Start();

  CameraDecodedServiceInterfaceServerThreadPtr_ = std::make_unique<std::thread>(
      std::bind(&Sample::CameraDecodedServiceInterfaceServerRun, this));
}

void Sample::CameraDecodedServiceInterfaceServerRun() {
  if (!swcPtr_) {
    SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
        << "The swc object is empty.";
    return;
  }

  // 获取本应用所有的发送端口名
  auto portVec = swcPtr_->GetCameraDecodedServiceInterfaceServerVec();
  if (portVec.empty()) {
    std::cerr << "[swc] no server ports in MMC config.\n";
  }

  // 预先拿到 serverPtr（拿不到就跳过该 port）
  std::vector<std::shared_ptr<
      mdc::camerasurroundswc::CameraDecodedServiceInterfaceServer>>
      servers;
  for (const auto& portName : portVec) {
    auto serverPtr = swcPtr_->GetCameraDecodedServiceInterfaceServer(portName);
    if (!serverPtr) {
      SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
          << "Failed to initialize the instance: " << portName;
      continue;
    }
    servers.push_back(serverPtr);
  }

  // ===== CameraInit（来自 camera.conf）=====
  std::vector<mdc::camera::CameraAccessConfig> access;
  access.reserve(camConfById_.size());
  for (const auto& kv : camConfById_) {
    const auto& c = kv.second;
    mdc::camera::CameraAccessConfig cfg{};
    cfg.moduleName = c.moduleName.c_str();
    cfg.cameraId = c.cameraId;
    cfg.fov = c.fov;
    cfg.fps = c.fps;
    cfg.width = c.width;
    cfg.height = c.height;
    cfg.streamDepth = c.streamDepth;
    cfg.clusterId = c.clusterId;
    access.push_back(cfg);
  }

  // mbuf + retry
  for (;;) {
    if (!workFlag_) return;
    ara::rm::RegisterHisiResource();
    MDCMbufSysInit();
    if (mdc::camera::CameraInit(access) == 0) break;
    MDCMbufSysExit();
    std::cerr << "[camera] CameraInit failed, retry in 2s...\n";
    std::this_thread::sleep_for(std::chrono::seconds(2));
  }

  // ===== 主循环 =====
  while (workFlag_) {
    // 1) SWC Event 保活（按你原来的逻辑）
    for (auto& s : servers) {
      auto data = std::make_shared<
          mdc::cam::camera::cameraPublishDecodedEventDataType>();
      s->SendCameraPublishDecodedEventData(data);
    }

    // 2) 等待 camera 事件
    std::vector<uint32_t> camIds = mdc::camera::CameraWaitEvents(1000);
    for (const auto& cam : camIds) {
      std::vector<mdc::camera::CameraData> camDatas;
      if (mdc::camera::CameraGetData(cam, camDatas, 1000) != 0) continue;

      for (auto& camData : camDatas) {
        void* nv12Ptr = nullptr;
        size_t nv12Len = 0;
        camData.yuvData.GetDataLen(nv12Len);
        camData.yuvData.GetBuffData(nv12Ptr, nv12Len);
        if (!nv12Ptr || nv12Len == 0) {
          camData.yuvData.Free();
          continue;
        }

        // 查配置（宽高/FrameId）
        uint32_t w = 1920, h = 1280;
        std::string frameId = detail::MakeFrameId(cam);
        auto itc = camConfById_.find(cam);
        if (itc != camConfById_.end()) {
          w = itc->second.width;
          h = itc->second.height;
          frameId = itc->second.frameId;
        }

        const uint32_t expected = w * h * 3 / 2;
        if (nv12Len < expected) {
          std::cerr << "[camera] nv12Len too small cam=" << cam
                    << " len=" << nv12Len << " expected=" << expected << "\n";
          camData.yuvData.Free();
          continue;
        }

        timespec rt{};
        clock_gettime(CLOCK_REALTIME, &rt);
        const uint32_t ts_sec = static_cast<uint32_t>(rt.tv_sec);
        const uint32_t ts_nsec = static_cast<uint32_t>(rt.tv_nsec);

        // ===== A) NV12 -> TCP Sender（独立线程发送）=====
        uint8_t* buf = new (std::nothrow) uint8_t[expected];
        if (buf) {
          std::memcpy(buf, nv12Ptr, expected);
          net::Nv12Frame f;
          f.cam_id = cam;
          f.width = w;
          f.height = h;
          f.stamp_sec = ts_sec;
          f.stamp_nsec = ts_nsec;
          f.frame_id = frameId;
          f.buf = net::Buffer(buf, expected, [](uint8_t* p) { delete[] p; });
          (void)tcpSender_.Enqueue(std::move(f));
        }

        // ===== B) NV12 -> H.265 编码 -> mviz 发布（topic = frameId）=====
        Adsfi::HafVenc* venc = vencMgr_.GetOrCreate(cam, w, h);
        if (venc) {
          Adsfi::ImageData srcImage{};
          srcImage.width = w;
          srcImage.height = h;
          srcImage.dataSize = expected;
          srcImage.bufferType = Adsfi::HAF_BUFFER_CPU;
          srcImage.imageType = Adsfi::HAF_IMAGE_YUV420SP_NV12_UINT8;
          srcImage.rawData = static_cast<uint8_t*>(nv12Ptr);

          (void)venc->SendFrame(srcImage);

          Adsfi::VencStream stream;
          if (venc->GetStream(stream) == Adsfi::HAF_SUCCESS && stream.pack &&
              stream.pack_cnt > 0) {
            std::vector<uint8_t> h265_frame;
            h265_frame.reserve(64 * 1024);

            for (unsigned int i = 0; i < stream.pack_cnt; ++i) {
              auto& p = stream.pack[i];
              if (!p.addr) continue;
              uint32_t valid_len = (p.len > p.offset) ? (p.len - p.offset) : 0;
              if (valid_len == 0) continue;
              uint8_t* addr = static_cast<uint8_t*>(p.addr) + p.offset;
              h265_frame.insert(h265_frame.end(), addr, addr + valid_len);
            }

            if (!h265_frame.empty()) {
              auto annexb = detail::TrimToFirstStartCode(h265_frame);
              if (!annexb.empty()) h265_frame.swap(annexb);

              auto itp = imagePubs_.find(cam);
              if (itp != imagePubs_.end() && itp->second) {
                mdc::visual::Image image;
                image.header.frameId = frameId;
                image.header.seq = imgSeq_++;
                image.header.stamp = mdc::visual::Times{ts_sec, ts_nsec};
                image.frameData.assign(h265_frame.begin(), h265_frame.end());

                bool ok = itp->second->Publish(image);
                std::cout << "[mviz] cam=" << cam << " topic=" << frameId
                          << " publish " << (ok ? "OK" : "FAIL")
                          << " bytes=" << h265_frame.size() << "\n";
              }
            }

            venc->ReleaseStream(stream);
          }
        }

        camData.yuvData.Free();
      }
    }
  }

  vencMgr_.Reset();
  (void)mdc::camera::CameraDeinit();
  MDCMbufSysExit();
}

void Sample::Stop() {
  workFlag_ = false;

  if ((CameraDecodedServiceInterfaceServerThreadPtr_ != nullptr) &&
      (CameraDecodedServiceInterfaceServerThreadPtr_->joinable())) {
    CameraDecodedServiceInterfaceServerThreadPtr_->join();
  }
  CameraDecodedServiceInterfaceServerThreadPtr_ = nullptr;

  // 停止 TCP sender
  tcpSender_.Stop();

  SPL_LOG_SPACE::GetLoggerIns("SPL")->LogInfo()
      << "Thread resources reclaimed successfully..";

  if (!swcPtr_) {
    SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
        << "The swc object is empty.";
    return;
  }
  swcPtr_->Stop();
}

}  // namespace mdc
