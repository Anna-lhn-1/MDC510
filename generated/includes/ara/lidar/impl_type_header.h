/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_LIDAR_IMPL_TYPE_HEADER_H
#define ARA_LIDAR_IMPL_TYPE_HEADER_H

#include "impl_type_uint32.h"
#include "ara/lidar/impl_type_time.h"
#include "impl_type_string.h"

namespace ara {
namespace lidar {
struct Header {
    ::UInt32 seq{ 0U };
    ::ara::lidar::Time stamp;
    ::String frameId;

    static bool IsPlane()
    {
        return false;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(seq);
        fun(stamp);
        fun(frameId);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(seq);
        fun(stamp);
        fun(frameId);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("seq", seq);
        fun("stamp", stamp);
        fun("frameId", frameId);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("seq", seq);
        fun("stamp", stamp);
        fun("frameId", frameId);
    }

    friend bool operator==(const ::ara::lidar::Header& lhs, const ::ara::lidar::Header& rhs) noexcept
    {
        return (lhs.seq == rhs.seq) && (lhs.stamp == rhs.stamp) && (lhs.frameId == rhs.frameId);
    }
};
} // namespace lidar
} // namespace ara


#endif // ARA_LIDAR_IMPL_TYPE_HEADER_H
