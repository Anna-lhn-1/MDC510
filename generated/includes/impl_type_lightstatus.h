/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef IMPL_TYPE_LIGHTSTATUS_H
#define IMPL_TYPE_LIGHTSTATUS_H

#include "impl_type_uint8.h"

struct LightStatus {
    ::UInt8 turnLightStatus{ 0U };
    ::UInt8 hazardLightStatus{ 0U };
    ::UInt8 brakeLightStatus{ 0U };
    ::UInt8 positionLightStatus{ 0U };
    ::UInt8 reverseLightStatus{ 0U };
    ::UInt8 daytimeRunningLightStatus{ 0U };
    ::UInt8 ambientLightStatus{ 0U };
    ::UInt8 highLowBeamStatus{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(turnLightStatus);
        fun(hazardLightStatus);
        fun(brakeLightStatus);
        fun(positionLightStatus);
        fun(reverseLightStatus);
        fun(daytimeRunningLightStatus);
        fun(ambientLightStatus);
        fun(highLowBeamStatus);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(turnLightStatus);
        fun(hazardLightStatus);
        fun(brakeLightStatus);
        fun(positionLightStatus);
        fun(reverseLightStatus);
        fun(daytimeRunningLightStatus);
        fun(ambientLightStatus);
        fun(highLowBeamStatus);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("turnLightStatus", turnLightStatus);
        fun("hazardLightStatus", hazardLightStatus);
        fun("brakeLightStatus", brakeLightStatus);
        fun("positionLightStatus", positionLightStatus);
        fun("reverseLightStatus", reverseLightStatus);
        fun("daytimeRunningLightStatus", daytimeRunningLightStatus);
        fun("ambientLightStatus", ambientLightStatus);
        fun("highLowBeamStatus", highLowBeamStatus);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("turnLightStatus", turnLightStatus);
        fun("hazardLightStatus", hazardLightStatus);
        fun("brakeLightStatus", brakeLightStatus);
        fun("positionLightStatus", positionLightStatus);
        fun("reverseLightStatus", reverseLightStatus);
        fun("daytimeRunningLightStatus", daytimeRunningLightStatus);
        fun("ambientLightStatus", ambientLightStatus);
        fun("highLowBeamStatus", highLowBeamStatus);
    }

    friend bool operator==(const ::LightStatus& lhs, const ::LightStatus& rhs) noexcept
    {
        return (lhs.turnLightStatus == rhs.turnLightStatus) && (lhs.hazardLightStatus == rhs.hazardLightStatus) && (lhs.brakeLightStatus == rhs.brakeLightStatus) && (lhs.positionLightStatus == rhs.positionLightStatus) && (lhs.reverseLightStatus == rhs.reverseLightStatus) && (lhs.daytimeRunningLightStatus == rhs.daytimeRunningLightStatus) && (lhs.ambientLightStatus == rhs.ambientLightStatus) && (lhs.highLowBeamStatus == rhs.highLowBeamStatus);
    }
};


#endif // IMPL_TYPE_LIGHTSTATUS_H
