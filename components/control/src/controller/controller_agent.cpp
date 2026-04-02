/******************************************************************************
 * Copyright 2017 The Apollo Authors. All Rights Reserved.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *****************************************************************************/

#include "controller/controller_agent.h"

#include <utility>

#include "common/log.h"
#include "controller/lat_controller.h"
#include "controller/lon_controller.h"
#include "controller/mpc_controller.h"
#include "controller/pure_controller.h"

namespace mdc {
namespace control {

void ControllerAgent::RegisterControllers(const ControlConf* control_conf) {
  for (auto active_controller : control_conf->active_controllers()) {
    switch (active_controller) {
      case ControlConf::LON_CONTROLLER:
        controller_factory_.Register(
            ControlConf::LON_CONTROLLER,
            []() -> Controller* { return new LonController(); });
        break;
      case ControlConf::LAT_CONTROLLER:
        controller_factory_.Register(
            ControlConf::LAT_CONTROLLER,
            []() -> Controller* { return new LatController(); });
        break;
      case ControlConf::MPC_CONTROLLER:
        controller_factory_.Register(
            ControlConf::MPC_CONTROLLER,
            []() -> Controller* { return new MPCController(); });
        break;
      case ControlConf::Pure_CONTROLLER:
        controller_factory_.Register(
            ControlConf::Pure_CONTROLLER,
            []() -> Controller* { return new PureController(); });
        break;
      default:
        AERROR << "Unknown active controller type:" << active_controller;
    }
  }
}

int ControllerAgent::InitializeConf(const ControlConf* control_conf) {
  if (!control_conf) {
    return -1;
  }
  control_conf_ = control_conf;
  for (auto controller_type : control_conf_->active_controllers()) {
    auto controller = controller_factory_.CreateObject(
        static_cast<ControlConf::ControllerType>(controller_type));
    if (controller) {
      controller_list_.emplace_back(std::move(controller));
    } else {
      AERROR << "Controller: " << controller_type << "is not supported";
      return -2;
    }
  }
  return 0;
}

int ControllerAgent::Init(std::shared_ptr<DependencyInjector> injector,
                          const ControlConf* control_conf) {
  injector_ = injector;
  RegisterControllers(control_conf);
  if (InitializeConf(control_conf) < 0) {
    AINFO << "Failed to initialize config.";
    return -1;
  }

  for (auto& controller : controller_list_) {
    if (controller == nullptr) {
      AINFO << "Controller is null.";
      return -2;
    }
    if (controller->Init(injector, control_conf_) < 0) {
      AERROR << "Controller <" << controller->Name() << "> init failed!";
      return -3;
    }
    AINFO << "Controller <" << controller->Name() << "> init done!";
  }
  return 0;
}

int ControllerAgent::ComputeControlCommand(
    const localization::LocalizationEstimate* localization,
    const canbus::Chassis* chassis, const planning::ADCTrajectory* trajectory,
    control::ControlCommand* cmd) {
  int status = 0;
  for (auto& controller : controller_list_) {
    AINFO << "controller:" << controller->Name() << " processing ...";
    const double start_system_timestamp =
        std::chrono::duration<double>(
            std::chrono::system_clock::now().time_since_epoch())
            .count();
    int res = controller->ComputeControlCommand(localization, chassis,
                                                trajectory, cmd);
    const auto end_system_timestamp =
        std::chrono::duration<double>(
            std::chrono::system_clock::now().time_since_epoch())
            .count();
    const auto time_diff_ms =
        (end_system_timestamp - start_system_timestamp) * 1000;

    AINFO << "controller: " << controller->Name()
          << " calculation time is: " << time_diff_ms << " ms.";
    if (res < 0) {
      status = -4;
    }
  }
  return status;
}

int ControllerAgent::Reset() {
  for (auto& controller : controller_list_) {
    AINFO << "controller:" << controller->Name() << " reset...";
    controller->Reset();
  }
  return 0;
}

}  // namespace control
}  // namespace mdc
