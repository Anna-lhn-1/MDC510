/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_BODY9000_IMPL_TYPE_DOORSTATUS_H
#define ARA_BODY9000_IMPL_TYPE_DOORSTATUS_H

#include "impl_type_uint8.h"

namespace ara {
namespace body9000 {
struct DoorStatus {
    ::UInt8 doorFlStatus{ 0U };
    ::UInt8 doorFrStatus{ 0U };
    ::UInt8 doorRlStatus{ 0U };
    ::UInt8 doorRrStatus{ 0U };
    ::UInt8 doorHoodStatus{ 0U };
    ::UInt8 doorTrunkStatus{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(doorFlStatus);
        fun(doorFrStatus);
        fun(doorRlStatus);
        fun(doorRrStatus);
        fun(doorHoodStatus);
        fun(doorTrunkStatus);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(doorFlStatus);
        fun(doorFrStatus);
        fun(doorRlStatus);
        fun(doorRrStatus);
        fun(doorHoodStatus);
        fun(doorTrunkStatus);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("doorFlStatus", doorFlStatus);
        fun("doorFrStatus", doorFrStatus);
        fun("doorRlStatus", doorRlStatus);
        fun("doorRrStatus", doorRrStatus);
        fun("doorHoodStatus", doorHoodStatus);
        fun("doorTrunkStatus", doorTrunkStatus);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("doorFlStatus", doorFlStatus);
        fun("doorFrStatus", doorFrStatus);
        fun("doorRlStatus", doorRlStatus);
        fun("doorRrStatus", doorRrStatus);
        fun("doorHoodStatus", doorHoodStatus);
        fun("doorTrunkStatus", doorTrunkStatus);
    }

    friend bool operator==(const ::ara::body9000::DoorStatus& lhs, const ::ara::body9000::DoorStatus& rhs) noexcept
    {
        return (lhs.doorFlStatus == rhs.doorFlStatus) && (lhs.doorFrStatus == rhs.doorFrStatus) && (lhs.doorRlStatus == rhs.doorRlStatus) && (lhs.doorRrStatus == rhs.doorRrStatus) && (lhs.doorHoodStatus == rhs.doorHoodStatus) && (lhs.doorTrunkStatus == rhs.doorTrunkStatus);
    }
};
} // namespace body9000
} // namespace ara


#endif // ARA_BODY9000_IMPL_TYPE_DOORSTATUS_H
