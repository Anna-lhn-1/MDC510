/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef IMPL_TYPE_BODYREPORTUINT8WITHVALID_H
#define IMPL_TYPE_BODYREPORTUINT8WITHVALID_H

#include "impl_type_uint8.h"

struct BodyReportUint8WithValid {
    ::UInt8 value{ 0U };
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

    friend bool operator==(const ::BodyReportUint8WithValid& lhs, const ::BodyReportUint8WithValid& rhs) noexcept
    {
        return (lhs.value == rhs.value) && (lhs.confidence == rhs.confidence);
    }
};


#endif // IMPL_TYPE_BODYREPORTUINT8WITHVALID_H
