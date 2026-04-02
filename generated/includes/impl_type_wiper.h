/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef IMPL_TYPE_WIPER_H
#define IMPL_TYPE_WIPER_H

#include "impl_type_uint8.h"

struct Wiper {
    ::UInt8 wiperValue{ 0U };
    ::UInt8 wiperSpeedValue{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(wiperValue);
        fun(wiperSpeedValue);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(wiperValue);
        fun(wiperSpeedValue);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("wiperValue", wiperValue);
        fun("wiperSpeedValue", wiperSpeedValue);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("wiperValue", wiperValue);
        fun("wiperSpeedValue", wiperSpeedValue);
    }

    friend bool operator==(const ::Wiper& lhs, const ::Wiper& rhs) noexcept
    {
        return (lhs.wiperValue == rhs.wiperValue) && (lhs.wiperSpeedValue == rhs.wiperSpeedValue);
    }
};


#endif // IMPL_TYPE_WIPER_H
