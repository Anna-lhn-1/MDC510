/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef MDC_COMMONPARKSLOTS_IMPL_TYPE_PARKSLOTSDATATYPE_H
#define MDC_COMMONPARKSLOTS_IMPL_TYPE_PARKSLOTSDATATYPE_H

#include "mdc/uss/impl_type_header.h"
#include "impl_type_uint16.h"
#include "mdc/commonparkslots/impl_type_parkslotsvec.h"
#include "impl_type_uint32.h"

namespace mdc {
namespace commonparkslots {
struct ParkSlotsDataType {
    ::mdc::uss::Header header;
    ::UInt16 msgRollingCounterLeft{ 0U };
    ::UInt16 msgRollingCounterRight{ 0U };
    ::UInt16 parkSlotSystemStatus{ 0U };
    ::mdc::commonparkslots::ParkSlotsVec parkSlotsList;
    ::UInt32 reserveMsg1{ 0U };
    ::UInt32 reserveMsg2{ 0U };

    static bool IsPlane()
    {
        return false;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(header);
        fun(msgRollingCounterLeft);
        fun(msgRollingCounterRight);
        fun(parkSlotSystemStatus);
        fun(parkSlotsList);
        fun(reserveMsg1);
        fun(reserveMsg2);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(header);
        fun(msgRollingCounterLeft);
        fun(msgRollingCounterRight);
        fun(parkSlotSystemStatus);
        fun(parkSlotsList);
        fun(reserveMsg1);
        fun(reserveMsg2);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("header", header);
        fun("msgRollingCounterLeft", msgRollingCounterLeft);
        fun("msgRollingCounterRight", msgRollingCounterRight);
        fun("parkSlotSystemStatus", parkSlotSystemStatus);
        fun("parkSlotsList", parkSlotsList);
        fun("reserveMsg1", reserveMsg1);
        fun("reserveMsg2", reserveMsg2);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("header", header);
        fun("msgRollingCounterLeft", msgRollingCounterLeft);
        fun("msgRollingCounterRight", msgRollingCounterRight);
        fun("parkSlotSystemStatus", parkSlotSystemStatus);
        fun("parkSlotsList", parkSlotsList);
        fun("reserveMsg1", reserveMsg1);
        fun("reserveMsg2", reserveMsg2);
    }

    friend bool operator==(const ::mdc::commonparkslots::ParkSlotsDataType& lhs, const ::mdc::commonparkslots::ParkSlotsDataType& rhs) noexcept
    {
        return (lhs.header == rhs.header) && (lhs.msgRollingCounterLeft == rhs.msgRollingCounterLeft) && (lhs.msgRollingCounterRight == rhs.msgRollingCounterRight) && (lhs.parkSlotSystemStatus == rhs.parkSlotSystemStatus) && (lhs.parkSlotsList == rhs.parkSlotsList) && (lhs.reserveMsg1 == rhs.reserveMsg1) && (lhs.reserveMsg2 == rhs.reserveMsg2);
    }
};
} // namespace commonparkslots
} // namespace mdc


#endif // MDC_COMMONPARKSLOTS_IMPL_TYPE_PARKSLOTSDATATYPE_H
