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

#include "common/vehicle_state/vehicle_state_provider.h"

#include <cmath>

#include "Eigen/Core"
#include "common/log.h"
#include "common/math/euler_angles_zxy.h"
#include "common/math/quaternion.h"
#include "localization_msgs/localization.pb.h"

namespace mdc {
namespace common {

int VehicleStateProvider::Update(
    const mdc::localization::LocalizationEstimate &localization,
    const mdc::canbus::Chassis &chassis,
    const mdc::planning::ADCTrajectory::TrajectoryType &trajectory_type) {
  ConstructExceptLinearVelocity(localization);

  vehicle_state_.set_timestamp(localization.header().timestamp_sec());
  vehicle_state_.set_linear_velocity(chassis.speed_mps());
  if (trajectory_type == mdc::planning::ADCTrajectory::PATH_REVERSE) {
    double heading = vehicle_state_.heading() + M_PI;
    vehicle_state_.set_heading(common::math::NormalizeAngle(heading));
    vehicle_state_.set_gear(canbus::Chassis::GEAR_REVERSE);
  } else {
    vehicle_state_.set_gear(canbus::Chassis::GEAR_DRIVE);
  }

  vehicle_state_.set_steering_angle(chassis.steering_angle());
  vehicle_state_.mutable_pose()->CopyFrom(localization.pose());
  static constexpr double kEpsilon = 1e-3;
  if (std::abs(vehicle_state_.linear_velocity()) < kEpsilon) {
    vehicle_state_.set_kappa(0.0);
  } else {
    vehicle_state_.set_kappa(vehicle_state_.angular_velocity() /
                             vehicle_state_.linear_velocity());
  }

  return 0;
}

bool VehicleStateProvider::ConstructExceptLinearVelocity(
    const localization::LocalizationEstimate &localization) {
  vehicle_state_.set_x(localization.pose().position().x());
  vehicle_state_.set_y(localization.pose().position().y());
  vehicle_state_.set_z(localization.pose().position().z());

  const auto &orientation = localization.pose().orientation();

  vehicle_state_.set_heading(math::QuaternionToHeading(
      orientation.qw(), orientation.qx(), orientation.qy(), orientation.qz()));

  vehicle_state_.set_angular_velocity(
      localization.pose().angular_velocity_vrf().z());

  vehicle_state_.set_linear_acceleration(
      localization.pose().linear_acceleration_vrf().y());

  math::EulerAnglesZXYd euler_angle(orientation.qw(), orientation.qx(),
                                    orientation.qy(), orientation.qz());
  vehicle_state_.set_roll(euler_angle.roll());
  vehicle_state_.set_pitch(euler_angle.pitch());
  vehicle_state_.set_yaw(euler_angle.yaw());

  return true;
}

double VehicleStateProvider::x() const { return vehicle_state_.x(); }

double VehicleStateProvider::y() const { return vehicle_state_.y(); }

double VehicleStateProvider::z() const { return vehicle_state_.z(); }

double VehicleStateProvider::roll() const { return vehicle_state_.roll(); }

double VehicleStateProvider::pitch() const { return vehicle_state_.pitch(); }

double VehicleStateProvider::yaw() const { return vehicle_state_.yaw(); }

double VehicleStateProvider::heading() const {
  return vehicle_state_.heading();
}

double VehicleStateProvider::kappa() const { return vehicle_state_.kappa(); }

double VehicleStateProvider::linear_velocity() const {
  return vehicle_state_.linear_velocity();
}

double VehicleStateProvider::angular_velocity() const {
  return vehicle_state_.angular_velocity();
}

double VehicleStateProvider::linear_acceleration() const {
  return vehicle_state_.linear_acceleration();
}

double VehicleStateProvider::gear() const { return vehicle_state_.gear(); }

double VehicleStateProvider::steering_angle() const {
  return vehicle_state_.steering_angle();
}

double VehicleStateProvider::timestamp() const {
  return vehicle_state_.timestamp();
}

const localization::Pose &VehicleStateProvider::pose() const {
  return vehicle_state_.pose();
}

void VehicleStateProvider::set_linear_velocity(const double linear_velocity) {
  vehicle_state_.set_linear_velocity(linear_velocity);
}

const VehicleState &VehicleStateProvider::vehicle_state() const {
  return vehicle_state_;
}

math::Vec2d VehicleStateProvider::EstimateFuturePosition(const double t) const {
  Eigen::Vector3d vec_distance(0.0, 0.0, 0.0);
  double v = vehicle_state_.linear_velocity();
  // Predict distance travel vector
  if (std::fabs(vehicle_state_.angular_velocity()) < 0.0001) {
    vec_distance[0] = 0.0;
    vec_distance[1] = v * t;
  } else {
    vec_distance[0] = -v / vehicle_state_.angular_velocity() *
                      (1.0 - std::cos(vehicle_state_.angular_velocity() * t));
    vec_distance[1] = std::sin(vehicle_state_.angular_velocity() * t) * v /
                      vehicle_state_.angular_velocity();
  }

  // If we have rotation information, take it into consideration.
  if (vehicle_state_.pose().has_orientation()) {
    const auto &orientation = vehicle_state_.pose().orientation();
    Eigen::Quaternion<double> quaternion(orientation.qw(), orientation.qx(),
                                         orientation.qy(), orientation.qz());
    Eigen::Vector3d pos_vec(vehicle_state_.x(), vehicle_state_.y(),
                            vehicle_state_.z());
    const Eigen::Vector3d future_pos_3d =
        quaternion.toRotationMatrix() * vec_distance + pos_vec;
    return math::Vec2d(future_pos_3d[0], future_pos_3d[1]);
  }

  // If no valid rotation information provided from localization,
  // return the estimated future position without rotation.
  return math::Vec2d(vec_distance[0] + vehicle_state_.x(),
                     vec_distance[1] + vehicle_state_.y());
}

math::Vec2d VehicleStateProvider::ComputeCOMPosition(
    const double rear_to_com_distance) const {
  // set length as distance between rear wheel and center of mass.
  Eigen::Vector3d v;
  if (vehicle_state_.gear() == 1) {
    v << 0.0, rear_to_com_distance, 0.0;
  } else {
    v << 0.0, 0.0, 0.0;
  }
  Eigen::Vector3d pos_vec(vehicle_state_.x(), vehicle_state_.y(),
                          vehicle_state_.z());
  // Initialize the COM position without rotation
  Eigen::Vector3d com_pos_3d = v + pos_vec;

  // If we have rotation information, take it into consideration.
  if (vehicle_state_.pose().has_orientation()) {
    const auto &orientation = vehicle_state_.pose().orientation();
    Eigen::Quaternion<double> quaternion(orientation.qw(), orientation.qx(),
                                         orientation.qy(), orientation.qz());
    // Update the COM position with rotation
    com_pos_3d = quaternion.toRotationMatrix() * v + pos_vec;
  }
  return math::Vec2d(com_pos_3d[0], com_pos_3d[1]);
}

}  // namespace common
}  // namespace mdc
