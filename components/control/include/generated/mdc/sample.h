/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * Description: adsfi sample
 */

#ifndef MDC_SAMPLE_H
#define MDC_SAMPLE_H
#include <arpa/inet.h>
#include <publisher.h>
#include <subscriber.h>
#include <sys/time.h>

#include <atomic>
#include <iostream>
#include <memory>
#include <nlohmann/json.hpp>
#include <thread>

#include "control_logger.h"
#include "controller/control_component.h"
#include "mdc/control_base/chassiscommandserviceinterface_server.h"
#include "mdc/control_base/chassisreportserviceinterface_client.h"
#include "mdc/control_base/control_base_swc.h"
#include "mdc/control_base/locationinfointf_client.h"
#include "mdc/control_base/planningresultintf_client.h"

namespace mdc {
namespace {
using SPL_LOG_SPACE = mdc::control::ControlLogger;
}
class Sample {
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
  void ChassisCommandServiceInterfaceServerRun();

  /**
   * @brief 客户端接收数据
   *
   */
  void LocationInfoIntfClientRun();
  /**
   * @brief 客户端接收数据
   *
   */
  void PlanningResultIntfClientRun();
  /**
   * @brief 客户端接收数据
   *
   */
  void ChassisReportServiceInterfaceClientRun();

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
  static void ReceiveAdsfiLocationInfoDataHandle(
      const adsfi::LocationInfoDataType& data);
  /**
   * @brief 用户在接收到数据时的自定义操作
   *
   */
  static void ReceiveAdsfiPlanningResultDataHandle(
      const adsfi::PlanningResultDataType& data);
  /**
   * @brief 用户在接收到数据时的自定义操作
   *
   */
  static void ReceiveAraChassisMdcEventDataHandle(
      const ara::chassis::mdcEventDataType& data);

  std::unique_ptr<mdc::control_base::ControlBaseSwC> swcPtr_;
  std::atomic<bool> workFlag_;
  std::unique_ptr<std::thread> ChassisCommandServiceInterfaceServerThreadPtr_{
      nullptr};
  std::unique_ptr<std::thread> LocationInfoIntfClientThreadPtr_{nullptr};
  std::unique_ptr<std::thread> PlanningResultIntfClientThreadPtr_{nullptr};
  std::unique_ptr<std::thread> ChassisReportServiceInterfaceClientThreadPtr_{
      nullptr};

 private:
  std::mutex mutex_;
  mdc::canbus::Chassis chassis_;
  mdc::planning::ADCTrajectory trajectory_;
  mdc::localization::LocalizationEstimate localization_;
  std::shared_ptr<mdc::canbus::Chassis> latest_chassis_;
  std::shared_ptr<mdc::planning::ADCTrajectory> latest_trajectory_;
  std::shared_ptr<mdc::localization::LocalizationEstimate> latest_localization_;
  mdc::control::ControlComponent control_component;

 private:
  void MvizPublish(const mdc::control::ControlCommand& control_command);

 private:
  static mdc::visual::Publisher mpc_path_pub_;

 private:
  int chassis_fd_ = -1;
  void ChassisSendThread();
  void ChassisRecvThread();
  std::string chassis_recv_buffer_;
  std::unique_ptr<std::thread> ChassisSendThreadPtr_{nullptr};
  std::unique_ptr<std::thread> ChassisRecvThreadPtr_{nullptr};
};
}  // namespace mdc
#endif