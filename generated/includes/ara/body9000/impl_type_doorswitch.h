/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_BODY9000_IMPL_TYPE_DOORSWITCH_H
#define ARA_BODY9000_IMPL_TYPE_DOORSWITCH_H

#include "impl_type_uint8.h"

namespace ara {
namespace body9000 {
struct DoorSwitch {
    ::UInt8 doorFlSwitch{ 0U };
    ::UInt8 doorFrSwitch{ 0U };
    ::UInt8 doorRlSwitch{ 0U };
    ::UInt8 doorRrSwitch{ 0U };
    ::UInt8 doorHoodSwitch{ 0U };
    ::UInt8 doorTrunkSwitch{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(doorFlSwitch);
        fun(doorFrSwitch);
        fun(doorRlSwitch);
        fun(doorRrSwitch);
        fun(doorHoodSwitch);
        fun(doorTrunkSwitch);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(doorFlSwitch);
        fun(doorFrSwitch);
        fun(doorRlSwitch);
        fun(doorRrSwitch);
        fun(doorHoodSwitch);
        fun(doorTrunkSwitch);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("doorFlSwitch", doorFlSwitch);
        fun("doorFrSwitch", doorFrSwitch);
        fun("doorRlSwitch", doorRlSwitch);
        fun("doorRrSwitch", doorRrSwitch);
        fun("doorHoodSwitch", doorHoodSwitch);
        fun("doorTrunkSwitch", doorTrunkSwitch);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("doorFlSwitch", doorFlSwitch);
        fun("doorFrSwitch", doorFrSwitch);
        fun("doorRlSwitch", doorRlSwitch);
        fun("doorRrSwitch", doorRrSwitch);
        fun("doorHoodSwitch", doorHoodSwitch);
        fun("doorTrunkSwitch", doorTrunkSwitch);
    }

    friend bool operator==(const ::ara::body9000::DoorSwitch& lhs, const ::ara::body9000::DoorSwitch& rhs) noexcept
    {
        return (lhs.doorFlSwitch == rhs.doorFlSwitch) && (lhs.doorFrSwitch == rhs.doorFrSwitch) && (lhs.doorRlSwitch == rhs.doorRlSwitch) && (lhs.doorRrSwitch == rhs.doorRrSwitch) && (lhs.doorHoodSwitch == rhs.doorHoodSwitch) && (lhs.doorTrunkSwitch == rhs.doorTrunkSwitch);
    }
};
} // namespace body9000
} // namespace ara


#endif // ARA_BODY9000_IMPL_TYPE_DOORSWITCH_H
