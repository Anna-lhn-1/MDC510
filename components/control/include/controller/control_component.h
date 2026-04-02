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

#pragma once
#include <eigen3/Eigen/Core>
#include <eigen3/Eigen/Geometry>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "chassis_msgs/chassis.pb.h"
#include "common/configs/config_gflags.h"
#include "common/dependency_injector.h"
#include "common/watch_dog.h"
#include "control_msgs/control_cmd.pb.h"
#include "control_msgs/control_conf.pb.h"
#include "control_msgs/local_view.pb.h"
#include "controller/controller_agent.h"
#include "localization_msgs/localization.pb.h"
#include "planning_msgs/planning.pb.h"

/**
 * @namespace mdc::control
 * @brief mdc::control
 */
namespace mdc {
namespace control {

typedef struct Point {
  Eigen::Vector3d point;
  Eigen::Quaterniond quat;
  Eigen::Vector3d euler_angle;
  Eigen::Affine3d to_car_affine;
} Point;

typedef std::vector<Point> Line;

/**
 * @class Control
 *
 * @brief control module main class, it processes localization, chassis, and
 * pad data to compute throttle, brake and steer values.
 */
class ControlComponent {
 public:
  ControlComponent();
  ~ControlComponent();

  bool Init();

  int Proc(
      const std::shared_ptr<canbus::Chassis>& chassis,
      const std::shared_ptr<planning::ADCTrajectory>& trajectory,
      const std::shared_ptr<localization::LocalizationEstimate>& localization,
      ControlCommand* control_command);

 private:
  int CheckInput(LocalView* local_view);
  int CheckTimestamp(const LocalView& local_view);
  int ProduceControlCommand(ControlCommand* control_command);

 private:
  LocalView local_view_;
  ControlConf control_conf_;
  ControllerAgent controller_agent_;
  std::shared_ptr<DependencyInjector> injector_;
};

}  // namespace control
}  // namespace mdc
