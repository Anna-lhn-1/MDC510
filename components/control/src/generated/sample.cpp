/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2021. All rights reserved.
 * Description: adsfi sample
 */

#include "mdc/sample.h"

#include <chrono>
#include <functional>

#include "common/log.h"
#include "common/math/quaternion.h"
#include "mviz/utils.h"
using mdc::common::math::HeadingToQuaternion;
namespace mdc {
mdc::visual::Publisher Sample::mpc_path_pub_{};
Sample::Sample()
    : swcPtr_(std::make_unique<mdc::control_base::ControlBaseSwC>()),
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

  if (!control_component.Init()) return false;

  mpc_path_pub_ = mdc::visual::Publisher::Advertise<mdc::visual::Path>(
      ara::core::String("/mdc/control/mpc_path"));
  return true;
}

void Sample::Run() {
  ChassisSendThreadPtr_ = std::make_unique<std::thread>(
      std::bind(&Sample::ChassisSendThread, this));
  ChassisRecvThreadPtr_ = std::make_unique<std::thread>(
      std::bind(&Sample::ChassisRecvThread, this));
  //   ChassisCommandServiceInterfaceServerThreadPtr_ =
  //       std::make_unique<std::thread>(
  //           std::bind(&Sample::ChassisCommandServiceInterfaceServerRun,
  //           this));
  LocationInfoIntfClientThreadPtr_ = std::make_unique<std::thread>(
      std::bind(&Sample::LocationInfoIntfClientRun, this));
  PlanningResultIntfClientThreadPtr_ = std::make_unique<std::thread>(
      std::bind(&Sample::PlanningResultIntfClientRun, this));
  //   ChassisReportServiceInterfaceClientThreadPtr_ =
  //   std::make_unique<std::thread>(
  //       std::bind(&Sample::ChassisReportServiceInterfaceClientRun, this));
}

void Sample::ChassisSendThread() {
  const char* ip = "192.168.13.1";
  int port = 5100;  // ★ 使用控制模块双向端口 5100

  while (workFlag_) {
    // === 如果未连接，尝试连接（不阻塞控制逻辑） ===
    if (chassis_fd_ < 0) {
      chassis_fd_ = socket(AF_INET, SOCK_STREAM, 0);

      sockaddr_in addr{};
      addr.sin_family = AF_INET;
      addr.sin_port = htons(port);
      inet_pton(AF_INET, ip, &addr.sin_addr);

      AINFO << "[TCP] Control connecting to Chassis:5100 ...";

      if (connect(chassis_fd_, (sockaddr*)&addr, sizeof(addr)) != 0) {
        AERROR << "[TCP] Control connect failed errno=" << errno;
        close(chassis_fd_);
        chassis_fd_ = -1;
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        continue;
      }

      AINFO << "[TCP] Control connected to Chassis (5100)";
      chassis_recv_buffer_.clear();
    }

    // ==== 计算控制指令 ====
    timeval startTime;
    gettimeofday(&startTime, nullptr);

    {
      std::lock_guard<std::mutex> lock(mutex_);
      latest_chassis_ = std::make_shared<mdc::canbus::Chassis>(chassis_);
      latest_trajectory_ =
          std::make_shared<mdc::planning::ADCTrajectory>(trajectory_);
      latest_localization_ =
          std::make_shared<mdc::localization::LocalizationEstimate>(
              localization_);
    }

    mdc::control::ControlCommand control_command;
    control_component.Proc(latest_chassis_, latest_trajectory_,
                           latest_localization_, &control_command);

    MvizPublish(control_command);
    // ==== 发送 JSON ====
    struct timeval tv;
    gettimeofday(&tv, nullptr);

    nlohmann::json j;
    j["type"] = "control_cmd";
    j["timestamp_sec"] = tv.tv_sec;
    j["timestamp_usec"] = tv.tv_usec;
    j["speed"] = control_command.speed();
    j["steer"] = control_command.steering_target();

    std::string msg = j.dump() + "\n";

    // AINFO << msg;

    int ret = send(chassis_fd_, msg.c_str(), msg.size(), MSG_DONTWAIT);

    if (ret <= 0) {
      AERROR << "[TCP] Control SEND failed errno=" << errno << " → reconnect";
      close(chassis_fd_);
      chassis_fd_ = -1;
      continue;
    }

    // ==== 控制周期保持 50Hz ====
    const double frequency = 50.0;
    const uint32_t usScaler = 1000U;
    timeval endTime;
    gettimeofday(&endTime, nullptr);
    double timeCost =
        (endTime.tv_sec - startTime.tv_sec) * usScaler * usScaler +
        (endTime.tv_usec - startTime.tv_usec);  // us
    AINFO << "Control Compute Cost : " << timeCost / usScaler << "ms";
    int sleepTime =
        usScaler * usScaler * usScaler / frequency - timeCost * usScaler;
    sleepTime = sleepTime < 0 ? 0 : sleepTime;

    std::this_thread::sleep_for(std::chrono::nanoseconds(sleepTime));
  }
}

