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

#include "controller/pure_controller.h"

#include <algorithm>
#include <iomanip>
#include <utility>
#include <vector>

#include "Eigen/LU"
#include "common/configs/vehicle_config_helper.h"
#include "common/log.h"
#include "common/math/linear_interpolation.h"
#include "common/math/linear_quadratic_regulator.h"
#include "common/math/math_utils.h"
#include "common/math/quaternion.h"

namespace mdc {
namespace control {

using mdc::common::TrajectoryPoint;
using mdc::common::VehicleStateProvider;
using mdc::planning::ADCTrajectory;
using Matrix = Eigen::MatrixXd;

PureController::PureController()
    : name_(ControlConf_ControllerType_Name(ControlConf::Pure_CONTROLLER)) {}

PureController::~PureController() {}

bool PureController::LoadControlConf(const ControlConf* control_conf) {
  if (!control_conf) {
    AERROR << "[LatController] control_conf == nullptr";
    return false;
  }
  vehicle_param_ =
      common::VehicleConfigHelper::Instance()->GetConfig().vehicle_param();

  ts_ = control_conf->pp_controller_conf().ts();
  if (ts_ <= 0.0) {
    AERROR << "PureController Invalid control update interval.";
    return false;
  }

  lookahead_station_ = control_conf->pp_controller_conf().lookahead_station();
  wheelbase_ = vehicle_param_.wheel_base();

  return true;
}

int PureController::Init(std::shared_ptr<DependencyInjector> injector,
                         const ControlConf* control_conf) {
  control_conf_ = control_conf;
  injector_ = injector;
  if (!LoadControlConf(control_conf_)) {
    AERROR << "failed to load control conf";
    return -1;
  }

  return 0;
}

void PureController::Stop() {}

std::string PureController::Name() const { return name_; }

int PureController::ComputeControlCommand(
    const localization::LocalizationEstimate* localization,
    const canbus::Chassis* chassis,
    const planning::ADCTrajectory* planning_published_trajectory,
    ControlCommand* cmd) {
  auto vehicle_state = injector_->vehicle_state();

  auto target_tracking_trajectory = *planning_published_trajectory;

  trajectory_analyzer_ =
      std::move(TrajectoryAnalyzer(&target_tracking_trajectory));

  SimplePurePursuitDebug* debug =
      cmd->mutable_debug()->mutable_simple_pp_debug();
  debug->Clear();

  ComputeLateralErrors(
      vehicle_state->x(), vehicle_state->y(), vehicle_state->heading(),
      vehicle_state->linear_velocity(), vehicle_state->angular_velocity(),
      vehicle_state->linear_acceleration(), trajectory_analyzer_, debug);

  Eigen::Quaterniond quaterniond =
      common::math::HeadingToQuaternion(vehicle_state->heading());
  Eigen::Translation3d translation(vehicle_state->x(), vehicle_state->y(), 0);

  Eigen::Affine3d temp_affine = translation * quaterniond;
  Eigen::Vector3d preview_reference_point;
  preview_reference_point
      << debug->mutable_preview_reference_point()->mutable_path_point()->x(),
      debug->mutable_preview_reference_point()->mutable_path_point()->y(), 0;

  Eigen::Vector3d car_preview_reference_point;
  car_preview_reference_point = temp_affine.inverse() * preview_reference_point;
  const double Ld = std::hypot(car_preview_reference_point.x(),
                               car_preview_reference_point.y());
  AINFO << "car_preview_reference_point.x():" << car_preview_reference_point.x()
        << ", car_preview_reference_point.y():"
        << car_preview_reference_point.y();
  double w = 0;
  if (car_preview_reference_point.x() > 0.1) {
    // 4) Pure Pursuit curvature
    const double kappa = 2.0 * car_preview_reference_point.y() / (Ld * Ld);
    w = debug->ref_speed() * kappa;
    w = common::math::Clamp(w, -vehicle_param_.max_steer_angle_rate(),
                            vehicle_param_.max_steer_angle_rate());
  }

  AINFO << "w:" << w;
  // Set the steer commands
  if (target_tracking_trajectory.trajectory_type() ==
      ADCTrajectory::PATH_REVERSE) {
    cmd->set_steering_target(w);
  } else {
    cmd->set_steering_target(w);
  }

  return 0;
}

int PureController::Reset() { return 0; }

void PureController::ComputeLateralErrors(
    const double x, const double y, const double theta, const double linear_v,
    const double angular_v, const double linear_a,
    const TrajectoryAnalyzer& trajectory_analyzer,
    SimplePurePursuitDebug* debug) {
  TrajectoryPoint target_point;
  target_point = trajectory_analyzer.QueryNearestPointByPosition(x, y);

  const double dx = x - target_point.path_point().x();
  const double dy = y - target_point.path_point().y();

  const double cos_target_heading = std::cos(target_point.path_point().theta());
  const double sin_target_heading = std::sin(target_point.path_point().theta());

  double lateral_error = cos_target_heading * dy - sin_target_heading * dx;
  // lateral_error = lateral_error_filter_.Update(lateral_error);
  debug->set_ref_speed(target_point.v());
  debug->set_lateral_error(lateral_error);

  debug->set_ref_heading(target_point.path_point().theta());
  double heading_error =
      common::math::NormalizeAngle(theta - debug->ref_heading());
  // heading_error = heading_error_filter_.Update(heading_error);

  debug->set_heading_error(heading_error);

  // Within the low-high speed transition window, linerly interplolate the
  // lookahead/lookback station for "soft" prediction window switch
  double lookahead_station = 0.0;
  lookahead_station = lookahead_station_;

  // Estimate the heading error with look-ahead/look-back windows as
  // feedback signal for special driving scenarios
  auto lookahead_point =
      trajectory_analyzer.QueryNearestPointByDistance(x, y, lookahead_station);
  debug->mutable_preview_reference_point()->CopyFrom(lookahead_point);

  auto lateral_error_dot = linear_v * std::sin(heading_error);
  auto lateral_error_dot_dot = linear_a * std::sin(heading_error);

  debug->set_lateral_error_rate(lateral_error_dot);
  debug->set_lateral_acceleration(lateral_error_dot_dot);
  debug->set_lateral_jerk(
      (debug->lateral_acceleration() - previous_lateral_acceleration_) / ts_);
  previous_lateral_acceleration_ = debug->lateral_acceleration();

  debug->set_heading_rate(angular_v);

  debug->set_ref_heading_rate(target_point.path_point().kappa() *
                              target_point.v());
  debug->set_heading_error_rate(debug->heading_rate() -
                                debug->ref_heading_rate());

  debug->set_heading_acceleration(
      (debug->heading_rate() - previous_heading_rate_) / ts_);
  debug->set_ref_heading_acceleration(
      (debug->ref_heading_rate() - previous_ref_heading_rate_) / ts_);
  debug->set_heading_error_acceleration(debug->heading_acceleration() -
                                        debug->ref_heading_acceleration());
  previous_heading_rate_ = debug->heading_rate();
  previous_ref_heading_rate_ = debug->ref_heading_rate();

  debug->set_heading_jerk(
      (debug->heading_acceleration() - previous_heading_acceleration_) / ts_);
  debug->set_ref_heading_jerk(
      (debug->ref_heading_acceleration() - previous_ref_heading_acceleration_) /
      ts_);
  debug->set_heading_error_jerk(debug->heading_jerk() -
                                debug->ref_heading_jerk());
  previous_heading_acceleration_ = debug->heading_acceleration();
  previous_ref_heading_acceleration_ = debug->ref_heading_acceleration();

  debug->set_curvature(target_point.path_point().kappa());
}

}  // namespace control
}  // namespace mdc
