/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CHASSIS9000_IMPL_TYPE_ACTUATORSTATUS_H
#define ARA_CHASSIS9000_IMPL_TYPE_ACTUATORSTATUS_H

#include "ara/chassis9000/impl_type_actuatorworkstatus.h"

namespace ara {
namespace chassis9000 {
struct ActuatorStatus {
    ::ara::chassis9000::ActuatorWorkStatus angleSteer;
    ::ara::chassis9000::ActuatorWorkStatus torqueSteer;
    ::ara::chassis9000::ActuatorWorkStatus emergencyAngleSteer;
    ::ara::chassis9000::ActuatorWorkStatus emergencyTorqueSteer;
    ::ara::chassis9000::ActuatorWorkStatus steerVibrate;
    ::ara::chassis9000::ActuatorWorkStatus accelerate;
    ::ara::chassis9000::ActuatorWorkStatus decelerate;
    ::ara::chassis9000::ActuatorWorkStatus emergencyDecelerate;
    ::ara::chassis9000::ActuatorWorkStatus drive;
    ::ara::chassis9000::ActuatorWorkStatus brake;
    ::ara::chassis9000::ActuatorWorkStatus vlc;
    ::ara::chassis9000::ActuatorWorkStatus emergencyStop;
    ::ara::chassis9000::ActuatorWorkStatus stop;
    ::ara::chassis9000::ActuatorWorkStatus park;
    ::ara::chassis9000::ActuatorWorkStatus gear;

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(angleSteer);
        fun(torqueSteer);
        fun(emergencyAngleSteer);
        fun(emergencyTorqueSteer);
        fun(steerVibrate);
        fun(accelerate);
        fun(decelerate);
        fun(emergencyDecelerate);
        fun(drive);
        fun(brake);
        fun(vlc);
        fun(emergencyStop);
        fun(stop);
        fun(park);
        fun(gear);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(angleSteer);
        fun(torqueSteer);
        fun(emergencyAngleSteer);
        fun(emergencyTorqueSteer);
        fun(steerVibrate);
        fun(accelerate);
        fun(decelerate);
        fun(emergencyDecelerate);
        fun(drive);
        fun(brake);
        fun(vlc);
        fun(emergencyStop);
        fun(stop);
        fun(park);
        fun(gear);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("angleSteer", angleSteer);
        fun("torqueSteer", torqueSteer);
        fun("emergencyAngleSteer", emergencyAngleSteer);
        fun("emergencyTorqueSteer", emergencyTorqueSteer);
        fun("steerVibrate", steerVibrate);
        fun("accelerate", accelerate);
        fun("decelerate", decelerate);
        fun("emergencyDecelerate", emergencyDecelerate);
        fun("drive", drive);
        fun("brake", brake);
        fun("vlc", vlc);
        fun("emergencyStop", emergencyStop);
        fun("stop", stop);
        fun("park", park);
        fun("gear", gear);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("angleSteer", angleSteer);
        fun("torqueSteer", torqueSteer);
        fun("emergencyAngleSteer", emergencyAngleSteer);
        fun("emergencyTorqueSteer", emergencyTorqueSteer);
        fun("steerVibrate", steerVibrate);
        fun("accelerate", accelerate);
        fun("decelerate", decelerate);
        fun("emergencyDecelerate", emergencyDecelerate);
        fun("drive", drive);
        fun("brake", brake);
        fun("vlc", vlc);
        fun("emergencyStop", emergencyStop);
        fun("stop", stop);
        fun("park", park);
        fun("gear", gear);
    }

    friend bool operator==(const ::ara::chassis9000::ActuatorStatus& lhs, const ::ara::chassis9000::ActuatorStatus& rhs) noexcept
    {
        return (lhs.angleSteer == rhs.angleSteer) && (lhs.torqueSteer == rhs.torqueSteer) && (lhs.emergencyAngleSteer == rhs.emergencyAngleSteer) && (lhs.emergencyTorqueSteer == rhs.emergencyTorqueSteer) && (lhs.steerVibrate == rhs.steerVibrate) && (lhs.accelerate == rhs.accelerate) && (lhs.decelerate == rhs.decelerate) && (lhs.emergencyDecelerate == rhs.emergencyDecelerate) && (lhs.drive == rhs.drive) && (lhs.brake == rhs.brake) && (lhs.vlc == rhs.vlc) && (lhs.emergencyStop == rhs.emergencyStop) && (lhs.stop == rhs.stop) && (lhs.park == rhs.park) && (lhs.gear == rhs.gear);
    }
};
} // namespace chassis9000
} // namespace ara


#endif // ARA_CHASSIS9000_IMPL_TYPE_ACTUATORSTATUS_H
