/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_BODY9000_IMPL_TYPE_PEPSSWITCH_H
#define ARA_BODY9000_IMPL_TYPE_PEPSSWITCH_H

#include "impl_type_uint8.h"

namespace ara {
namespace body9000 {
struct PepsSwitch {
    ::UInt8 pepsSwitch{ 0U };
    ::UInt8 pepsSwitchUnLock{ 0U };
    ::UInt8 pepsSwitchPackIn{ 0U };
    ::UInt8 pepsSwitchPackOut{ 0U };
    ::UInt8 pepsSwitchTrunkOpen{ 0U };
    ::UInt8 pepsSwitchTrunkClose{ 0U };
    ::UInt8 pepsSwitchRemoteStart{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(pepsSwitch);
        fun(pepsSwitchUnLock);
        fun(pepsSwitchPackIn);
        fun(pepsSwitchPackOut);
        fun(pepsSwitchTrunkOpen);
        fun(pepsSwitchTrunkClose);
        fun(pepsSwitchRemoteStart);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(pepsSwitch);
        fun(pepsSwitchUnLock);
        fun(pepsSwitchPackIn);
        fun(pepsSwitchPackOut);
        fun(pepsSwitchTrunkOpen);
        fun(pepsSwitchTrunkClose);
        fun(pepsSwitchRemoteStart);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("pepsSwitch", pepsSwitch);
        fun("pepsSwitchUnLock", pepsSwitchUnLock);
        fun("pepsSwitchPackIn", pepsSwitchPackIn);
        fun("pepsSwitchPackOut", pepsSwitchPackOut);
        fun("pepsSwitchTrunkOpen", pepsSwitchTrunkOpen);
        fun("pepsSwitchTrunkClose", pepsSwitchTrunkClose);
        fun("pepsSwitchRemoteStart", pepsSwitchRemoteStart);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("pepsSwitch", pepsSwitch);
        fun("pepsSwitchUnLock", pepsSwitchUnLock);
        fun("pepsSwitchPackIn", pepsSwitchPackIn);
        fun("pepsSwitchPackOut", pepsSwitchPackOut);
        fun("pepsSwitchTrunkOpen", pepsSwitchTrunkOpen);
        fun("pepsSwitchTrunkClose", pepsSwitchTrunkClose);
        fun("pepsSwitchRemoteStart", pepsSwitchRemoteStart);
    }

    friend bool operator==(const ::ara::body9000::PepsSwitch& lhs, const ::ara::body9000::PepsSwitch& rhs) noexcept
    {
        return (lhs.pepsSwitch == rhs.pepsSwitch) && (lhs.pepsSwitchUnLock == rhs.pepsSwitchUnLock) && (lhs.pepsSwitchPackIn == rhs.pepsSwitchPackIn) && (lhs.pepsSwitchPackOut == rhs.pepsSwitchPackOut) && (lhs.pepsSwitchTrunkOpen == rhs.pepsSwitchTrunkOpen) && (lhs.pepsSwitchTrunkClose == rhs.pepsSwitchTrunkClose) && (lhs.pepsSwitchRemoteStart == rhs.pepsSwitchRemoteStart);
    }
};
} // namespace body9000
} // namespace ara


#endif // ARA_BODY9000_IMPL_TYPE_PEPSSWITCH_H
