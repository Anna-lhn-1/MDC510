/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CHASSIS9000_IMPL_TYPE_CHASSISREPORTTIME_H
#define ARA_CHASSIS9000_IMPL_TYPE_CHASSISREPORTTIME_H

#include "impl_type_uint32.h"

namespace ara {
namespace chassis9000 {
struct ChassisReportTime {
    ::UInt32 sec{ 0U };
    ::UInt32 nsec{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(sec);
        fun(nsec);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(sec);
        fun(nsec);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("sec", sec);
        fun("nsec", nsec);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("sec", sec);
        fun("nsec", nsec);
    }

    friend bool operator==(const ::ara::chassis9000::ChassisReportTime& lhs, const ::ara::chassis9000::ChassisReportTime& rhs) noexcept
    {
        return (lhs.sec == rhs.sec) && (lhs.nsec == rhs.nsec);
    }
};
} // namespace chassis9000
} // namespace ara


#endif // ARA_CHASSIS9000_IMPL_TYPE_CHASSISREPORTTIME_H