void Sample::ChassisRecvThread() {
  char buf[1024];

  while (workFlag_) {
    if (chassis_fd_ < 0) {
      std::this_thread::sleep_for(std::chrono::milliseconds(50));
      continue;
    }

    int n = recv(chassis_fd_, buf, sizeof(buf), MSG_DONTWAIT);

    if (n > 0) {
      // ==== 正常收到数据 ====
      chassis_recv_buffer_.append(buf, n);

      // ==== 粘包处理 ====
      while (true) {
        size_t pos = chassis_recv_buffer_.find('\n');
        if (pos == std::string::npos) break;

        std::string line = chassis_recv_buffer_.substr(0, pos);
        chassis_recv_buffer_.erase(0, pos + 1);
        if (line.empty()) continue;

        try {
          auto j = nlohmann::json::parse(line);

          if (j["type"] == "chassis_state") {
            // AINFO << "[TCP] Control recv chassis JSON: " << line;

            double chassis_mode = j.value("mode", 0);
            double chassis_speed = j.value("speed", 0.0);
            double chassis_steer = j.value("steer", 0.0);
            double timestamp_sec = j.value("timestamp_sec", 0);
            double timestamp_usec = j.value("timestamp_usec", 0);

            std::lock_guard<std::mutex> lock(mutex_);

            chassis_.Clear();
            chassis_.mutable_header()->set_frame_id("chassis");
            chassis_.mutable_header()->set_timestamp_sec(timestamp_sec +
                                                         timestamp_usec * 1e-6);

            chassis_.set_speed_mps(chassis_speed);
            chassis_.set_steering_angle(chassis_steer);

            if (chassis_mode == 1) {
              chassis_.set_driving_mode(
                  mdc::canbus::Chassis::COMPLETE_AUTO_DRIVE);
            } else {
              chassis_.set_driving_mode(mdc::canbus::Chassis::COMPLETE_MANUAL);
            }
          }

        } catch (std::exception& e) {
          AERROR << "[TCP] JSON parse error: " << e.what() << " line=" << line;
        }
      }

      continue;  // 继续下一次 recv()
    }

    // ============ n == 0 → 连接被关闭 ============
    if (n == 0) {
      AERROR << "[TCP] Control RECV closed by peer → reconnect";
      close(chassis_fd_);
      chassis_fd_ = -1;
      continue;
    }

    // ============ n < 0 → 检查错误类型 ============
    if (errno == EAGAIN || errno == EWOULDBLOCK) {
      // ★ 重要：非阻塞下无数据 → 不要 close，不要重连
      std::this_thread::sleep_for(std::chrono::milliseconds(5));
      continue;
    }

    // ============ 真正错误时重连 ============
    AERROR << "[TCP] Control RECV error errno=" << errno << " → reconnect";
    close(chassis_fd_);
    chassis_fd_ = -1;
  }
}

