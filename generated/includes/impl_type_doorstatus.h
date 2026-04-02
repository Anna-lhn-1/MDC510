/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef IMPL_TYPE_DOORSTATUS_H
#define IMPL_TYPE_DOORSTATUS_H

#include "impl_type_uint8.h"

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

    friend bool operator==(const ::DoorStatus& lhs, const ::DoorStatus& rhs) noexcept
    {
        return (lhs.doorFlStatus == rhs.doorFlStatus) && (lhs.doorFrStatus == rhs.doorFrStatus) && (lhs.doorRlStatus == rhs.doorRlStatus) && (lhs.doorRrStatus == rhs.doorRrStatus) && (lhs.doorHoodStatus == rhs.doorHoodStatus) && (lhs.doorTrunkStatus == rhs.doorTrunkStatus);
    }
};


#endif // IMPL_TYPE_DOORSTATUS_H
