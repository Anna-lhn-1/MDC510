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
#include "controller/control_component.h"

#include "common/configs/vehicle_config_helper.h"
#include "common/file.h"
#include "common/log.h"
#include "common/math/polygon2d.h"
#include "common/math/quaternion.h"
#include "common/vehicle_state/vehicle_state_provider.h"

namespace mdc {
namespace control {
using mdc::common::TrajectoryPoint;
using mdc::common::VehicleState;
using mdc::common::VehicleStateProvider;
using mdc::localization::LocalizationEstimate;
using mdc::planning::ADCTrajectory;

ControlComponent::ControlComponent() {}
ControlComponent::~ControlComponent() {}

bool ControlComponent::Init() {
  injector_ = std::make_shared<DependencyInjector>();
  AINFO << "Control init, starting ...";
  ACHECK(common::GetProtoFromFile(FLAGS_control_conf_file, &control_conf_))
      << "Unable to load control conf file!";
  if (controller_agent_.Init(injector_, &control_conf_) < 0) {
    // set controller
    AINFO << "Control init controller failed! Stopping...";
    return false;
  }
  return true;
}

int ControlComponent::ProduceControlCommand(ControlCommand *control_command) {
  if (CheckInput(&local_view_) < 0) return -1;
  if (CheckTimestamp(local_view_) < 0) return -1;
  int status = controller_agent_.ComputeControlCommand(
      &local_view_.localization(), &local_view_.chassis(),
      &local_view_.trajectory(), control_command);
  return status;
}

int ControlComponent::Proc(
    const std::shared_ptr<canbus::Chassis> &chassis,
    const std::shared_ptr<planning::ADCTrajectory> &trajectory,
    const std::shared_ptr<localization::LocalizationEstimate> &localization,
    ControlCommand *control_command) {
  local_view_.mutable_chassis()->CopyFrom(*chassis.get());
  local_view_.mutable_trajectory()->CopyFrom(*trajectory.get());
  local_view_.mutable_localization()->CopyFrom(*localization.get());
  int status = ProduceControlCommand(control_command);
  return status;
}

int ControlComponent::CheckInput(LocalView *local_view) {
  if (local_view->trajectory().trajectory_point().empty()) return -1;

  for (auto &trajectory_point :
       *local_view->mutable_trajectory()->mutable_trajectory_point()) {
    if (std::abs(trajectory_point.v()) <
            control_conf_.minimum_speed_resolution() &&
        std::abs(trajectory_point.a()) <
            control_conf_.max_acceleration_when_stopped()) {
      trajectory_point.set_v(0.0);
      trajectory_point.set_a(0.0);
    }
  }

  injector_->vehicle_state()->Update(
      local_view->localization(), local_view->chassis(),
      local_view->trajectory().trajectory_type());

  return 0;
}

int ControlComponent::CheckTimestamp(const LocalView &local_view) {
  if (!control_conf_.enable_input_timestamp_check()) return 0;

  const double current_timestamp =
      std::chrono::duration<double>(
          std::chrono::system_clock::now().time_since_epoch())
          .count();

  double chassis_diff =
      current_timestamp - local_view.chassis().header().timestamp_sec();
  if (chassis_diff >
      (control_conf_.max_chassis_miss_num() * control_conf_.chassis_period())) {
    AERROR << "Chassis msg lost for " << std::setprecision(6) << chassis_diff
           << "s";
    return -1;
  }

  double localization_diff =
      current_timestamp - local_view.localization().header().timestamp_sec();
  if (localization_diff > (control_conf_.max_localization_miss_num() *
                           control_conf_.localization_period())) {
    AERROR << "Localization msg lost for " << std::setprecision(6)
           << localization_diff << "s";
    return -1;
  }

  double trajectory_diff =
      current_timestamp - local_view.trajectory().header().timestamp_sec();
  if (trajectory_diff > (control_conf_.max_planning_miss_num() *
                         control_conf_.trajectory_period())) {
    AERROR << "Trajectory msg lost for " << std::setprecision(6)
           << trajectory_diff << "s";
    return -1;
  }
  return 0;
}

}  // namespace control
}  // namespace mdc
