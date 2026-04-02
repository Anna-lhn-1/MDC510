/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_RADAR_IMPL_TYPE_HEADER_H
#define ARA_RADAR_IMPL_TYPE_HEADER_H

#include "impl_type_uint32.h"
#include "ara/radar/impl_type_time.h"
#include "impl_type_string.h"

namespace ara {
namespace radar {
struct Header {
    ::UInt32 seq{ 0U };
    ::ara::radar::Time stamp;
    ::String frame_id;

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
        fun(frame_id);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(seq);
        fun(stamp);
        fun(frame_id);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("seq", seq);
        fun("stamp", stamp);
        fun("frame_id", frame_id);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("seq", seq);
        fun("stamp", stamp);
        fun("frame_id", frame_id);
    }

    friend bool operator==(const ::ara::radar::Header& lhs, const ::ara::radar::Header& rhs) noexcept
    {
        return (lhs.seq == rhs.seq) && (lhs.stamp == rhs.stamp) && (lhs.frame_id == rhs.frame_id);
    }
};
} // namespace radar
} // namespace ara


#endif // ARA_RADAR_IMPL_TYPE_HEADER_H
