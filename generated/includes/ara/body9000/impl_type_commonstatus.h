/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_BODY9000_IMPL_TYPE_COMMONSTATUS_H
#define ARA_BODY9000_IMPL_TYPE_COMMONSTATUS_H

#include <cfloat>
#include <cmath>
#include "impl_type_uint8.h"
#include "impl_type_float.h"
#include "ara/body9000/impl_type_vindata.h"
#include "ara/body9000/impl_type_bodyreportfloat32withvalid.h"

namespace ara {
namespace body9000 {
struct CommonStatus {
    ::UInt8 hornStatus{ 0U };
    ::Float mileage{ 0.0F };
    ::ara::body9000::VinData vin{};
    ::ara::body9000::BodyReportFloat32WithValid interiorTemperature;
    ::ara::body9000::BodyReportFloat32WithValid outsideTemperature;
    ::UInt8 keyStatus{ 0U };
    ::UInt8 batterySocStatus{ 0U };
    ::UInt8 powerSocStatus{ 0U };
    ::UInt8 dcdcState{ 0U };
    ::UInt8 gapStatus{ 0U };
    ::UInt8 rearViewMirrorStatus{ 0U };
    ::UInt8 rainLightSensorStatus{ 0U };
    ::UInt8 powerMode{ 0U };
    ::UInt8 engineRun{ 0U };
    ::UInt8 chargingStatus{ 0U };

    static bool IsPlane()
    {
        return false;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(hornStatus);
        fun(mileage);
        fun(vin);
        fun(interiorTemperature);
        fun(outsideTemperature);
        fun(keyStatus);
        fun(batterySocStatus);
        fun(powerSocStatus);
        fun(dcdcState);
        fun(gapStatus);
        fun(rearViewMirrorStatus);
        fun(rainLightSensorStatus);
        fun(powerMode);
        fun(engineRun);
        fun(chargingStatus);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(hornStatus);
        fun(mileage);
        fun(vin);
        fun(interiorTemperature);
        fun(outsideTemperature);
        fun(keyStatus);
        fun(batterySocStatus);
        fun(powerSocStatus);
        fun(dcdcState);
        fun(gapStatus);
        fun(rearViewMirrorStatus);
        fun(rainLightSensorStatus);
        fun(powerMode);
        fun(engineRun);
        fun(chargingStatus);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("hornStatus", hornStatus);
        fun("mileage", mileage);
        fun("vin", vin);
        fun("interiorTemperature", interiorTemperature);
        fun("outsideTemperature", outsideTemperature);
        fun("keyStatus", keyStatus);
        fun("batterySocStatus", batterySocStatus);
        fun("powerSocStatus", powerSocStatus);
        fun("dcdcState", dcdcState);
        fun("gapStatus", gapStatus);
        fun("rearViewMirrorStatus", rearViewMirrorStatus);
        fun("rainLightSensorStatus", rainLightSensorStatus);
        fun("powerMode", powerMode);
        fun("engineRun", engineRun);
        fun("chargingStatus", chargingStatus);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("hornStatus", hornStatus);
        fun("mileage", mileage);
        fun("vin", vin);
        fun("interiorTemperature", interiorTemperature);
        fun("outsideTemperature", outsideTemperature);
        fun("keyStatus", keyStatus);
        fun("batterySocStatus", batterySocStatus);
        fun("powerSocStatus", powerSocStatus);
        fun("dcdcState", dcdcState);
        fun("gapStatus", gapStatus);
        fun("rearViewMirrorStatus", rearViewMirrorStatus);
        fun("rainLightSensorStatus", rainLightSensorStatus);
        fun("powerMode", powerMode);
        fun("engineRun", engineRun);
        fun("chargingStatus", chargingStatus);
    }

    friend bool operator==(const ::ara::body9000::CommonStatus& lhs, const ::ara::body9000::CommonStatus& rhs) noexcept
    {
        return (lhs.hornStatus == rhs.hornStatus) && (fabs(static_cast<double>(lhs.mileage - rhs.mileage)) < DBL_EPSILON) && (lhs.vin == rhs.vin) && (lhs.interiorTemperature == rhs.interiorTemperature) && (lhs.outsideTemperature == rhs.outsideTemperature) && (lhs.keyStatus == rhs.keyStatus) && (lhs.batterySocStatus == rhs.batterySocStatus) && (lhs.powerSocStatus == rhs.powerSocStatus) && (lhs.dcdcState == rhs.dcdcState) && (lhs.gapStatus == rhs.gapStatus) && (lhs.rearViewMirrorStatus == rhs.rearViewMirrorStatus) && (lhs.rainLightSensorStatus == rhs.rainLightSensorStatus) && (lhs.powerMode == rhs.powerMode) && (lhs.engineRun == rhs.engineRun) && (lhs.chargingStatus == rhs.chargingStatus);
    }
};
} // namespace body9000
} // namespace ara


#endif // ARA_BODY9000_IMPL_TYPE_COMMONSTATUS_H
