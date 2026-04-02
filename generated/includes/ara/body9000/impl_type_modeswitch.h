/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_BODY9000_IMPL_TYPE_MODESWITCH_H
#define ARA_BODY9000_IMPL_TYPE_MODESWITCH_H

#include "impl_type_uint8.h"

namespace ara {
namespace body9000 {
struct ModeSwitch {
    ::UInt8 autoDriveSwitch{ 0U };
    ::UInt8 emergencySwitch{ 0U };
    ::UInt8 apaSwitch{ 0U };
    ::UInt8 lkaSwitch{ 0U };
    ::UInt8 speedLimitSwitch{ 0U };
    ::UInt8 accSwitchOnOff{ 0U };
    ::UInt8 accSwitchResume{ 0U };
    ::UInt8 accSwitchCancel{ 0U };
    ::UInt8 accSwitchSpeedInc{ 0U };
    ::UInt8 accSwitchSpeedDec{ 0U };
    ::UInt8 accSwitchGapInc{ 0U };
    ::UInt8 accSwitchGapDec{ 0U };
    ::UInt8 switchAvl{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(autoDriveSwitch);
        fun(emergencySwitch);
        fun(apaSwitch);
        fun(lkaSwitch);
        fun(speedLimitSwitch);
        fun(accSwitchOnOff);
        fun(accSwitchResume);
        fun(accSwitchCancel);
        fun(accSwitchSpeedInc);
        fun(accSwitchSpeedDec);
        fun(accSwitchGapInc);
        fun(accSwitchGapDec);
        fun(switchAvl);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(autoDriveSwitch);
        fun(emergencySwitch);
        fun(apaSwitch);
        fun(lkaSwitch);
        fun(speedLimitSwitch);
        fun(accSwitchOnOff);
        fun(accSwitchResume);
        fun(accSwitchCancel);
        fun(accSwitchSpeedInc);
        fun(accSwitchSpeedDec);
        fun(accSwitchGapInc);
        fun(accSwitchGapDec);
        fun(switchAvl);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("autoDriveSwitch", autoDriveSwitch);
        fun("emergencySwitch", emergencySwitch);
        fun("apaSwitch", apaSwitch);
        fun("lkaSwitch", lkaSwitch);
        fun("speedLimitSwitch", speedLimitSwitch);
        fun("accSwitchOnOff", accSwitchOnOff);
        fun("accSwitchResume", accSwitchResume);
        fun("accSwitchCancel", accSwitchCancel);
        fun("accSwitchSpeedInc", accSwitchSpeedInc);
        fun("accSwitchSpeedDec", accSwitchSpeedDec);
        fun("accSwitchGapInc", accSwitchGapInc);
        fun("accSwitchGapDec", accSwitchGapDec);
        fun("switchAvl", switchAvl);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("autoDriveSwitch", autoDriveSwitch);
        fun("emergencySwitch", emergencySwitch);
        fun("apaSwitch", apaSwitch);
        fun("lkaSwitch", lkaSwitch);
        fun("speedLimitSwitch", speedLimitSwitch);
        fun("accSwitchOnOff", accSwitchOnOff);
        fun("accSwitchResume", accSwitchResume);
        fun("accSwitchCancel", accSwitchCancel);
        fun("accSwitchSpeedInc", accSwitchSpeedInc);
        fun("accSwitchSpeedDec", accSwitchSpeedDec);
        fun("accSwitchGapInc", accSwitchGapInc);
        fun("accSwitchGapDec", accSwitchGapDec);
        fun("switchAvl", switchAvl);
    }

    friend bool operator==(const ::ara::body9000::ModeSwitch& lhs, const ::ara::body9000::ModeSwitch& rhs) noexcept
    {
        return (lhs.autoDriveSwitch == rhs.autoDriveSwitch) && (lhs.emergencySwitch == rhs.emergencySwitch) && (lhs.apaSwitch == rhs.apaSwitch) && (lhs.lkaSwitch == rhs.lkaSwitch) && (lhs.speedLimitSwitch == rhs.speedLimitSwitch) && (lhs.accSwitchOnOff == rhs.accSwitchOnOff) && (lhs.accSwitchResume == rhs.accSwitchResume) && (lhs.accSwitchCancel == rhs.accSwitchCancel) && (lhs.accSwitchSpeedInc == rhs.accSwitchSpeedInc) && (lhs.accSwitchSpeedDec == rhs.accSwitchSpeedDec) && (lhs.accSwitchGapInc == rhs.accSwitchGapInc) && (lhs.accSwitchGapDec == rhs.accSwitchGapDec) && (lhs.switchAvl == rhs.switchAvl);
    }
};
} // namespace body9000
} // namespace ara


#endif // ARA_BODY9000_IMPL_TYPE_MODESWITCH_H
