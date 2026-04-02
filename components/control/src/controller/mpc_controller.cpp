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

#include "controller/mpc_controller.h"

#include <algorithm>
#include <iomanip>
#include <utility>
#include <vector>

#include "Eigen/LU"
#include "common/configs/config_gflags.h"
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

MPCController::MPCController()
    : name_(ControlConf_ControllerType_Name(ControlConf::MPC_CONTROLLER)) {}

MPCController::~MPCController() {}

bool MPCController::LoadControlConf(const ControlConf* control_conf) {
  if (!control_conf) {
    AERROR << "[MPCController] control_conf == nullptr";
    return false;
  }
  AINFO << "active_model:"
        << MPCControllerConf_ModelType_Name(
               control_conf->mpc_controller_conf().active_model());
  vehicle_param_ =
      common::VehicleConfigHelper::Instance()->GetConfig().vehicle_param();

  ts_ = control_conf->mpc_controller_conf().ts();
  wheelbase_ = vehicle_param_.wheel_base();
  steer_lim_ = vehicle_param_.max_steer_angle() * DEGREE_TO_RAD;
  horizon_ = control_conf->mpc_controller_conf().horizon();
  dt_ = control_conf->mpc_controller_conf().sampling_time();
  cf_ = control_conf->mpc_controller_conf().cf();
  cr_ = control_conf->mpc_controller_conf().cr();
  const double mass_fl = control_conf->mpc_controller_conf().mass_fl();
  const double mass_fr = control_conf->mpc_controller_conf().mass_fr();
  const double mass_rl = control_conf->mpc_controller_conf().mass_rl();
  const double mass_rr = control_conf->mpc_controller_conf().mass_rr();
  const double mass_front = mass_fl + mass_fr;
  const double mass_rear = mass_rl + mass_rr;
  mass_ = mass_front + mass_rear;
  lf_ = wheelbase_ * (1.0 - mass_front / mass_);
  lr_ = wheelbase_ * (1.0 - mass_rear / mass_);
  // moment of inertia
  iz_ = lf_ * lf_ * mass_front + lr_ * lr_ * mass_rear;
  lookahead_station_ = control_conf->mpc_controller_conf().lookahead_station();

  if (control_conf->mpc_controller_conf().active_model() ==
      MPCControllerConf::Dynamics) {
    dim_x_ = control_conf->mpc_controller_conf().dynamics_conf().dim_x();
    dim_y_ = control_conf->mpc_controller_conf().dynamics_conf().dim_y();
    dim_u_ = control_conf->mpc_controller_conf().dynamics_conf().dim_u();
  } else {
    dim_x_ = control_conf->mpc_controller_conf().kinematics_conf().dim_x();
    dim_y_ = control_conf->mpc_controller_conf().kinematics_conf().dim_y();
    dim_u_ = control_conf->mpc_controller_conf().kinematics_conf().dim_u();
  }

  if (ts_ <= 0.0 || dim_x_ <= 0 || dim_y_ <= 0 || dim_u_ <= 0 ||
      horizon_ <= 0 || dt_ <= 0.0) {
    AERROR << "MPCController Invalid control update config.";
    return false;
  }

  return true;
}

