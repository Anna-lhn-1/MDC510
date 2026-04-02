/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_BODY9000_IMPL_TYPE_SAFETYSTATUS_H
#define ARA_BODY9000_IMPL_TYPE_SAFETYSTATUS_H

#include "impl_type_uint8.h"
#include "ara/body9000/impl_type_bodyreportuint8withvalid.h"

namespace ara {
namespace body9000 {
struct SafetyStatus {
    ::UInt8 safeBeltDriverStatus{ 0U };
    ::UInt8 safeBeltPassengerFrStatus{ 0U };
    ::UInt8 safeBeltPassengerRlStatus{ 0U };
    ::UInt8 safeBeltPassengerRmStatus{ 0U };
    ::UInt8 safeBeltPassengerRrStatus{ 0U };
    ::UInt8 driverSeatStatus{ 0U };
    ::UInt8 passengerSeatrFrStatus{ 0U };
    ::UInt8 passengerSeatrRlStatus{ 0U };
    ::UInt8 passengerSeatrRmStatus{ 0U };
    ::UInt8 passengerSeatrRrStatus{ 0U };
    ::ara::body9000::BodyReportUint8WithValid collisionEvent;

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(safeBeltDriverStatus);
        fun(safeBeltPassengerFrStatus);
        fun(safeBeltPassengerRlStatus);
        fun(safeBeltPassengerRmStatus);
        fun(safeBeltPassengerRrStatus);
        fun(driverSeatStatus);
        fun(passengerSeatrFrStatus);
        fun(passengerSeatrRlStatus);
        fun(passengerSeatrRmStatus);
        fun(passengerSeatrRrStatus);
        fun(collisionEvent);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(safeBeltDriverStatus);
        fun(safeBeltPassengerFrStatus);
        fun(safeBeltPassengerRlStatus);
        fun(safeBeltPassengerRmStatus);
        fun(safeBeltPassengerRrStatus);
        fun(driverSeatStatus);
        fun(passengerSeatrFrStatus);
        fun(passengerSeatrRlStatus);
        fun(passengerSeatrRmStatus);
        fun(passengerSeatrRrStatus);
        fun(collisionEvent);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("safeBeltDriverStatus", safeBeltDriverStatus);
        fun("safeBeltPassengerFrStatus", safeBeltPassengerFrStatus);
        fun("safeBeltPassengerRlStatus", safeBeltPassengerRlStatus);
        fun("safeBeltPassengerRmStatus", safeBeltPassengerRmStatus);
        fun("safeBeltPassengerRrStatus", safeBeltPassengerRrStatus);
        fun("driverSeatStatus", driverSeatStatus);
        fun("passengerSeatrFrStatus", passengerSeatrFrStatus);
        fun("passengerSeatrRlStatus", passengerSeatrRlStatus);
        fun("passengerSeatrRmStatus", passengerSeatrRmStatus);
        fun("passengerSeatrRrStatus", passengerSeatrRrStatus);
        fun("collisionEvent", collisionEvent);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("safeBeltDriverStatus", safeBeltDriverStatus);
        fun("safeBeltPassengerFrStatus", safeBeltPassengerFrStatus);
        fun("safeBeltPassengerRlStatus", safeBeltPassengerRlStatus);
        fun("safeBeltPassengerRmStatus", safeBeltPassengerRmStatus);
        fun("safeBeltPassengerRrStatus", safeBeltPassengerRrStatus);
        fun("driverSeatStatus", driverSeatStatus);
        fun("passengerSeatrFrStatus", passengerSeatrFrStatus);
        fun("passengerSeatrRlStatus", passengerSeatrRlStatus);
        fun("passengerSeatrRmStatus", passengerSeatrRmStatus);
        fun("passengerSeatrRrStatus", passengerSeatrRrStatus);
        fun("collisionEvent", collisionEvent);
    }

    friend bool operator==(const ::ara::body9000::SafetyStatus& lhs, const ::ara::body9000::SafetyStatus& rhs) noexcept
    {
        return (lhs.safeBeltDriverStatus == rhs.safeBeltDriverStatus) && (lhs.safeBeltPassengerFrStatus == rhs.safeBeltPassengerFrStatus) && (lhs.safeBeltPassengerRlStatus == rhs.safeBeltPassengerRlStatus) && (lhs.safeBeltPassengerRmStatus == rhs.safeBeltPassengerRmStatus) && (lhs.safeBeltPassengerRrStatus == rhs.safeBeltPassengerRrStatus) && (lhs.driverSeatStatus == rhs.driverSeatStatus) && (lhs.passengerSeatrFrStatus == rhs.passengerSeatrFrStatus) && (lhs.passengerSeatrRlStatus == rhs.passengerSeatrRlStatus) && (lhs.passengerSeatrRmStatus == rhs.passengerSeatrRmStatus) && (lhs.passengerSeatrRrStatus == rhs.passengerSeatrRrStatus) && (lhs.collisionEvent == rhs.collisionEvent);
    }
};
} // namespace body9000
} // namespace ara


#endif // ARA_BODY9000_IMPL_TYPE_SAFETYSTATUS_H
