/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_BODY9000_IMPL_TYPE_LIGHTSWITCH_H
#define ARA_BODY9000_IMPL_TYPE_LIGHTSWITCH_H

#include "impl_type_uint8.h"

namespace ara {
namespace body9000 {
struct LightSwitch {
    ::UInt8 turnLightSwitch{ 0U };
    ::UInt8 hazardLightSwicth{ 0U };
    ::UInt8 positionLightSwitch{ 0U };
    ::UInt8 daytimeRunningLightSwitch{ 0U };
    ::UInt8 highLowBeamSwitch{ 0U };
    ::UInt8 fogFrontSwitch{ 0U };
    ::UInt8 fogRearSwitch{ 0U };
    ::UInt8 hornSwitch{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(turnLightSwitch);
        fun(hazardLightSwicth);
        fun(positionLightSwitch);
        fun(daytimeRunningLightSwitch);
        fun(highLowBeamSwitch);
        fun(fogFrontSwitch);
        fun(fogRearSwitch);
        fun(hornSwitch);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(turnLightSwitch);
        fun(hazardLightSwicth);
        fun(positionLightSwitch);
        fun(daytimeRunningLightSwitch);
        fun(highLowBeamSwitch);
        fun(fogFrontSwitch);
        fun(fogRearSwitch);
        fun(hornSwitch);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("turnLightSwitch", turnLightSwitch);
        fun("hazardLightSwicth", hazardLightSwicth);
        fun("positionLightSwitch", positionLightSwitch);
        fun("daytimeRunningLightSwitch", daytimeRunningLightSwitch);
        fun("highLowBeamSwitch", highLowBeamSwitch);
        fun("fogFrontSwitch", fogFrontSwitch);
        fun("fogRearSwitch", fogRearSwitch);
        fun("hornSwitch", hornSwitch);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("turnLightSwitch", turnLightSwitch);
        fun("hazardLightSwicth", hazardLightSwicth);
        fun("positionLightSwitch", positionLightSwitch);
        fun("daytimeRunningLightSwitch", daytimeRunningLightSwitch);
        fun("highLowBeamSwitch", highLowBeamSwitch);
        fun("fogFrontSwitch", fogFrontSwitch);
        fun("fogRearSwitch", fogRearSwitch);
        fun("hornSwitch", hornSwitch);
    }

    friend bool operator==(const ::ara::body9000::LightSwitch& lhs, const ::ara::body9000::LightSwitch& rhs) noexcept
    {
        return (lhs.turnLightSwitch == rhs.turnLightSwitch) && (lhs.hazardLightSwicth == rhs.hazardLightSwicth) && (lhs.positionLightSwitch == rhs.positionLightSwitch) && (lhs.daytimeRunningLightSwitch == rhs.daytimeRunningLightSwitch) && (lhs.highLowBeamSwitch == rhs.highLowBeamSwitch) && (lhs.fogFrontSwitch == rhs.fogFrontSwitch) && (lhs.fogRearSwitch == rhs.fogRearSwitch) && (lhs.hornSwitch == rhs.hornSwitch);
    }
};
} // namespace body9000
} // namespace ara


#endif // ARA_BODY9000_IMPL_TYPE_LIGHTSWITCH_H
