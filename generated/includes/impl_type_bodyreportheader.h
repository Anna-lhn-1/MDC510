/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef IMPL_TYPE_BODYREPORTHEADER_H
#define IMPL_TYPE_BODYREPORTHEADER_H

#include "impl_type_uint32.h"
#include "impl_type_bodyreporttime.h"
#include "impl_type_string.h"

struct BodyReportHeader {
    ::UInt32 seq{ 0U };
    ::BodyReportTime stamp;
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

    friend bool operator==(const ::BodyReportHeader& lhs, const ::BodyReportHeader& rhs) noexcept
    {
        return (lhs.seq == rhs.seq) && (lhs.stamp == rhs.stamp) && (lhs.frame_id == rhs.frame_id);
    }
};


#endif // IMPL_TYPE_BODYREPORTHEADER_H
