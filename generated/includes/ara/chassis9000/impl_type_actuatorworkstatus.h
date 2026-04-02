/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CHASSIS9000_IMPL_TYPE_ACTUATORWORKSTATUS_H
#define ARA_CHASSIS9000_IMPL_TYPE_ACTUATORWORKSTATUS_H

#include "impl_type_uint8.h"

namespace ara {
namespace chassis9000 {
struct ActuatorWorkStatus {
    ::UInt8 capability{ 0U };
    ::UInt8 response{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(capability);
        fun(response);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(capability);
        fun(response);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("capability", capability);
        fun("response", response);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("capability", capability);
        fun("response", response);
    }

    friend bool operator==(const ::ara::chassis9000::ActuatorWorkStatus& lhs, const ::ara::chassis9000::ActuatorWorkStatus& rhs) noexcept
    {
        return (lhs.capability == rhs.capability) && (lhs.response == rhs.response);
    }
};
} // namespace chassis9000
} // namespace ara


#endif // ARA_CHASSIS9000_IMPL_TYPE_ACTUATORWORKSTATUS_H
