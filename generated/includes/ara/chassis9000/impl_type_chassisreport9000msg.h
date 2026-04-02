/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CHASSIS9000_IMPL_TYPE_CHASSISREPORT9000MSG_H
#define ARA_CHASSIS9000_IMPL_TYPE_CHASSISREPORT9000MSG_H

#include <cfloat>
#include <cmath>
#include "ara/chassis9000/impl_type_autonomymode.h"
#include "impl_type_float.h"
#include "ara/chassis9000/impl_type_gear.h"
#include "ara/chassis9000/impl_type_actuatorstatus.h"
#include "ara/chassis9000/impl_type_steerinfo.h"
#include "ara/chassis9000/impl_type_brakeinfo.h"
#include "ara/chassis9000/impl_type_throttleinfo.h"
#include "ara/chassis9000/impl_type_gearinfo.h"
#include "ara/chassis9000/impl_type_vehiclemotion.h"
#include "ara/chassis9000/impl_type_chassisreportheader.h"

namespace ara {
namespace chassis9000 {
struct ChassisReport9000Msg {
    ::ara::chassis9000::AutonomyMode autoMode;
    ::Float velocity{ 0.0F };
    ::Float steerAngle{ 0.0F };
    ::Float frontWheelAngle{ 0.0F };
    ::ara::chassis9000::Gear actualGear;
    ::ara::chassis9000::ActuatorStatus master;
    ::ara::chassis9000::ActuatorStatus slave;
    ::ara::chassis9000::SteerInfo steer;
    ::ara::chassis9000::BrakeInfo brake;
    ::ara::chassis9000::ThrottleInfo vcu;
    ::ara::chassis9000::GearInfo gear;
    ::ara::chassis9000::VehicleMotion egoMotion;
    ::ara::chassis9000::ChassisReportHeader header;

    static bool IsPlane()
    {
        return false;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(autoMode);
        fun(velocity);
        fun(steerAngle);
        fun(frontWheelAngle);
        fun(actualGear);
        fun(master);
        fun(slave);
        fun(steer);
        fun(brake);
        fun(vcu);
        fun(gear);
        fun(egoMotion);
        fun(header);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(autoMode);
        fun(velocity);
        fun(steerAngle);
        fun(frontWheelAngle);
        fun(actualGear);
        fun(master);
        fun(slave);
        fun(steer);
        fun(brake);
        fun(vcu);
        fun(gear);
        fun(egoMotion);
        fun(header);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("autoMode", autoMode);
        fun("velocity", velocity);
        fun("steerAngle", steerAngle);
        fun("frontWheelAngle", frontWheelAngle);
        fun("actualGear", actualGear);
        fun("master", master);
        fun("slave", slave);
        fun("steer", steer);
        fun("brake", brake);
        fun("vcu", vcu);
        fun("gear", gear);
        fun("egoMotion", egoMotion);
        fun("header", header);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("autoMode", autoMode);
        fun("velocity", velocity);
        fun("steerAngle", steerAngle);
        fun("frontWheelAngle", frontWheelAngle);
        fun("actualGear", actualGear);
        fun("master", master);
        fun("slave", slave);
        fun("steer", steer);
        fun("brake", brake);
        fun("vcu", vcu);
        fun("gear", gear);
        fun("egoMotion", egoMotion);
        fun("header", header);
    }

    friend bool operator==(const ::ara::chassis9000::ChassisReport9000Msg& lhs, const ::ara::chassis9000::ChassisReport9000Msg& rhs) noexcept
    {
        return (lhs.autoMode == rhs.autoMode) && (fabs(static_cast<double>(lhs.velocity - rhs.velocity)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.steerAngle - rhs.steerAngle)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.frontWheelAngle - rhs.frontWheelAngle)) < DBL_EPSILON) && (lhs.actualGear == rhs.actualGear) && (lhs.master == rhs.master) && (lhs.slave == rhs.slave) && (lhs.steer == rhs.steer) && (lhs.brake == rhs.brake) && (lhs.vcu == rhs.vcu) && (lhs.gear == rhs.gear) && (lhs.egoMotion == rhs.egoMotion) && (lhs.header == rhs.header);
    }
};
} // namespace chassis9000
} // namespace ara


#endif // ARA_CHASSIS9000_IMPL_TYPE_CHASSISREPORT9000MSG_H