int MPCController::Init(std::shared_ptr<DependencyInjector> injector,
                        const ControlConf* control_conf) {
  injector_ = injector;
  control_conf_ = control_conf;
  steer_filter.initialize();
  if (!LoadControlConf(control_conf_)) {
    AERROR << "failed to load control conf";
    return -1;
  }

  /////////////// vehicle model matrix  ///////////////
  /*
   * vehicle state equation: Xd = Ad * x0 + Bd * Uref + Wd
   */
  Ad_ = Eigen::MatrixXd::Zero(dim_x_, dim_x_);
  Bd_ = Eigen::MatrixXd::Zero(dim_x_, dim_u_);
  Wd_ = Eigen::MatrixXd::Zero(dim_x_, 1);
  Cd_ = Eigen::MatrixXd::Zero(dim_y_, dim_x_);
  Uref_ = Eigen::MatrixXd::Zero(dim_u_, 1);

  /////////////// mpc matrix  ///////////////
  /*
   * predict equation: Xec = Aex * x0 + Bex * Uex + Wex
   * cost function: J = Xex' * Qex * Xex + (Uex - Uref)' * Rex * (Uex -
   * Urefex) Qex = diag([Q,Q,...]), Rex = diag([R,R,...])
   */
  Aex_ = Eigen::MatrixXd::Zero(dim_x_ * horizon_, dim_x_);
  Bex_ = Eigen::MatrixXd::Zero(dim_x_ * horizon_, dim_u_ * horizon_);
  Wex_ = Eigen::MatrixXd::Zero(dim_x_ * horizon_, 1);
  Cex_ = Eigen::MatrixXd::Zero(dim_y_ * horizon_, dim_x_ * horizon_);
  Qex_ = Eigen::MatrixXd::Zero(dim_y_ * horizon_, dim_y_ * horizon_);
  Rex_ = Eigen::MatrixXd::Zero(dim_u_ * horizon_, dim_u_ * horizon_);
  Urefex_ = Eigen::MatrixXd::Zero(dim_u_ * horizon_, 1);

  /* weight matrix depends on the vehicle model */
  Q_ = Eigen::MatrixXd::Zero(dim_y_, dim_y_);
  R_ = Eigen::MatrixXd::Zero(dim_u_, dim_u_);
  Q_adaptive_ = Eigen::MatrixXd::Zero(dim_y_, dim_y_);
  R_adaptive_ = Eigen::MatrixXd::Zero(dim_u_, dim_u_);

  return 0;
}

void MPCController::Stop() {}

std::string MPCController::Name() const { return name_; }

