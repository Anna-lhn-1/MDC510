/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CHASSIS9000_IMPL_TYPE_FLOAT32WITHVALID_H
#define ARA_CHASSIS9000_IMPL_TYPE_FLOAT32WITHVALID_H

#include <cfloat>
#include <cmath>
#include "impl_type_float.h"
#include "impl_type_uint8.h"

namespace ara {
namespace chassis9000 {
struct Float32WithValid {
    ::Float value{ 0.0F };
    ::UInt8 confidence{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(value);
        fun(confidence);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(value);
        fun(confidence);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("value", value);
        fun("confidence", confidence);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("value", value);
        fun("confidence", confidence);
    }

    friend bool operator==(const ::ara::chassis9000::Float32WithValid& lhs, const ::ara::chassis9000::Float32WithValid& rhs) noexcept
    {
        return (fabs(static_cast<double>(lhs.value - rhs.value)) < DBL_EPSILON) && (lhs.confidence == rhs.confidence);
    }
};
} // namespace chassis9000
} // namespace ara


#endif // ARA_CHASSIS9000_IMPL_TYPE_FLOAT32WITHVALID_H
