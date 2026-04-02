/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CHASSIS9000_IMPL_TYPE_AUTONOMYMODE_H
#define ARA_CHASSIS9000_IMPL_TYPE_AUTONOMYMODE_H

#include "impl_type_uint8.h"
#include "impl_type_boolean.h"

namespace ara {
namespace chassis9000 {
struct AutonomyMode {
    ::UInt8 autonomyLevel{ 0U };
    ::Boolean gearAutonomous{ false };
    ::Boolean speedAutonomous{ false };
    ::Boolean steeringAutonomous{ false };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(autonomyLevel);
        fun(gearAutonomous);
        fun(speedAutonomous);
        fun(steeringAutonomous);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(autonomyLevel);
        fun(gearAutonomous);
        fun(speedAutonomous);
        fun(steeringAutonomous);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("autonomyLevel", autonomyLevel);
        fun("gearAutonomous", gearAutonomous);
        fun("speedAutonomous", speedAutonomous);
        fun("steeringAutonomous", steeringAutonomous);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("autonomyLevel", autonomyLevel);
        fun("gearAutonomous", gearAutonomous);
        fun("speedAutonomous", speedAutonomous);
        fun("steeringAutonomous", steeringAutonomous);
    }

    friend bool operator==(const ::ara::chassis9000::AutonomyMode& lhs, const ::ara::chassis9000::AutonomyMode& rhs) noexcept
    {
        return (lhs.autonomyLevel == rhs.autonomyLevel) && (lhs.gearAutonomous == rhs.gearAutonomous) && (lhs.speedAutonomous == rhs.speedAutonomous) && (lhs.steeringAutonomous == rhs.steeringAutonomous);
    }
};
} // namespace chassis9000
} // namespace ara


#endif // ARA_CHASSIS9000_IMPL_TYPE_AUTONOMYMODE_H