void Sample::ChassisCommandServiceInterfaceServerRun() {
  if (!swcPtr_) {
    SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
        << "The swc object is empty.";
    return;
  }
  /* 获取本应用所有的发送端口，获取到的端口名对应MMC上本应用配置的发送端口名 */
  auto chassisCommandServiceInterfaceServerPortVec =
      swcPtr_->GetChassisCommandServiceInterfaceServerVec();
  while (workFlag_) {
    /* 遍历port name，获取服务端对象并发送数据 */
    for (const auto& portName : chassisCommandServiceInterfaceServerPortVec) {
      if (!workFlag_) {
        return;
      }
      /* 获取发送端服务，其中portName对应MMC上配置的此应用对应的发送端portName
       * <关键接口> */
      auto serverPtr =
          swcPtr_->GetChassisCommandServiceInterfaceServer(portName);
      if (!serverPtr) {
        SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
            << "Failed to initialize the instance: " << portName;
        continue;
      }
      auto data = std::make_shared<ara::chassiscmd::mdcEventDataType>();
      /* Event事件，发送数据，非阻塞接口 <关键接口> */
      serverPtr->SendMdcEventData(data);
      std::this_thread::sleep_for(std::chrono::milliseconds(500U));
    }
  }
}
void Sample::LocationInfoIntfClientRun() {
  if (!swcPtr_) {
    SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
        << "The swc object is empty.";
    return;
  }
  /* 获取本应用所有的接收端口，获取到的端口名对应MMC上本应用配置的接收端口名 */
  auto locationInfoIntfClientPortVec = swcPtr_->GetLocationInfoIntfClientVec();
  while (workFlag_) {
    /* 遍历port name，获取客户端对象并注册接收到数据后的回调函数 */
    for (const auto& portName : locationInfoIntfClientPortVec) {
      if (!workFlag_) {
        return;
      }
      /* 获取接收端服务，其中portName对应MMC上配置的此应用对应的接收端portName
       * <关键接口> */
      auto clientPtr = swcPtr_->GetLocationInfoIntfClient(portName);
      if (!clientPtr) {
        SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
            << "Failed to initialize the instance: " << portName;
        continue;
      }
      /* Event事件，注册接收到数据后的回调函数,
       * 此操作必须且在获取数据前执行，执行后才能正常接收数据,
       * 详情可参考用户文档 */
      clientPtr->RegisterLocationInfoNotifyHandler(std::bind(
          &Sample::ReceiveAdsfiLocationInfoDataHandle, std::placeholders::_1));
      /* 获取数据，非阻塞方式 <关键接口> */
      auto oneData = clientPtr->GetLocationInfoOneData();
      /* 获取数据，一次获取5个数据，非阻塞方式 <关键接口> */
      auto nData = clientPtr->GetLocationInfoNdata(5U);
      /* 获取数据，阻塞式接口，超时时间为1000ms <关键接口> */
      auto oneDataBlocking = clientPtr->GetLocationInfoOneDataBlocking(1000U);
      if (oneDataBlocking == nullptr) {
        AERROR << "Get LocationInfo OneDataBlocking is null.";
        continue;
      }
      {
        std::lock_guard<std::mutex> lock(mutex_);
        std::string frame_id = oneDataBlocking->header.frameId;
        double timestamp_sec = oneDataBlocking->header.stamp.sec +
                               oneDataBlocking->header.stamp.nsec * 1e-9;
        // AINFO << "frame_id:" << frame_id << ", timestamp_sec:" << std::fixed
        //       << std::setprecision(9) << timestamp_sec;
        localization_.mutable_header()->set_frame_id(frame_id);
        localization_.mutable_header()->set_timestamp_sec(timestamp_sec);
        localization_.mutable_pose()->mutable_position()->set_x(
            oneDataBlocking->pose.pose.position.x);
        localization_.mutable_pose()->mutable_position()->set_y(
            oneDataBlocking->pose.pose.position.y);
        localization_.mutable_pose()->mutable_position()->set_z(
            oneDataBlocking->pose.pose.position.z);
        localization_.mutable_pose()->mutable_orientation()->set_qw(
            oneDataBlocking->pose.pose.orientation.w);
        localization_.mutable_pose()->mutable_orientation()->set_qx(
            oneDataBlocking->pose.pose.orientation.x);
        localization_.mutable_pose()->mutable_orientation()->set_qy(
            oneDataBlocking->pose.pose.orientation.y);
        localization_.mutable_pose()->mutable_orientation()->set_qz(
            oneDataBlocking->pose.pose.orientation.z);
        localization_.mutable_pose()->mutable_linear_velocity()->set_x(
            oneDataBlocking->velocity.twist.linear.x);
        localization_.mutable_pose()->mutable_linear_velocity()->set_y(
            oneDataBlocking->velocity.twist.linear.y);
        localization_.mutable_pose()->mutable_linear_velocity()->set_z(
            oneDataBlocking->velocity.twist.linear.z);
        localization_.mutable_pose()->mutable_angular_velocity_vrf()->set_x(
            oneDataBlocking->velocity.twist.angular.x);
        localization_.mutable_pose()->mutable_angular_velocity_vrf()->set_y(
            oneDataBlocking->velocity.twist.angular.y);
        localization_.mutable_pose()->mutable_angular_velocity_vrf()->set_z(
            oneDataBlocking->velocity.twist.angular.z);
        localization_.mutable_pose()->mutable_linear_acceleration_vrf()->set_x(
            oneDataBlocking->acceleration.accel.linear.x);
        localization_.mutable_pose()->mutable_linear_acceleration_vrf()->set_y(
            oneDataBlocking->acceleration.accel.linear.y);
        localization_.mutable_pose()->mutable_linear_acceleration_vrf()->set_z(
            oneDataBlocking->acceleration.accel.linear.z);
      }
    }
  }
}
void Sample::PlanningResultIntfClientRun() {
  if (!swcPtr_) {
    SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
        << "The swc object is empty.";
    return;
  }
  /* 获取本应用所有的接收端口，获取到的端口名对应MMC上本应用配置的接收端口名 */
  auto planningResultIntfClientPortVec =
      swcPtr_->GetPlanningResultIntfClientVec();
  while (workFlag_) {
    /* 遍历port name，获取客户端对象并注册接收到数据后的回调函数 */
    for (const auto& portName : planningResultIntfClientPortVec) {
      if (!workFlag_) {
        return;
      }
      /* 获取接收端服务，其中portName对应MMC上配置的此应用对应的接收端portName
       * <关键接口> */
      auto clientPtr = swcPtr_->GetPlanningResultIntfClient(portName);
      if (!clientPtr) {
        SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
            << "Failed to initialize the instance: " << portName;
        continue;
      }
      /* Event事件，注册接收到数据后的回调函数,
       * 此操作必须且在获取数据前执行，执行后才能正常接收数据,
       * 详情可参考用户文档 */
      clientPtr->RegisterPlanningResultNotifyHandler(
          std::bind(&Sample::ReceiveAdsfiPlanningResultDataHandle,
                    std::placeholders::_1));
      /* 获取数据，非阻塞方式 <关键接口> */
      auto oneData = clientPtr->GetPlanningResultOneData();
      /* 获取数据，一次获取5个数据，非阻塞方式 <关键接口> */
      auto nData = clientPtr->GetPlanningResultNdata(5U);
      /* 获取数据，阻塞式接口，超时时间为1000ms <关键接口> */
      auto oneDataBlocking = clientPtr->GetPlanningResultOneDataBlocking(1000U);
      if (oneDataBlocking == nullptr) {
        AERROR << "Get PlanningResult OneDataBlocking is null.";
        continue;
      }
      {
        std::lock_guard<std::mutex> lock(mutex_);
        trajectory_.Clear();
        std::string frame_id = oneDataBlocking->header.frameId;
        double timestamp_sec = oneDataBlocking->header.stamp.sec +
                               oneDataBlocking->header.stamp.nsec * 1e-9;
        // AINFO << "frame_id:" << frame_id << ", timestamp_sec:" << std::fixed
        //       << std::setprecision(9) << timestamp_sec;
        trajectory_.mutable_header()->set_frame_id(frame_id);
        trajectory_.mutable_header()->set_timestamp_sec(timestamp_sec);
        trajectory_.set_total_path_length(oneDataBlocking->trajectoryLength);
        trajectory_.set_total_path_time(oneDataBlocking->trajectoryPeriod);
        trajectory_.set_is_replan(oneDataBlocking->isReplanning);
        trajectory_.set_trajectory_type(mdc::planning::ADCTrajectory::NORMAL);
        if (oneDataBlocking->trajectoryType == 2) {
          trajectory_.set_trajectory_type(
              mdc::planning::ADCTrajectory::PATH_REVERSE);
        }
        for (const auto& pt : oneDataBlocking->trajectoryPoints) {
          mdc::common::TrajectoryPoint trajectory_point;
          trajectory_point.set_a(pt.acc);
          trajectory_point.set_da(pt.deltaAcc);
          trajectory_point.set_v(pt.speed);
          trajectory_point.set_steer(pt.steerAngle);
          trajectory_point.set_relative_time(pt.timeRelative);
          trajectory_point.mutable_path_point()->set_s(pt.wayPoint.s);
          trajectory_point.mutable_path_point()->set_x(pt.wayPoint.x);
          trajectory_point.mutable_path_point()->set_y(pt.wayPoint.y);
          trajectory_point.mutable_path_point()->set_z(pt.wayPoint.z);
          trajectory_point.mutable_path_point()->set_theta(pt.wayPoint.theta);
          trajectory_point.mutable_path_point()->set_kappa(
              pt.wayPoint.curvature);
          trajectory_point.mutable_path_point()->set_dkappa(
              pt.wayPoint.deltaCurvature);
          trajectory_.add_trajectory_point()->CopyFrom(trajectory_point);
        }
      }
    }
  }
}
void Sample::ChassisReportServiceInterfaceClientRun() {
  if (!swcPtr_) {
    SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
        << "The swc object is empty.";
    return;
  }
  /* 获取本应用所有的接收端口，获取到的端口名对应MMC上本应用配置的接收端口名 */
  auto chassisReportServiceInterfaceClientPortVec =
      swcPtr_->GetChassisReportServiceInterfaceClientVec();
  while (workFlag_) {
    /* 遍历port name，获取客户端对象并注册接收到数据后的回调函数 */
    for (const auto& portName : chassisReportServiceInterfaceClientPortVec) {
      if (!workFlag_) {
        return;
      }
      /* 获取接收端服务，其中portName对应MMC上配置的此应用对应的接收端portName
       * <关键接口> */
      auto clientPtr =
          swcPtr_->GetChassisReportServiceInterfaceClient(portName);
      if (!clientPtr) {
        SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
            << "Failed to initialize the instance: " << portName;
        continue;
      }
      /* Event事件，注册接收到数据后的回调函数,
       * 此操作必须且在获取数据前执行，执行后才能正常接收数据,
       * 详情可参考用户文档 */
      clientPtr->RegisterMdcEventNotifyHandler(std::bind(
          &Sample::ReceiveAraChassisMdcEventDataHandle, std::placeholders::_1));
      /* 获取数据，非阻塞方式 <关键接口> */
      auto oneData = clientPtr->GetMdcEventOneData();
      /* 获取数据，一次获取5个数据，非阻塞方式 <关键接口> */
      auto nData = clientPtr->GetMdcEventNdata(5U);
      /* 获取数据，阻塞式接口，超时时间为1000ms <关键接口> */
      auto oneDataBlocking = clientPtr->GetMdcEventOneDataBlocking(1000U);
    }
  }
}

