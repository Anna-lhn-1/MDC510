/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_RADAR_IMPL_TYPE_VERSION_H
#define ARA_RADAR_IMPL_TYPE_VERSION_H

#include "impl_type_uint8.h"

namespace ara {
namespace radar {
struct Version {
    ::UInt8 major{ 0U };
    ::UInt8 minor{ 0U };
    ::UInt8 patch{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(major);
        fun(minor);
        fun(patch);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(major);
        fun(minor);
        fun(patch);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("major", major);
        fun("minor", minor);
        fun("patch", patch);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("major", major);
        fun("minor", minor);
        fun("patch", patch);
    }

    friend bool operator==(const ::ara::radar::Version& lhs, const ::ara::radar::Version& rhs) noexcept
    {
        return (lhs.major == rhs.major) && (lhs.minor == rhs.minor) && (lhs.patch == rhs.patch);
    }
};
} // namespace radar
} // namespace ara


#endif // ARA_RADAR_IMPL_TYPE_VERSION_H
