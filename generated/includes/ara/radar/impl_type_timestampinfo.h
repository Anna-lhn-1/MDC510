/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_RADAR_IMPL_TYPE_TIMESTAMPINFO_H
#define ARA_RADAR_IMPL_TYPE_TIMESTAMPINFO_H

#include "impl_type_uint16.h"
#include "impl_type_uint64.h"

namespace ara {
namespace radar {
struct TimeStampInfo {
    ::UInt16 timeStampStatus{ 0U };
    ::UInt64 timeStamp{ 0U };
    ::UInt64 autoSarTimeStamp{ 0U };
    ::UInt64 reserved1{ 0U };
    ::UInt64 reserved2{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(timeStampStatus);
        fun(timeStamp);
        fun(autoSarTimeStamp);
        fun(reserved1);
        fun(reserved2);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(timeStampStatus);
        fun(timeStamp);
        fun(autoSarTimeStamp);
        fun(reserved1);
        fun(reserved2);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("timeStampStatus", timeStampStatus);
        fun("timeStamp", timeStamp);
        fun("autoSarTimeStamp", autoSarTimeStamp);
        fun("reserved1", reserved1);
        fun("reserved2", reserved2);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("timeStampStatus", timeStampStatus);
        fun("timeStamp", timeStamp);
        fun("autoSarTimeStamp", autoSarTimeStamp);
        fun("reserved1", reserved1);
        fun("reserved2", reserved2);
    }

    friend bool operator==(const ::ara::radar::TimeStampInfo& lhs, const ::ara::radar::TimeStampInfo& rhs) noexcept
    {
        return (lhs.timeStampStatus == rhs.timeStampStatus) && (lhs.timeStamp == rhs.timeStamp) && (lhs.autoSarTimeStamp == rhs.autoSarTimeStamp) && (lhs.reserved1 == rhs.reserved1) && (lhs.reserved2 == rhs.reserved2);
    }
};
} // namespace radar
} // namespace ara


#endif // ARA_RADAR_IMPL_TYPE_TIMESTAMPINFO_H
