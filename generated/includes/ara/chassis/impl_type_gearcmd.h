/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CHASSIS_IMPL_TYPE_GEARCMD_H
#define ARA_CHASSIS_IMPL_TYPE_GEARCMD_H

#include "impl_type_uint8.h"

namespace ara {
namespace chassis {
struct GearCmd {
    ::UInt8 value{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(value);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(value);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("value", value);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("value", value);
    }

    friend bool operator==(const ::ara::chassis::GearCmd& lhs, const ::ara::chassis::GearCmd& rhs) noexcept
    {
        return (lhs.value == rhs.value);
    }
};
} // namespace chassis
} // namespace ara


#endif // ARA_CHASSIS_IMPL_TYPE_GEARCMD_H
