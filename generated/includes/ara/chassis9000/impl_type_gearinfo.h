/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CHASSIS9000_IMPL_TYPE_GEARINFO_H
#define ARA_CHASSIS9000_IMPL_TYPE_GEARINFO_H

#include "ara/chassis9000/impl_type_gear.h"
#include "impl_type_uint8.h"
#include "ara/chassis9000/impl_type_uint8withvalid.h"
#include "impl_type_int32.h"

namespace ara {
namespace chassis9000 {
struct GearInfo {
    ::ara::chassis9000::Gear gear;
    ::ara::chassis9000::Gear gearLever;
    ::UInt8 gearShiftStatus{ 0U };
    ::ara::chassis9000::Uint8WithValid driverOverride;
    ::Int32 faultCode{ 0 };
    ::UInt8 gearCmd{ 0U };
    ::UInt8 gearWorkMode{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(gear);
        fun(gearLever);
        fun(gearShiftStatus);
        fun(driverOverride);
        fun(faultCode);
        fun(gearCmd);
        fun(gearWorkMode);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(gear);
        fun(gearLever);
        fun(gearShiftStatus);
        fun(driverOverride);
        fun(faultCode);
        fun(gearCmd);
        fun(gearWorkMode);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("gear", gear);
        fun("gearLever", gearLever);
        fun("gearShiftStatus", gearShiftStatus);
        fun("driverOverride", driverOverride);
        fun("faultCode", faultCode);
        fun("gearCmd", gearCmd);
        fun("gearWorkMode", gearWorkMode);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("gear", gear);
        fun("gearLever", gearLever);
        fun("gearShiftStatus", gearShiftStatus);
        fun("driverOverride", driverOverride);
        fun("faultCode", faultCode);
        fun("gearCmd", gearCmd);
        fun("gearWorkMode", gearWorkMode);
    }

    friend bool operator==(const ::ara::chassis9000::GearInfo& lhs, const ::ara::chassis9000::GearInfo& rhs) noexcept
    {
        return (lhs.gear == rhs.gear) && (lhs.gearLever == rhs.gearLever) && (lhs.gearShiftStatus == rhs.gearShiftStatus) && (lhs.driverOverride == rhs.driverOverride) && (lhs.faultCode == rhs.faultCode) && (lhs.gearCmd == rhs.gearCmd) && (lhs.gearWorkMode == rhs.gearWorkMode);
    }
};
} // namespace chassis9000
} // namespace ara


#endif // ARA_CHASSIS9000_IMPL_TYPE_GEARINFO_H
