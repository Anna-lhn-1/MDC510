/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CHASSIS9000_IMPL_TYPE_CHASSISREPORTHEADER_H
#define ARA_CHASSIS9000_IMPL_TYPE_CHASSISREPORTHEADER_H

#include "impl_type_uint32.h"
#include "ara/chassis9000/impl_type_chassisreporttime.h"
#include "impl_type_string.h"

namespace ara {
namespace chassis9000 {
struct ChassisReportHeader {
    ::UInt32 seq{ 0U };
    ::ara::chassis9000::ChassisReportTime stamp;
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

    friend bool operator==(const ::ara::chassis9000::ChassisReportHeader& lhs, const ::ara::chassis9000::ChassisReportHeader& rhs) noexcept
    {
        return (lhs.seq == rhs.seq) && (lhs.stamp == rhs.stamp) && (lhs.frame_id == rhs.frame_id);
    }
};
} // namespace chassis9000
} // namespace ara


#endif // ARA_CHASSIS9000_IMPL_TYPE_CHASSISREPORTHEADER_H
