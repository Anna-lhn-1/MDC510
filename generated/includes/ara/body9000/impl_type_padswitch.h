/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_BODY9000_IMPL_TYPE_PADSWITCH_H
#define ARA_BODY9000_IMPL_TYPE_PADSWITCH_H

#include "impl_type_uint8.h"

namespace ara {
namespace body9000 {
struct PadSwitch {
    ::UInt8 up{ 0U };
    ::UInt8 down{ 0U };
    ::UInt8 left{ 0U };
    ::UInt8 right{ 0U };
    ::UInt8 ok{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(up);
        fun(down);
        fun(left);
        fun(right);
        fun(ok);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(up);
        fun(down);
        fun(left);
        fun(right);
        fun(ok);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("up", up);
        fun("down", down);
        fun("left", left);
        fun("right", right);
        fun("ok", ok);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("up", up);
        fun("down", down);
        fun("left", left);
        fun("right", right);
        fun("ok", ok);
    }

    friend bool operator==(const ::ara::body9000::PadSwitch& lhs, const ::ara::body9000::PadSwitch& rhs) noexcept
    {
        return (lhs.up == rhs.up) && (lhs.down == rhs.down) && (lhs.left == rhs.left) && (lhs.right == rhs.right) && (lhs.ok == rhs.ok);
    }
};
} // namespace body9000
} // namespace ara


#endif // ARA_BODY9000_IMPL_TYPE_PADSWITCH_H