int MPCController::ComputeControlCommand(
    const localization::LocalizationEstimate* localization,
    const canbus::Chassis* chassis,
    const planning::ADCTrajectory* planning_published_trajectory,
    ControlCommand* cmd) {
  auto vehicle_state = injector_->vehicle_state();

  auto target_tracking_trajectory = *planning_published_trajectory;

  trajectory_analyzer_ =
      std::move(TrajectoryAnalyzer(&target_tracking_trajectory));

  SimpleMPCDebug* debug = cmd->mutable_debug()->mutable_simple_mpc_debug();
  debug->Clear();
  mpc_trajectory_points_.clear();
  ComputeLateralErrors(
      vehicle_state->x(), vehicle_state->y(), vehicle_state->heading(),
      vehicle_state->linear_velocity(), vehicle_state->angular_velocity(),
      vehicle_state->linear_acceleration(), trajectory_analyzer_, debug);

  if (mpc_trajectory_points_.size() != horizon_) {
    AERROR << "mpc trajectory is too short!";
    return -1;
  }

  /* define initial state for error dynamics */
  Eigen::VectorXd x0 = Eigen::VectorXd::Zero(dim_x_);
  if (control_conf_->mpc_controller_conf().active_model() ==
      MPCControllerConf::Dynamics) {
    x0 << debug->lateral_error(), debug->lateral_error_rate(),
        debug->heading_error(), debug->heading_error_rate();
  } else {
    x0 << debug->lateral_error(), debug->heading_error();
  }

  Q_(0, 0) = control_conf_->mpc_controller_conf().weight_lat_error();
  Q_(1, 1) = control_conf_->mpc_controller_conf().weight_heading_error();
  R_(0, 0) = control_conf_->mpc_controller_conf().weight_steering_input();

  for (size_t i = 0; i < mpc_trajectory_points_.size(); i++) {
    velocity_ = mpc_trajectory_points_[i].v();
    curvature_ = mpc_trajectory_points_[i].path_point().kappa();
    UpdateMatrix();
    /* update mpc matrix */
    int idx_x_i = i * dim_x_;
    int idx_x_i_prev = (i - 1) * dim_x_;
    int idx_u_i = i * dim_u_;
    int idx_y_i = i * dim_y_;
    if (i == 0) {
      Aex_.block(0, 0, dim_x_, dim_x_) = Ad_;
      Bex_.block(0, 0, dim_x_, dim_u_) = Bd_;
      Wex_.block(0, 0, dim_x_, 1) = Wd_;
    } else {
      Aex_.block(idx_x_i, 0, dim_x_, dim_x_) =
          Ad_ * Aex_.block(idx_x_i_prev, 0, dim_x_, dim_x_);
      for (int j = 0; j < i; ++j) {
        int idx_u_j = j * dim_u_;
        Bex_.block(idx_x_i, idx_u_j, dim_x_, dim_u_) =
            Ad_ * Bex_.block(idx_x_i_prev, idx_u_j, dim_x_, dim_u_);
      }
      Wex_.block(idx_x_i, 0, dim_x_, 1) =
          Ad_ * Wex_.block(idx_x_i_prev, 0, dim_x_, 1) + Wd_;
    }
    Bex_.block(idx_x_i, idx_u_i, dim_x_, dim_u_) = Bd_;
    Cex_.block(idx_y_i, idx_x_i, dim_y_, dim_x_) = Cd_;
    Qex_.block(idx_y_i, idx_y_i, dim_y_, dim_y_) = Q_;
    Rex_.block(idx_u_i, idx_u_i, dim_u_, dim_u_) = R_;

    if (control_conf_->mpc_controller_conf().active_model() ==
        MPCControllerConf::Dynamics) {
      const double vel = std::max(velocity_, 0.01);
      const double Kv = lr_ * mass_ / (2 * cf_ * wheelbase_) -
                        lf_ * mass_ / (2 * cr_ * wheelbase_);
      Uref_(0, 0) = wheelbase_ * curvature_ + Kv * vel * vel * curvature_;
    } else {
      const double vel = std::max(velocity_, 0.01);
      Uref_(0, 0) = vel * curvature_;
    }

    Urefex_.block(i * dim_u_, 0, dim_u_, 1) = Uref_;
  }

  /////////////// optimization ///////////////
  /*
   * solve quadratic optimization.
   * cost function: 1/2 * Uex' * H * Uex + f' * Uex
   */
  const Eigen::MatrixXd CB = Cex_ * Bex_;
  const Eigen::MatrixXd QCB = Qex_ * CB;
  Eigen::MatrixXd H =
      Eigen::MatrixXd::Zero(dim_u_ * horizon_, dim_u_ * horizon_);
  H.triangularView<Eigen::Upper>() =
      CB.transpose() * QCB;  // NOTE: This calculation is very heavy.
                             // searching for a good way...
  H.triangularView<Eigen::Upper>() += Rex_;
  H.triangularView<Eigen::Lower>() = H.transpose();
  Eigen::MatrixXd f = (Cex_ * (Aex_ * x0 + Wex_)).transpose() * QCB -
                      Urefex_.transpose() * Rex_;

  /* constraint matrix : lb < U < ub, lbA < A*U < ubA */
  const double u_lim = steer_lim_;
  Eigen::MatrixXd A =
      Eigen::MatrixXd::Zero(dim_u_ * horizon_, dim_u_ * horizon_);
  Eigen::MatrixXd lbA = Eigen::MatrixXd::Zero(dim_u_ * horizon_, 1);
  Eigen::MatrixXd ubA = Eigen::MatrixXd::Zero(dim_u_ * horizon_, 1);
  Eigen::VectorXd lb = Eigen::VectorXd::Constant(dim_u_ * horizon_, -u_lim);
  Eigen::VectorXd ub = Eigen::VectorXd::Constant(dim_u_ * horizon_, u_lim);

  Eigen::VectorXd Uex;
  if (!qp_solver.solve(H, f.transpose(), A, lb, ub, lbA, ubA, Uex)) {
    AERROR << "qp solver failure!";
    return -1;
  }

  if (Uex.array().isNaN().any()) {
    AERROR << "mpc result is nan";
    return -1;
  }

  /* calculate predicted trajectory */
  Eigen::VectorXd Xex = Aex_ * x0 + Bex_ * Uex + Wex_;
  TrajectoryPoint p;
  for (int i = 0; i < horizon_; ++i) {
    p.mutable_path_point()->set_x(
        mpc_trajectory_points_[i].path_point().x() -
        std::sin(mpc_trajectory_points_[i].path_point().theta()) *
            Xex(i * dim_x_));
    p.mutable_path_point()->set_y(
        mpc_trajectory_points_[i].path_point().y() +
        std::cos(mpc_trajectory_points_[i].path_point().theta()) *
            Xex(i * dim_x_));
    p.mutable_path_point()->set_theta(common::math::NormalizeAngle(
        mpc_trajectory_points_[i].path_point().theta() + Xex(i * dim_x_ + 1)));
    debug->add_mpc_reference_point()->CopyFrom(p);
  }

  steer_filter.rtU.angle = Uex(0);
  steer_filter.step();

  double steer_angle = steer_filter.rtY.steer + FLAGS_steering_angle_offset;

  if (control_conf_->mpc_controller_conf()
          .enable_mpc_feedforward_compensation()) {
    const double v = vehicle_state->linear_velocity();
    const double kv =
        lr_ * mass_ / cf_ / wheelbase_ - lf_ * mass_ / 2 / cr_ / wheelbase_;
    steer_angle = steer_angle + kv * v * v * debug->curvature();
  }

  steer_angle =
      common::math::Clamp(steer_angle, vehicle_param_.min_steer_angle_rate(),
                          vehicle_param_.max_steer_angle_rate());

  if (target_tracking_trajectory.trajectory_type() ==
      ADCTrajectory::PATH_REVERSE) {
    cmd->set_steering_target(-steer_angle);
  } else {
    cmd->set_steering_target(steer_angle);
  }

  return 0;
}

