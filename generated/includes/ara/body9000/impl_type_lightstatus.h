/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_BODY9000_IMPL_TYPE_LIGHTSTATUS_H
#define ARA_BODY9000_IMPL_TYPE_LIGHTSTATUS_H

#include "impl_type_uint8.h"

namespace ara {
namespace body9000 {
struct LightStatus {
    ::UInt8 turnLightStatus{ 0U };
    ::UInt8 hazardLightStatus{ 0U };
    ::UInt8 brakeLightStatus{ 0U };
    ::UInt8 positionLightStatus{ 0U };
    ::UInt8 reverseLightStatus{ 0U };
    ::UInt8 daytimeRunningLightStatus{ 0U };
    ::UInt8 ambientLightStatus{ 0U };
    ::UInt8 highLowBeamStatus{ 0U };
    ::UInt8 lightAvl{ 0U };
    ::UInt8 lightWorkMode{ 0U };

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
        fun(lightAvl);
        fun(lightWorkMode);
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
        fun(lightAvl);
        fun(lightWorkMode);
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
        fun("lightAvl", lightAvl);
        fun("lightWorkMode", lightWorkMode);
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
        fun("lightAvl", lightAvl);
        fun("lightWorkMode", lightWorkMode);
    }

    friend bool operator==(const ::ara::body9000::LightStatus& lhs, const ::ara::body9000::LightStatus& rhs) noexcept
    {
        return (lhs.turnLightStatus == rhs.turnLightStatus) && (lhs.hazardLightStatus == rhs.hazardLightStatus) && (lhs.brakeLightStatus == rhs.brakeLightStatus) && (lhs.positionLightStatus == rhs.positionLightStatus) && (lhs.reverseLightStatus == rhs.reverseLightStatus) && (lhs.daytimeRunningLightStatus == rhs.daytimeRunningLightStatus) && (lhs.ambientLightStatus == rhs.ambientLightStatus) && (lhs.highLowBeamStatus == rhs.highLowBeamStatus) && (lhs.lightAvl == rhs.lightAvl) && (lhs.lightWorkMode == rhs.lightWorkMode);
    }
};
} // namespace body9000
} // namespace ara


#endif // ARA_BODY9000_IMPL_TYPE_LIGHTSTATUS_H
