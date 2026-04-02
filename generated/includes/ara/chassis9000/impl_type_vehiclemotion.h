/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CHASSIS9000_IMPL_TYPE_VEHICLEMOTION_H
#define ARA_CHASSIS9000_IMPL_TYPE_VEHICLEMOTION_H

#include "ara/chassis9000/impl_type_float32withvalid.h"

namespace ara {
namespace chassis9000 {
struct VehicleMotion {
    ::ara::chassis9000::Float32WithValid vx;
    ::ara::chassis9000::Float32WithValid vy;
    ::ara::chassis9000::Float32WithValid vz;
    ::ara::chassis9000::Float32WithValid ax;
    ::ara::chassis9000::Float32WithValid ay;
    ::ara::chassis9000::Float32WithValid az;
    ::ara::chassis9000::Float32WithValid yaw;
    ::ara::chassis9000::Float32WithValid pitch;
    ::ara::chassis9000::Float32WithValid roll;
    ::ara::chassis9000::Float32WithValid yawRate;
    ::ara::chassis9000::Float32WithValid pitchRate;
    ::ara::chassis9000::Float32WithValid rollRate;
    ::ara::chassis9000::Float32WithValid yawAcceleration;
    ::ara::chassis9000::Float32WithValid pitchAcceleration;
    ::ara::chassis9000::Float32WithValid rollAcceleration;
    ::ara::chassis9000::Float32WithValid axVeh;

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
        fun(axVeh);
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
        fun(axVeh);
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
        fun("axVeh", axVeh);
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
        fun("axVeh", axVeh);
    }

    friend bool operator==(const ::ara::chassis9000::VehicleMotion& lhs, const ::ara::chassis9000::VehicleMotion& rhs) noexcept
    {
        return (lhs.vx == rhs.vx) && (lhs.vy == rhs.vy) && (lhs.vz == rhs.vz) && (lhs.ax == rhs.ax) && (lhs.ay == rhs.ay) && (lhs.az == rhs.az) && (lhs.yaw == rhs.yaw) && (lhs.pitch == rhs.pitch) && (lhs.roll == rhs.roll) && (lhs.yawRate == rhs.yawRate) && (lhs.pitchRate == rhs.pitchRate) && (lhs.rollRate == rhs.rollRate) && (lhs.yawAcceleration == rhs.yawAcceleration) && (lhs.pitchAcceleration == rhs.pitchAcceleration) && (lhs.rollAcceleration == rhs.rollAcceleration) && (lhs.axVeh == rhs.axVeh);
    }
};
} // namespace chassis9000
} // namespace ara


#endif // ARA_CHASSIS9000_IMPL_TYPE_VEHICLEMOTION_H
