/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2021. All rights reserved.
 * Description: adsfi sample
 */

#include "mdc/sample.h"

#include <chrono>
#include <functional>

#include "common/configs/config_gflags.h"
namespace mdc {
Sample::Sample()
    : swcPtr_(std::make_unique<mdc::chassisswc::ChassisswcSwC>()),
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

  memset(&control_cmd, 0, sizeof(control_cmd));
  memset(&vehicle_state, 0, sizeof(vehicle_state));

  // 创建 UDP socket，监听 56144
  socket_can_ = ::socket(AF_INET, SOCK_DGRAM, 0);
  if (socket_can_ < 0) {
    SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
        << "[RADAR-CAN] socket() failed, errno=" << errno << " ("
        << strerror(errno) << ")";
    return false;
  }

  int opt = 1;
  ::setsockopt(socket_can_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

  sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(56144);

  if (::bind(socket_can_, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) <
      0) {
    ::close(socket_can_);
    socket_can_ = -1;
    return false;
  }

  return true;
}

void Sample::Run() {
  ControlRecvThreadPtr_ = std::make_unique<std::thread>(
      std::bind(&Sample::ControlRecvThread, this));
  ControlBroadcastThreadPtr_ = std::make_unique<std::thread>(
      std::bind(&Sample::ControlBroadcastThread, this));

  PlanningRecvThreadPtr_ = std::make_unique<std::thread>(
      std::bind(&Sample::PlanningRecvThread, this));
  PlanningBroadcastThreadPtr_ = std::make_unique<std::thread>(
      std::bind(&Sample::PlanningBroadcastThread, this));

  ChassisCommunicationThreadPtr_ = std::make_unique<std::thread>(
      std::bind(&Sample::ChassisCommunicationThread, this));
  ChassisReportServiceInterfaceServerThreadPtr_ = std::make_unique<std::thread>(
      std::bind(&Sample::ChassisReportServiceInterfaceServerRun, this));
  //   ChassisCommandServiceInterfaceClientThreadPtr_ =
  //       std::make_unique<std::thread>(
  //           std::bind(&Sample::ChassisCommandServiceInterfaceClientRun,
  //           this));
}

void Sample::ChassisCommandSend() {
  if (!udp_client_ready_) return;

  if (FLAGS_enable_can_test) {
    std::istringstream iss(FLAGS_can_send_str);
    std::vector<uint32_t> numbers;
    std::string token;
    while (std::getline(iss, token, ',')) {
      token.erase(std::remove_if(token.begin(), token.end(), ::isspace),
                  token.end());
      uint32_t num;
      std::istringstream hexStream(token);
      if (hexStream >> std::hex >> num) {
        numbers.push_back(num);
      } else {
        AERROR << "Invalid hex number: " << token;
      }
    }
    AINFO << "numbers.size():" << numbers.size();
    if (numbers.size() <= 9 && numbers.size() > 0) {
      uint8_t frame[13] = {0};
      frame[0] = 0X88;
      frame[1] = ((numbers[0] & 0XFF000000) >> 24);
      frame[2] = ((numbers[0] & 0XFF0000) >> 16);
      frame[3] = ((numbers[0] & 0XFF00) >> 8);
      frame[4] = (numbers[0] & 0XFF);
      std::cout << "id: 0x" << std::hex << numbers[0] << std::endl;
      for (size_t i = 1; i < numbers.size(); i++) {
        frame[4 + i] = (numbers[i] & 0XFF);
        std::cout << "data[" << i - 1 << "]: " << std::hex << numbers[i]
                  << std::endl;
      }

      sendto(socket_can_, frame, sizeof(frame), 0, (sockaddr*)&udp_client_,
             udp_client_len_);
    } else {
      AINFO << "numbers.size() is err num";
    }

  } else {
    double v, w, brake;
    {
      std::lock_guard<std::mutex> lk(control_mutex_);
      v = control_cmd.speed;   // m/s
      w = -control_cmd.steer;  // rad/s
      brake = 5.0;
    }

    // 刹车优先
    // if (brake > 1e-6) {
    //   SendBrakeAll(brake);
    //   return;
    // }

    // 差速控制
    SendDifferential(v, w, 5.0);  // 5A 限流示例
  }
}

void Sample::SendCanUdp(int sock, const sockaddr_in& dst, socklen_t len,
                        uint32_t can_id, bool is_ext, const uint8_t* payload,
                        uint8_t payload_len) {
  uint8_t frame[1 + 4 + 8] = {0};
  frame[0] = 0x88;
  frame[1] = (can_id >> 24) & 0xFF;
  frame[2] = (can_id >> 16) & 0xFF;
  frame[3] = (can_id >> 8) & 0xFF;
  frame[4] = can_id & 0xFF;
  if (payload_len) memcpy(frame + 5, payload, payload_len);

  sendto(socket_can_, frame, sizeof(frame), 0, (sockaddr*)&udp_client_,
         udp_client_len_);
}

// ================= Differential Drive =================
// v_mps  : linear speed (m/s)
// w_rad  : angular speed (rad/s)
// current_limit_a : motor current limit (A)
void Sample::SendDifferential(double v_mps, double w_rad,
                              double current_limit_a) {
  if (!udp_client_ready_) return;

  // ---------- helpers ----------
  auto ClampI16 = [](double v) -> int16_t {
    if (v > 32767.0) return 32767;
    if (v < -32767.0) return -32767;
    return static_cast<int16_t>(std::llround(v));
  };
  auto WriteI16LE = [](uint8_t* p, int16_t v) {
    uint16_t u = static_cast<uint16_t>(v);
    p[0] = u & 0xFF;
    p[1] = (u >> 8) & 0xFF;
  };

  // ---------- 协议常量 ----------
  constexpr uint32_t CAN_ID_DIFF = 0x00861E06;  // 00 86 1E 06
  constexpr bool EXTENDED = true;

  // 文档给定的 PU 比例
  constexpr double KMH_TO_PU = 355.23;
  constexpr double DPS_TO_PU = 32767.0 / 2000.0;
  constexpr double A_TO_PU = 32767.0 / 75.0;

  // ---------- 单位换算 ----------
  const double v_kmh = v_mps * 3.6;
  const double w_dps = w_rad * 180.0 / M_PI;

  const int16_t linear_pu = ClampI16(v_kmh * KMH_TO_PU);
  const int16_t angular_pu = ClampI16(w_dps * DPS_TO_PU);
  const int16_t current_pu = ClampI16(current_limit_a * A_TO_PU);

  // ---------- payload ----------
  uint8_t payload[8];
  WriteI16LE(payload + 0, linear_pu);
  WriteI16LE(payload + 2, angular_pu);
  WriteI16LE(payload + 4, current_pu);

  // ---------- UDP-CAN frame ----------
  uint8_t frame[1 + 4 + 8] = {0};
  frame[0] = 0x88;  // bit7=扩展帧, len=6

  // CAN ID (big-endian)
  frame[1] = (CAN_ID_DIFF >> 24) & 0xFF;
  frame[2] = (CAN_ID_DIFF >> 16) & 0xFF;
  frame[3] = (CAN_ID_DIFF >> 8) & 0xFF;
  frame[4] = CAN_ID_DIFF & 0xFF;

  memcpy(frame + 5, payload, 6);
  int ret = sendto(socket_can_, frame, sizeof(frame), 0,
                   (sockaddr*)&udp_client_, udp_client_len_);

  if (ret != sizeof(frame)) {
    AERROR << "[SendDifferential] send failed errno=" << errno << " ("
           << strerror(errno) << ")";
  }
}

void Sample::SendBrakeAll(double brake_0_1) {
  uint32_t id = 0x00861E0F;
  double b = brake_0_1;
  if (b < 0.0) b = 0.0;
  if (b > 1.0) b = 1.0;
  int16_t pu = static_cast<int16_t>(std::llround(b * 32767.0));
  uint8_t payload[2];
  payload[0] = pu & 0xFF;
  payload[1] = (pu >> 8) & 0xFF;
  SendCanUdp(socket_can_, udp_client_, udp_client_len_, id, true, payload, 2);
}

void Sample::ChassisCommunicationThread() {
  AINFO << "ChassisCommunicationThread started";

  // ---- helpers ----
  auto ReadU32BE = [](const uint8_t* p) -> uint32_t {
    return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) |
           (uint32_t(p[2]) << 8) | uint32_t(p[3]);
  };
  auto ReadI16LE = [](const uint8_t* p) -> int16_t {
    return (int16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
  };

  // ---- constants for PU -> SI ----
  constexpr double I8_MAX = 127.0;
  constexpr double LIN_FS_KMH = 75.0;     // RobotData(09) 线速度满量程
  constexpr double ANG_FS_DPS = 2000.0;   // RobotData(09) 角速度满量程
  constexpr double EULER_FS_DEG = 180.0;  // 文档明确

  constexpr double KMH_TO_MPS = 1000.0 / 3600.0;
  constexpr double DEG_TO_RAD = M_PI / 180.0;

  constexpr double I16_MAX = 32767.0;  // IMU
  constexpr double I16_TO_DEG = 180.0 / I16_MAX;

  // ---- IDs ----
  constexpr uint32_t RX_PREFIX = 0x01821E00;
  constexpr uint32_t ID_ROBOT = RX_PREFIX | 0x09;
  constexpr uint32_t ID_IMU = RX_PREFIX | 0x0A;
  constexpr uint32_t ID_ODOM = RX_PREFIX | 0x0B;

  uint8_t buffer[2048];

  while (workFlag_) {
    sockaddr_in client{};
    socklen_t len = sizeof(client);

    int bytes = recvfrom(socket_can_, buffer, sizeof(buffer), 0,
                         (sockaddr*)&client, &len);
    if (bytes <= 0) {
      std::this_thread::sleep_for(std::chrono::milliseconds(5));
      continue;
    }

    // ---- 记录客户端，用于下发 ----
    if (!udp_client_ready_ ||
        client.sin_addr.s_addr != udp_client_.sin_addr.s_addr ||
        client.sin_port != udp_client_.sin_port) {
      udp_client_ = client;
      udp_client_len_ = len;
      udp_client_ready_ = true;
      AINFO << "[UDP] Client: " << inet_ntoa(client.sin_addr) << ":"
            << ntohs(client.sin_port);
    }

    if (bytes < 5) continue;

    // ---- header ----
    uint8_t header = buffer[0];
    bool is_extended = (header & 0x80) != 0;
    uint8_t payload_len = header & 0x7F;

    if (bytes < 1 + 4 + payload_len) {
      AERROR << "[UDP RX] invalid length";
      continue;
    }

    uint32_t can_id = ReadU32BE(&buffer[1]);
    const uint8_t* payload = &buffer[5];

    // ---- dispatch ----
    if (can_id == ID_ROBOT && payload_len == 8) {
      int8_t lin_pu = (int8_t)payload[0];
      int8_t ang_pu = (int8_t)payload[1];
      int8_t roll_pu = (int8_t)payload[5];
      int8_t pitch_pu = (int8_t)payload[6];
      int8_t yaw_pu = (int8_t)payload[7];

      double lin_kmh = lin_pu / I8_MAX * LIN_FS_KMH;
      double ang_dps = ang_pu / I8_MAX * ANG_FS_DPS;

      vehicle_state.speed = lin_kmh * KMH_TO_MPS;
      vehicle_state.steer = ang_dps * DEG_TO_RAD;

      // AINFO << "vehicle_state.speed:" << vehicle_state.speed;
      // AINFO << "vehicle_state.steer:" << vehicle_state.steer;
    } else if (can_id == ID_IMU && payload_len == 6) {
      int16_t roll = ReadI16LE(payload);
      int16_t pitch = ReadI16LE(payload + 2);
      int16_t yaw = ReadI16LE(payload + 4);

      double roll_rad = roll * I16_TO_DEG * DEG_TO_RAD;
      double pitch_rad = pitch * I16_TO_DEG * DEG_TO_RAD;
      double yaw_rad = yaw * I16_TO_DEG * DEG_TO_RAD;

      (void)roll_rad;
      (void)pitch_rad;
      (void)yaw_rad;

    } else if (can_id == ID_ODOM && payload_len == 8) {
      int16_t m0 = ReadI16LE(payload);
      int16_t m1 = ReadI16LE(payload + 2);
      int16_t m2 = ReadI16LE(payload + 4);
      int16_t m3 = ReadI16LE(payload + 6);

      (void)m0;
      (void)m1;
      (void)m2;
      (void)m3;
    }
  }
}

void Sample::ControlRecvThread() {
  AINFO << "[TCP:Control] Recv thread started (port 5100)";

  control_server_fd_ = socket(AF_INET, SOCK_STREAM, 0);
  int yes = 1;
  setsockopt(control_server_fd_, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_port = htons(5100);
  addr.sin_addr.s_addr = INADDR_ANY;

  bind(control_server_fd_, (sockaddr*)&addr, sizeof(addr));
  listen(control_server_fd_, 5);

  fd_set rset;

  while (workFlag_) {
    FD_ZERO(&rset);
    FD_SET(control_server_fd_, &rset);
    int max_fd = control_server_fd_;

    {
      std::lock_guard<std::mutex> lock(control_mutex_);
      for (int fd : control_client_fds_) {
        FD_SET(fd, &rset);
        max_fd = std::max(max_fd, fd);
      }
    }

    timeval tv{0, 10000};
    select(max_fd + 1, &rset, nullptr, nullptr, &tv);

    // new connection
    if (FD_ISSET(control_server_fd_, &rset)) {
      sockaddr_in cli{};
      socklen_t len = sizeof(cli);
      int cfd = accept(control_server_fd_, (sockaddr*)&cli, &len);
      {
        std::lock_guard<std::mutex> lock(control_mutex_);
        control_client_fds_.push_back(cfd);
        control_recv_buffers_[cfd] = "";
      }
      AINFO << "[TCP:Control] New client fd=" << cfd;
    }

    // recv control_cmd
    {
      std::lock_guard<std::mutex> lock(control_mutex_);
      std::vector<int> remove;

      for (int fd : control_client_fds_) {
        if (!FD_ISSET(fd, &rset)) continue;

        char buf[512];
        int n = recv(fd, buf, sizeof(buf), 0);

        if (n <= 0) {
          remove.push_back(fd);
          continue;
        }

        control_recv_buffers_[fd].append(buf, n);

        while (true) {
          auto& buffer = control_recv_buffers_[fd];
          size_t pos = buffer.find('\n');
          if (pos == std::string::npos) break;

          std::string line = buffer.substr(0, pos);
          buffer.erase(0, pos + 1);

          // AINFO << line;

          try {
            auto j = json::parse(line);
            if (j["type"] == "control_cmd") {
              control_cmd.speed = j.value("speed", control_cmd.speed);
              control_cmd.steer = j.value("steer", control_cmd.steer);
              AINFO << "control_cmd.speed:" << control_cmd.speed;
              AINFO << "control_cmd.steer:" << control_cmd.steer;
            }
          } catch (...) {
            AERROR << "[TCP:Control] JSON parse error: " << line;
          }
        }
      }

      for (int fd : remove) {
        close(fd);
        control_client_fds_.erase(std::remove(control_client_fds_.begin(),
                                              control_client_fds_.end(), fd),
                                  control_client_fds_.end());
      }
    }
  }
}

void Sample::PlanningRecvThread() {
  AINFO << "[TCP:Planning] Recv thread started (port 5200)";

  planning_server_fd_ = socket(AF_INET, SOCK_STREAM, 0);
  int yes = 1;
  setsockopt(planning_server_fd_, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_port = htons(5200);
  addr.sin_addr.s_addr = INADDR_ANY;

  bind(planning_server_fd_, (sockaddr*)&addr, sizeof(addr));
  listen(planning_server_fd_, 5);

  fd_set rset;

  while (workFlag_) {
    FD_ZERO(&rset);
    FD_SET(planning_server_fd_, &rset);
    int max_fd = planning_server_fd_;

    {
      std::lock_guard<std::mutex> lock(planning_mutex_);
      for (int fd : planning_client_fds_) {
        FD_SET(fd, &rset);
        max_fd = std::max(max_fd, fd);
      }
    }

    timeval tv{0, 20000};
    select(max_fd + 1, &rset, nullptr, nullptr, &tv);

    // new connection
    if (FD_ISSET(planning_server_fd_, &rset)) {
      sockaddr_in cli{};
      socklen_t len = sizeof(cli);
      int cfd = accept(planning_server_fd_, (sockaddr*)&cli, &len);
      {
        std::lock_guard<std::mutex> lock(planning_mutex_);
        planning_client_fds_.push_back(cfd);
        planning_recv_buffers_[cfd] = "";
      }
      AINFO << "[TCP:Planning] New client fd=" << cfd;
    }

    // recv planning messages（如有）
    {
      std::lock_guard<std::mutex> lock(planning_mutex_);
      std::vector<int> remove;

      for (int fd : planning_client_fds_) {
        if (!FD_ISSET(fd, &rset)) continue;

        char buf[512];
        int n = recv(fd, buf, sizeof(buf), 0);

        if (n <= 0) {
          remove.push_back(fd);
          continue;
        }

        planning_recv_buffers_[fd].append(buf, n);
      }

      for (int fd : remove) {
        close(fd);
        planning_client_fds_.erase(std::remove(planning_client_fds_.begin(),
                                               planning_client_fds_.end(), fd),
                                   planning_client_fds_.end());
      }
    }
  }
}

void Sample::ControlBroadcastThread() {
  AINFO << "[TCP:Control] Broadcast started";

  while (workFlag_) {
    std::vector<int> list;

    {
      std::lock_guard<std::mutex> lock(control_mutex_);
      list = control_client_fds_;
    }

    if (!list.empty()) {
      struct timeval tv;
      gettimeofday(&tv, nullptr);

      json j;
      j["type"] = "chassis_state";
      j["timestamp_sec"] = tv.tv_sec;
      j["timestamp_usec"] = tv.tv_usec;
      j["mode"] = vehicle_state.mode;
      j["speed"] = vehicle_state.speed;
      j["steer"] = vehicle_state.steer;

      std::string msg = j.dump() + "\n";

      for (int fd : list) {
        int ret = send(fd, msg.data(), msg.size(), MSG_NOSIGNAL);
        if (ret <= 0) {
          std::lock_guard<std::mutex> lock(control_mutex_);
          close(fd);
          control_client_fds_.erase(std::remove(control_client_fds_.begin(),
                                                control_client_fds_.end(), fd),
                                    control_client_fds_.end());
        }
      }
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(20));
  }
}

void Sample::PlanningBroadcastThread() {
  AINFO << "[TCP:Planning] Broadcast started";

  while (workFlag_) {
    std::vector<int> list;

    {
      std::lock_guard<std::mutex> lock(planning_mutex_);
      list = planning_client_fds_;
    }

    if (!list.empty()) {
      struct timeval tv;
      gettimeofday(&tv, nullptr);

      json j;
      j["type"] = "chassis_state";
      j["timestamp_sec"] = tv.tv_sec;
      j["timestamp_usec"] = tv.tv_usec;
      j["mode"] = vehicle_state.mode;
      j["speed"] = vehicle_state.speed;
      j["steer"] = vehicle_state.steer;
      std::string msg = j.dump() + "\n";
      for (int fd : list) {
        int ret = send(fd, msg.data(), msg.size(), MSG_NOSIGNAL);
        if (ret <= 0) {
          std::lock_guard<std::mutex> lock(planning_mutex_);
          close(fd);
          planning_client_fds_.erase(
              std::remove(planning_client_fds_.begin(),
                          planning_client_fds_.end(), fd),
              planning_client_fds_.end());
        }
      }
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(20));
  }
}

void Sample::ChassisReportServiceInterfaceServerRun() {
  if (!swcPtr_) {
    SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
        << "The swc object is empty.";
    return;
  }
  /* 获取本应用所有的发送端口，获取到的端口名对应MMC上本应用配置的发送端口名 */
  auto chassisReportServiceInterfaceServerPortVec =
      swcPtr_->GetChassisReportServiceInterfaceServerVec();
  while (workFlag_) {
    /* 遍历port name，获取服务端对象并发送数据 */
    for (const auto& portName : chassisReportServiceInterfaceServerPortVec) {
      if (!workFlag_) {
        return;
      }
      /* 获取发送端服务，其中portName对应MMC上配置的此应用对应的发送端portName
       * <关键接口> */
      auto serverPtr =
          swcPtr_->GetChassisReportServiceInterfaceServer(portName);
      if (!serverPtr) {
        SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
            << "Failed to initialize the instance: " << portName;
        continue;
      }

      auto data = std::make_shared<ara::chassis::mdcEventDataType>();
      /* Event事件，发送数据，非阻塞接口 <关键接口> */
      serverPtr->SendMdcEventData(data);

      ChassisCommandSend();
      std::this_thread::sleep_for(std::chrono::milliseconds(20U));
    }
  }
}
void Sample::ChassisCommandServiceInterfaceClientRun() {
  if (!swcPtr_) {
    SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
        << "The swc object is empty.";
    return;
  }
  /* 获取本应用所有的接收端口，获取到的端口名对应MMC上本应用配置的接收端口名 */
  auto chassisCommandServiceInterfaceClientPortVec =
      swcPtr_->GetChassisCommandServiceInterfaceClientVec();
  while (workFlag_) {
    /* 遍历port name，获取客户端对象并注册接收到数据后的回调函数 */
    for (const auto& portName : chassisCommandServiceInterfaceClientPortVec) {
      if (!workFlag_) {
        return;
      }
      /* 获取接收端服务，其中portName对应MMC上配置的此应用对应的接收端portName
       * <关键接口> */
      auto clientPtr =
          swcPtr_->GetChassisCommandServiceInterfaceClient(portName);
      if (!clientPtr) {
        SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
            << "Failed to initialize the instance: " << portName;
        continue;
      }
      /* Event事件，注册接收到数据后的回调函数,
       * 此操作必须且在获取数据前执行，执行后才能正常接收数据,
       * 详情可参考用户文档 */
      clientPtr->RegisterMdcEventNotifyHandler(
          std::bind(&Sample::ReceiveAraChassiscmdMdcEventDataHandle,
                    std::placeholders::_1));
      /* 获取数据，非阻塞方式 <关键接口> */
      auto oneData = clientPtr->GetMdcEventOneData();
      /* 获取数据，一次获取5个数据，非阻塞方式 <关键接口> */
      auto nData = clientPtr->GetMdcEventNdata(5U);
      /* 获取数据，阻塞式接口，超时时间为1000ms <关键接口> */
      auto oneDataBlocking = clientPtr->GetMdcEventOneDataBlocking(1000U);
    }
  }
}

void Sample::Stop() {
  workFlag_ = false;

  if (ControlRecvThreadPtr_ && ControlRecvThreadPtr_->joinable())
    ControlRecvThreadPtr_->join();
  ControlRecvThreadPtr_ = nullptr;

  if (ControlBroadcastThreadPtr_ && ControlBroadcastThreadPtr_->joinable())
    ControlBroadcastThreadPtr_->join();
  ControlBroadcastThreadPtr_ = nullptr;

  if (PlanningRecvThreadPtr_ && PlanningRecvThreadPtr_->joinable())
    PlanningRecvThreadPtr_->join();
  PlanningRecvThreadPtr_ = nullptr;

  if (PlanningBroadcastThreadPtr_ && PlanningBroadcastThreadPtr_->joinable())
    PlanningBroadcastThreadPtr_->join();
  PlanningBroadcastThreadPtr_ = nullptr;

  if ((ChassisCommunicationThreadPtr_ != nullptr) &&
      (ChassisCommunicationThreadPtr_->joinable())) {
    ChassisCommunicationThreadPtr_->join();
  }
  ChassisCommunicationThreadPtr_ = nullptr;

  if ((ChassisReportServiceInterfaceServerThreadPtr_ != nullptr) &&
      (ChassisReportServiceInterfaceServerThreadPtr_->joinable())) {
    ChassisReportServiceInterfaceServerThreadPtr_->join();
  }
  ChassisReportServiceInterfaceServerThreadPtr_ = nullptr;

  if ((ChassisCommandServiceInterfaceClientThreadPtr_ != nullptr) &&
      (ChassisCommandServiceInterfaceClientThreadPtr_->joinable())) {
    ChassisCommandServiceInterfaceClientThreadPtr_->join();
  }
  ChassisCommandServiceInterfaceClientThreadPtr_ = nullptr;

  // ---- 强制关闭所有阻塞的 socket，让线程立即退出 ----
  if (control_server_fd_ > 0) {
    close(control_server_fd_);
    control_server_fd_ = -1;
  }
  if (planning_server_fd_ > 0) {
    close(planning_server_fd_);
    planning_server_fd_ = -1;
  }
  if (socket_can_ > 0) {
    close(socket_can_);
    socket_can_ = -1;
  }

  // 唤醒所有客户端 socket
  {
    std::lock_guard<std::mutex> lk(control_mutex_);
    for (int fd : control_client_fds_) close(fd);
    control_client_fds_.clear();
  }
  {
    std::lock_guard<std::mutex> lk(planning_mutex_);
    for (int fd : planning_client_fds_) close(fd);
    planning_client_fds_.clear();
  }

  SPL_LOG_SPACE::GetLoggerIns("SPL")->LogInfo()
      << "Thread resources reclaimed successfully..";
  if (!swcPtr_) {
    SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
        << "The swc object is empty.";
    return;
  }
  swcPtr_->Stop();
}

void Sample::ReceiveAraChassiscmdMdcEventDataHandle(
    const ara::chassiscmd::mdcEventDataType& data) {
  SPL_LOG_SPACE::GetLoggerIns("SPL")->LogInfo()
      << "Do something when receiving mdcEvent data";
}

}  // namespace mdc