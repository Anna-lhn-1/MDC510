/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CHASSIS_IMPL_TYPE_GEARINFO_H
#define ARA_CHASSIS_IMPL_TYPE_GEARINFO_H

#include "ara/chassis/impl_type_gear.h"
#include "impl_type_uint8.h"
#include "ara/chassis/impl_type_uint8withvalid.h"
#include "impl_type_int32.h"

namespace ara {
namespace chassis {
struct GearInfo {
    ::ara::chassis::Gear gear;
    ::ara::chassis::Gear gearLever;
    ::UInt8 gearShiftStatus{ 0U };
    ::ara::chassis::Uint8WithValid driverOverride;
    ::Int32 faultCode{ 0 };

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
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(gear);
        fun(gearLever);
        fun(gearShiftStatus);
        fun(driverOverride);
        fun(faultCode);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("gear", gear);
        fun("gearLever", gearLever);
        fun("gearShiftStatus", gearShiftStatus);
        fun("driverOverride", driverOverride);
        fun("faultCode", faultCode);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("gear", gear);
        fun("gearLever", gearLever);
        fun("gearShiftStatus", gearShiftStatus);
        fun("driverOverride", driverOverride);
        fun("faultCode", faultCode);
    }

    friend bool operator==(const ::ara::chassis::GearInfo& lhs, const ::ara::chassis::GearInfo& rhs) noexcept
    {
        return (lhs.gear == rhs.gear) && (lhs.gearLever == rhs.gearLever) && (lhs.gearShiftStatus == rhs.gearShiftStatus) && (lhs.driverOverride == rhs.driverOverride) && (lhs.faultCode == rhs.faultCode);
    }
};
} // namespace chassis
} // namespace ara


#endif // ARA_CHASSIS_IMPL_TYPE_GEARINFO_H