int MPCController::Reset() { return 0; }

void MPCController::UpdateMatrix() {
  if (control_conf_->mpc_controller_conf().active_model() ==
      MPCControllerConf::Dynamics) {
    /*
     * x[k+1] = Ad*x[k] + Bd*u + Wd
     */

    const double vel =
        std::max(velocity_, control_conf_->minimum_speed_protection());

    Ad_ = Eigen::MatrixXd::Zero(dim_x_, dim_x_);
    Ad_(0, 1) = 1.0;
    Ad_(1, 1) = -(cf_ + cr_) / (mass_ * vel);
    Ad_(1, 2) = (cf_ + cr_) / mass_;
    Ad_(1, 3) = (lr_ * cr_ - lf_ * cf_) / (mass_ * vel);
    Ad_(2, 3) = 1.0;
    Ad_(3, 1) = (lr_ * cr_ - lf_ * cf_) / (iz_ * vel);
    Ad_(3, 2) = (lf_ * cf_ - lr_ * cr_) / iz_;
    Ad_(3, 3) = -(lf_ * lf_ * cf_ + lr_ * lr_ * cr_) / (iz_ * vel);

    Eigen::MatrixXd I = Eigen::MatrixXd::Identity(dim_x_, dim_x_);
    Eigen::MatrixXd Ad_inverse = (I - dt_ * 0.5 * Ad_).inverse();

    Ad_ = Ad_inverse * (I + dt_ * 0.5 * Ad_);  // bilinear discretization

    Bd_ = Eigen::MatrixXd::Zero(dim_x_, dim_u_);
    Bd_(0, 0) = 0.0;
    Bd_(1, 0) = cf_ / mass_;
    Bd_(2, 0) = 0.0;
    Bd_(3, 0) = lf_ * cf_ / iz_;

    Wd_ = Eigen::MatrixXd::Zero(dim_x_, 1);
    Wd_(0, 0) = 0.0;
    Wd_(1, 0) = (lr_ * cr_ - lf_ * cf_) / (mass_ * vel) - vel;
    Wd_(2, 0) = 0.0;
    Wd_(3, 0) = -(lf_ * lf_ * cf_ + lr_ * lr_ * cr_) / (iz_ * vel);

    Bd_ = (Ad_inverse * dt_) * Bd_;
    Wd_ = (Ad_inverse * dt_ * curvature_ * vel) * Wd_;

    Cd_ = Eigen::MatrixXd::Zero(dim_y_, dim_x_);
    Cd_(0, 0) = 1.0;
    Cd_(1, 2) = 1.0;
  } else {
    // =====================================================
    // Differential-drive (unicycle) kinematic MPC
    //
    // State:  x = [e_y, e_theta]
    // Input:  u = omega (yaw rate)
    //
    // Continuous error model (linearized):
    //   e_y_dot     = v * e_theta
    //   e_theta_dot = omega - v * curvature
    //
    // Discrete (Euler):
    //   x[k+1] = Ad * x[k] + Bd * u[k] + Wd
    // =====================================================

    // -------- A_d --------
    Ad_ << 0.0, velocity_, 0.0, 0.0;

    Eigen::Matrix2d I = Eigen::Matrix2d::Identity();
    Ad_ = I + Ad_ * dt_;

    // -------- B_d --------
    Bd_ << 0.0, 1.0;
    Bd_ *= dt_;

    // -------- W_d --------
    // Reference curvature compensation term
    Wd_ << 0.0, -velocity_ * curvature_;
    Wd_ *= dt_;
  }
}

