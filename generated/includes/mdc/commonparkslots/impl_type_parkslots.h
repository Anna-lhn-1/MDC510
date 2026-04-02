/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef MDC_COMMONPARKSLOTS_IMPL_TYPE_PARKSLOTS_H
#define MDC_COMMONPARKSLOTS_IMPL_TYPE_PARKSLOTS_H

#include <cfloat>
#include <cmath>
#include "impl_type_uint8.h"
#include "impl_type_uint16.h"
#include "impl_type_float.h"
#include "mdc/commonobstacles/impl_type_obstaclesvec.h"
#include "impl_type_uint64.h"
#include "impl_type_uint32.h"

namespace mdc {
namespace commonparkslots {
struct ParkSlots {
    ::UInt8 slotId{ 0U };
    ::UInt8 searchingStatus{ 0U };
    ::UInt8 position{ 0U };
    ::UInt8 type{ 0U };
    ::UInt16 length{ 0U };
    ::UInt8 parkSlotStatus{ 0U };
    ::UInt16 depth{ 0U };
    ::Float vehicleX{ 0.0F };
    ::Float vehicleY{ 0.0F };
    ::Float vehicleAlpha{ 0.0F };
    ::mdc::commonobstacles::ObstaclesVec objectList;
    ::UInt64 timeStamp{ 0U };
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
        fun(slotId);
        fun(searchingStatus);
        fun(position);
        fun(type);
        fun(length);
        fun(parkSlotStatus);
        fun(depth);
        fun(vehicleX);
        fun(vehicleY);
        fun(vehicleAlpha);
        fun(objectList);
        fun(timeStamp);
        fun(reserveMsg1);
        fun(reserveMsg2);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(slotId);
        fun(searchingStatus);
        fun(position);
        fun(type);
        fun(length);
        fun(parkSlotStatus);
        fun(depth);
        fun(vehicleX);
        fun(vehicleY);
        fun(vehicleAlpha);
        fun(objectList);
        fun(timeStamp);
        fun(reserveMsg1);
        fun(reserveMsg2);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("slotId", slotId);
        fun("searchingStatus", searchingStatus);
        fun("position", position);
        fun("type", type);
        fun("length", length);
        fun("parkSlotStatus", parkSlotStatus);
        fun("depth", depth);
        fun("vehicleX", vehicleX);
        fun("vehicleY", vehicleY);
        fun("vehicleAlpha", vehicleAlpha);
        fun("objectList", objectList);
        fun("timeStamp", timeStamp);
        fun("reserveMsg1", reserveMsg1);
        fun("reserveMsg2", reserveMsg2);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("slotId", slotId);
        fun("searchingStatus", searchingStatus);
        fun("position", position);
        fun("type", type);
        fun("length", length);
        fun("parkSlotStatus", parkSlotStatus);
        fun("depth", depth);
        fun("vehicleX", vehicleX);
        fun("vehicleY", vehicleY);
        fun("vehicleAlpha", vehicleAlpha);
        fun("objectList", objectList);
        fun("timeStamp", timeStamp);
        fun("reserveMsg1", reserveMsg1);
        fun("reserveMsg2", reserveMsg2);
    }

    friend bool operator==(const ::mdc::commonparkslots::ParkSlots& lhs, const ::mdc::commonparkslots::ParkSlots& rhs) noexcept
    {
        return (lhs.slotId == rhs.slotId) && (lhs.searchingStatus == rhs.searchingStatus) && (lhs.position == rhs.position) && (lhs.type == rhs.type) && (lhs.length == rhs.length) && (lhs.parkSlotStatus == rhs.parkSlotStatus) && (lhs.depth == rhs.depth) && (fabs(static_cast<double>(lhs.vehicleX - rhs.vehicleX)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.vehicleY - rhs.vehicleY)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.vehicleAlpha - rhs.vehicleAlpha)) < DBL_EPSILON) && (lhs.objectList == rhs.objectList) && (lhs.timeStamp == rhs.timeStamp) && (lhs.reserveMsg1 == rhs.reserveMsg1) && (lhs.reserveMsg2 == rhs.reserveMsg2);
    }
};
} // namespace commonparkslots
} // namespace mdc


#endif // MDC_COMMONPARKSLOTS_IMPL_TYPE_PARKSLOTS_H
