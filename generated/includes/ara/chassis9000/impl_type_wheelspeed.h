/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CHASSIS9000_IMPL_TYPE_WHEELSPEED_H
#define ARA_CHASSIS9000_IMPL_TYPE_WHEELSPEED_H

#include <cfloat>
#include <cmath>
#include "impl_type_uint8.h"
#include "impl_type_int32.h"
#include "impl_type_boolean.h"
#include "impl_type_float.h"

namespace ara {
namespace chassis9000 {
struct WheelSpeed {
    ::UInt8 wheelDirection{ 0U };
    ::Int32 wheelCount{ 0 };
    ::Boolean wheelCountValid{ false };
    ::Float wheelSpeedMps{ 0.0F };
    ::Boolean wheelSpeedMpsValid{ false };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(wheelDirection);
        fun(wheelCount);
        fun(wheelCountValid);
        fun(wheelSpeedMps);
        fun(wheelSpeedMpsValid);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(wheelDirection);
        fun(wheelCount);
        fun(wheelCountValid);
        fun(wheelSpeedMps);
        fun(wheelSpeedMpsValid);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("wheelDirection", wheelDirection);
        fun("wheelCount", wheelCount);
        fun("wheelCountValid", wheelCountValid);
        fun("wheelSpeedMps", wheelSpeedMps);
        fun("wheelSpeedMpsValid", wheelSpeedMpsValid);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("wheelDirection", wheelDirection);
        fun("wheelCount", wheelCount);
        fun("wheelCountValid", wheelCountValid);
        fun("wheelSpeedMps", wheelSpeedMps);
        fun("wheelSpeedMpsValid", wheelSpeedMpsValid);
    }

    friend bool operator==(const ::ara::chassis9000::WheelSpeed& lhs, const ::ara::chassis9000::WheelSpeed& rhs) noexcept
    {
        return (lhs.wheelDirection == rhs.wheelDirection) && (lhs.wheelCount == rhs.wheelCount) && (lhs.wheelCountValid == rhs.wheelCountValid) && (fabs(static_cast<double>(lhs.wheelSpeedMps - rhs.wheelSpeedMps)) < DBL_EPSILON) && (lhs.wheelSpeedMpsValid == rhs.wheelSpeedMpsValid);
    }
};
} // namespace chassis9000
} // namespace ara


#endif // ARA_CHASSIS9000_IMPL_TYPE_WHEELSPEED_H
