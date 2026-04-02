/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * Description: adsfi sample
 */

#ifndef MDC_SAMPLE_H
#define MDC_SAMPLE_H
#include <arpa/inet.h>
#include <linux/can.h>
#include <linux/can/raw.h>
#include <math.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/time.h>

#include <atomic>
#include <iostream>
#include <memory>
#include <nlohmann/json.hpp>
#include <thread>

#include "chassis_swc_logger.h"
#include "common/log.h"
#include "mdc/chassisswc/chassiscommandserviceinterface_client.h"
#include "mdc/chassisswc/chassisreportserviceinterface_server.h"
#include "mdc/chassisswc/chassisswc_swc.h"

using json = nlohmann::json;
namespace mdc {
namespace {
using SPL_LOG_SPACE = mdc::chassis_swc::ChassisSwcLogger;
}
class Sample {
  typedef struct ControlCommand {
    double mode;
    double gear;
    double speed;
    double accel;
    double brake;
    double steer;
    double torque;
  } ControlCommand;

  typedef struct VehicleState {
    double soc;
    double mode;
    double gear;
    double speed;
    double steer;
    double brake;
    double fault_level;
    std::vector<int32_t> fault_code;
  } VehicleState;

 public:
  Sample();
  ~Sample();

  /**
   * @brief 初始化swc、服务端和客户端
   *
   */
  bool Init();
  /**
   * @brief 运行服务端和客户端
   *
   */
  void Run();
  /**
   * @brief 停止接收/发送数据
   *
   */
  void Stop();

 private:
  /**
   * @brief 服务端发送数据
   *
   */
  void ChassisReportServiceInterfaceServerRun();

  /**
   * @brief 客户端接收数据
   *
   */
  void ChassisCommandServiceInterfaceClientRun();

  /**
   * @brief Chassis客户端接收数据
   *
   */
  void ChassisCommunicationThread();

  /**
   * @brief Chassis服务端发送数据
   *
   */
  void ChassisCommandSend();

  /**
   * @brief 用户在初始化过程中自定义操作
   *
   */
  static bool InitHandle();

  /**
   * @brief 用户在停止服务时自定义操作
   *
   */
  static void StopHandle();

  /**
   * @brief 用户在接收到数据时的自定义操作
   *
   */
  static void ReceiveAraChassiscmdMdcEventDataHandle(
      const ara::chassiscmd::mdcEventDataType& data);

  std::unique_ptr<mdc::chassisswc::ChassisswcSwC> swcPtr_;
  std::atomic<bool> workFlag_;
  std::unique_ptr<std::thread> ChassisCommunicationThreadPtr_{nullptr};
  std::unique_ptr<std::thread> ChassisReportServiceInterfaceServerThreadPtr_{
      nullptr};
  std::unique_ptr<std::thread> ChassisCommandServiceInterfaceClientThreadPtr_{
      nullptr};

 private:
  int socket_can_ = -1;
  bool udp_client_ready_ = false;
  sockaddr_in udp_client_{};
  VehicleState vehicle_state;
  ControlCommand control_cmd;
  socklen_t udp_client_len_ = sizeof(udp_client_);
  void SendBrakeAll(double brake_0_1);
  void SendDifferential(double v_mps, double w_rad, double current_limit_a);
  void SendCanUdp(int sock, const sockaddr_in& dst, socklen_t len,
                  uint32_t can_id, bool is_ext, const uint8_t* payload,
                  uint8_t payload_len);

  // ---- Control TCP ----
  int control_server_fd_ = -1;
  std::vector<int> control_client_fds_;
  std::unordered_map<int, std::string> control_recv_buffers_;
  std::unique_ptr<std::thread> ControlRecvThreadPtr_{nullptr};
  std::unique_ptr<std::thread> ControlBroadcastThreadPtr_{nullptr};
  std::mutex control_mutex_;
  void ControlRecvThread();
  void ControlBroadcastThread();

  // ---- Planning TCP ----
  int planning_server_fd_ = -1;
  std::vector<int> planning_client_fds_;
  std::unordered_map<int, std::string> planning_recv_buffers_;
  std::unique_ptr<std::thread> PlanningRecvThreadPtr_{nullptr};
  std::unique_ptr<std::thread> PlanningBroadcastThreadPtr_{nullptr};
  std::mutex planning_mutex_;
  void PlanningRecvThread();
  void PlanningBroadcastThread();
};
}  // namespace mdc
#endif