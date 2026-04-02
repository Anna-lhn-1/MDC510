/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CHASSIS_IMPL_TYPE_VEHICLEMOTION_H
#define ARA_CHASSIS_IMPL_TYPE_VEHICLEMOTION_H

#include "ara/chassis/impl_type_float32withvalid.h"

namespace ara {
namespace chassis {
struct VehicleMotion {
    ::ara::chassis::Float32WithValid vx;
    ::ara::chassis::Float32WithValid vy;
    ::ara::chassis::Float32WithValid vz;
    ::ara::chassis::Float32WithValid ax;
    ::ara::chassis::Float32WithValid ay;
    ::ara::chassis::Float32WithValid az;
    ::ara::chassis::Float32WithValid yaw;
    ::ara::chassis::Float32WithValid pitch;
    ::ara::chassis::Float32WithValid roll;
    ::ara::chassis::Float32WithValid yawRate;
    ::ara::chassis::Float32WithValid pitchRate;
    ::ara::chassis::Float32WithValid rollRate;
    ::ara::chassis::Float32WithValid yawAcceleration;
    ::ara::chassis::Float32WithValid pitchAcceleration;
    ::ara::chassis::Float32WithValid rollAcceleration;

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(vx);
        fun(vy);
        fun(vz);
        fun(ax);
        fun(ay);
        fun(az);
        fun(yaw);
        fun(pitch);
        fun(roll);
        fun(yawRate);
        fun(pitchRate);
        fun(rollRate);
        fun(yawAcceleration);
        fun(pitchAcceleration);
        fun(rollAcceleration);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(vx);
        fun(vy);
        fun(vz);
        fun(ax);
        fun(ay);
        fun(az);
        fun(yaw);
        fun(pitch);
        fun(roll);
        fun(yawRate);
        fun(pitchRate);
        fun(rollRate);
        fun(yawAcceleration);
        fun(pitchAcceleration);
        fun(rollAcceleration);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("vx", vx);
        fun("vy", vy);
        fun("vz", vz);
        fun("ax", ax);
        fun("ay", ay);
        fun("az", az);
        fun("yaw", yaw);
        fun("pitch", pitch);
        fun("roll", roll);
        fun("yawRate", yawRate);
        fun("pitchRate", pitchRate);
        fun("rollRate", rollRate);
        fun("yawAcceleration", yawAcceleration);
        fun("pitchAcceleration", pitchAcceleration);
        fun("rollAcceleration", rollAcceleration);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("vx", vx);
        fun("vy", vy);
        fun("vz", vz);
        fun("ax", ax);
        fun("ay", ay);
        fun("az", az);
        fun("yaw", yaw);
        fun("pitch", pitch);
        fun("roll", roll);
        fun("yawRate", yawRate);
        fun("pitchRate", pitchRate);
        fun("rollRate", rollRate);
        fun("yawAcceleration", yawAcceleration);
        fun("pitchAcceleration", pitchAcceleration);
        fun("rollAcceleration", rollAcceleration);
    }

    friend bool operator==(const ::ara::chassis::VehicleMotion& lhs, const ::ara::chassis::VehicleMotion& rhs) noexcept
    {
        return (lhs.vx == rhs.vx) && (lhs.vy == rhs.vy) && (lhs.vz == rhs.vz) && (lhs.ax == rhs.ax) && (lhs.ay == rhs.ay) && (lhs.az == rhs.az) && (lhs.yaw == rhs.yaw) && (lhs.pitch == rhs.pitch) && (lhs.roll == rhs.roll) && (lhs.yawRate == rhs.yawRate) && (lhs.pitchRate == rhs.pitchRate) && (lhs.rollRate == rhs.rollRate) && (lhs.yawAcceleration == rhs.yawAcceleration) && (lhs.pitchAcceleration == rhs.pitchAcceleration) && (lhs.rollAcceleration == rhs.rollAcceleration);
    }
};
} // namespace chassis
} // namespace ara


#endif // ARA_CHASSIS_IMPL_TYPE_VEHICLEMOTION_H