void Sample::MvizPublish(const mdc::control::ControlCommand& control_command) {
  mdc::visual::Path mpc_path;
  mdc::visual::Path car_mpc_path;
  for (const auto& pt :
       control_command.debug().simple_mpc_debug().mpc_reference_point()) {
    Eigen::Quaterniond quaternion =
        HeadingToQuaternion(pt.path_point().theta());
    mdc::visual::PoseStamped pose_stamped;
    pose_stamped.header.stamp = SystemUtils::GetCurrentTime();
    pose_stamped.pose.position.x = pt.path_point().x();
    pose_stamped.pose.position.y = pt.path_point().y();
    pose_stamped.pose.position.z = 0;
    pose_stamped.pose.orientation.x = quaternion.x();
    pose_stamped.pose.orientation.y = quaternion.y();
    pose_stamped.pose.orientation.z = quaternion.z();
    pose_stamped.pose.orientation.w = quaternion.w();
    mpc_path.poses.push_back(pose_stamped);
  }

  mpc_path.header.frameId = "map";
  mpc_path.header.stamp = SystemUtils::GetCurrentTime();
  mpc_path_pub_.Publish(mpc_path);
}

void Sample::Stop() {
  workFlag_ = false;
  if (ChassisSendThreadPtr_ && ChassisSendThreadPtr_->joinable())
    ChassisSendThreadPtr_->join();
  ChassisSendThreadPtr_ = nullptr;

  if (ChassisRecvThreadPtr_ && ChassisRecvThreadPtr_->joinable())
    ChassisRecvThreadPtr_->join();
  ChassisRecvThreadPtr_ = nullptr;

  if (chassis_fd_ >= 0) {
    close(chassis_fd_);
    chassis_fd_ = -1;
  }

  if ((ChassisCommandServiceInterfaceServerThreadPtr_ != nullptr) &&
      (ChassisCommandServiceInterfaceServerThreadPtr_->joinable())) {
    ChassisCommandServiceInterfaceServerThreadPtr_->join();
  }
  ChassisCommandServiceInterfaceServerThreadPtr_ = nullptr;

  if ((LocationInfoIntfClientThreadPtr_ != nullptr) &&
      (LocationInfoIntfClientThreadPtr_->joinable())) {
    LocationInfoIntfClientThreadPtr_->join();
  }
  LocationInfoIntfClientThreadPtr_ = nullptr;
  if ((PlanningResultIntfClientThreadPtr_ != nullptr) &&
      (PlanningResultIntfClientThreadPtr_->joinable())) {
    PlanningResultIntfClientThreadPtr_->join();
  }
  PlanningResultIntfClientThreadPtr_ = nullptr;
  if ((ChassisReportServiceInterfaceClientThreadPtr_ != nullptr) &&
      (ChassisReportServiceInterfaceClientThreadPtr_->joinable())) {
    ChassisReportServiceInterfaceClientThreadPtr_->join();
  }
  ChassisReportServiceInterfaceClientThreadPtr_ = nullptr;

  SPL_LOG_SPACE::GetLoggerIns("SPL")->LogInfo()
      << "Thread resources reclaimed successfully..";
  if (!swcPtr_) {
    SPL_LOG_SPACE::GetLoggerIns("SPL")->LogError()
        << "The swc object is empty.";
    return;
  }
  swcPtr_->Stop();
}

void Sample::ReceiveAdsfiLocationInfoDataHandle(
    const adsfi::LocationInfoDataType& data) {
  SPL_LOG_SPACE::GetLoggerIns("SPL")->LogInfo()
      << "Do something when receiving LocationInfo data";
}
void Sample::ReceiveAdsfiPlanningResultDataHandle(
    const adsfi::PlanningResultDataType& data) {
  SPL_LOG_SPACE::GetLoggerIns("SPL")->LogInfo()
      << "Do something when receiving PlanningResult data";
}
void Sample::ReceiveAraChassisMdcEventDataHandle(
    const ara::chassis::mdcEventDataType& data) {
  SPL_LOG_SPACE::GetLoggerIns("SPL")->LogInfo()
      << "Do something when receiving mdcEvent data";
}

}  // namespace mdc