void MPCController::ComputeLateralErrors(
    const double x, const double y, const double theta, const double linear_v,
    const double angular_v, const double linear_a,
    const TrajectoryAnalyzer& trajectory_analyzer, SimpleMPCDebug* debug) {
  // auto lookahead_point =
  //     trajectory_analyzer.QueryNearestPointByDistance(x, y,
  //     lookahead_station_);
  // debug->mutable_preview_reference_point()->CopyFrom(lookahead_point);

  TrajectoryPoint target_point;
  target_point = trajectory_analyzer.QueryMatchedTrajectoryPoint(x, y);

  const double dx = x - target_point.path_point().x();
  const double dy = y - target_point.path_point().y();

  const double cos_target_heading = std::cos(target_point.path_point().theta());
  const double sin_target_heading = std::sin(target_point.path_point().theta());

  double lateral_error = cos_target_heading * dy - sin_target_heading * dx;
  // lateral_error = lateral_error_filter_.Update(lateral_error);

  debug->set_lateral_error(lateral_error);

  debug->set_ref_heading(target_point.path_point().theta());
  double heading_error =
      common::math::NormalizeAngle(theta - debug->ref_heading());
  // heading_error = heading_error_filter_.Update(heading_error);

  debug->set_heading_error(heading_error);

  auto lateral_error_dot = linear_v * std::sin(heading_error);
  auto lateral_error_dot_dot = linear_a * std::sin(heading_error);

  // lateral_error_dot = (lateral_error - previous_lateral_error_) /
  // ts_; previous_lateral_error_ = lateral_error;

  debug->set_lateral_error_rate(lateral_error_dot);
  debug->set_lateral_acceleration(lateral_error_dot_dot);
  debug->set_lateral_jerk(
      (debug->lateral_acceleration() - previous_lateral_acceleration_) / ts_);
  previous_lateral_acceleration_ = debug->lateral_acceleration();

  auto heading_error_dot = (lateral_error - previous_heading_error_) / ts_;
  previous_heading_error_ = lateral_error;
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

  mpc_trajectory_points_ =
      trajectory_analyzer.QueryMPCMatchedTrajectoryByRelativeTime(dt_, horizon_,
                                                                  target_point);
}

}  // namespace control
}  // namespace mdc
