/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_BODY9000_IMPL_TYPE_BODYREPORTHEADER_H
#define ARA_BODY9000_IMPL_TYPE_BODYREPORTHEADER_H

#include "impl_type_uint32.h"
#include "ara/body9000/impl_type_bodyreporttime.h"
#include "impl_type_string.h"

namespace ara {
namespace body9000 {
struct BodyReportHeader {
    ::UInt32 seq{ 0U };
    ::ara::body9000::BodyReportTime stamp;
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

    friend bool operator==(const ::ara::body9000::BodyReportHeader& lhs, const ::ara::body9000::BodyReportHeader& rhs) noexcept
    {
        return (lhs.seq == rhs.seq) && (lhs.stamp == rhs.stamp) && (lhs.frame_id == rhs.frame_id);
    }
};
} // namespace body9000
} // namespace ara


#endif // ARA_BODY9000_IMPL_TYPE_BODYREPORTHEADER_H
