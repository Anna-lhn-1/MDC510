/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef MDC_COMMONDISTANCES_IMPL_TYPE_DISTANCES_H
#define MDC_COMMONDISTANCES_IMPL_TYPE_DISTANCES_H

#include "impl_type_uint16.h"
#include "impl_type_uint64.h"
#include "impl_type_uint8.h"
#include "impl_type_uint32.h"

namespace mdc {
namespace commondistances {
struct Distances {
    ::UInt16 id{ 0U };
    ::UInt16 zoneDistance{ 0U };
    ::UInt64 zoneDistanceTimeStamp{ 0U };
    ::UInt16 directDistance{ 0U };
    ::UInt64 directDistanceTimeStamp{ 0U };
    ::UInt8 blind{ 0U };
    ::UInt16 crossDistanceLeft{ 0U };
    ::UInt16 crossDistanceRight{ 0U };
    ::UInt64 crossDistanceLeftTimeStamp{ 0U };
    ::UInt64 crossDistanceRightTimeStamp{ 0U };
    ::UInt8 confidence{ 0U };
    ::UInt8 sonarCounter{ 0U };
    ::UInt32 reserveMsg1{ 0U };
    ::UInt32 reserveMsg2{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(id);
        fun(zoneDistance);
        fun(zoneDistanceTimeStamp);
        fun(directDistance);
        fun(directDistanceTimeStamp);
        fun(blind);
        fun(crossDistanceLeft);
        fun(crossDistanceRight);
        fun(crossDistanceLeftTimeStamp);
        fun(crossDistanceRightTimeStamp);
        fun(confidence);
        fun(sonarCounter);
        fun(reserveMsg1);
        fun(reserveMsg2);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(id);
        fun(zoneDistance);
        fun(zoneDistanceTimeStamp);
        fun(directDistance);
        fun(directDistanceTimeStamp);
        fun(blind);
        fun(crossDistanceLeft);
        fun(crossDistanceRight);
        fun(crossDistanceLeftTimeStamp);
        fun(crossDistanceRightTimeStamp);
        fun(confidence);
        fun(sonarCounter);
        fun(reserveMsg1);
        fun(reserveMsg2);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("id", id);
        fun("zoneDistance", zoneDistance);
        fun("zoneDistanceTimeStamp", zoneDistanceTimeStamp);
        fun("directDistance", directDistance);
        fun("directDistanceTimeStamp", directDistanceTimeStamp);
        fun("blind", blind);
        fun("crossDistanceLeft", crossDistanceLeft);
        fun("crossDistanceRight", crossDistanceRight);
        fun("crossDistanceLeftTimeStamp", crossDistanceLeftTimeStamp);
        fun("crossDistanceRightTimeStamp", crossDistanceRightTimeStamp);
        fun("confidence", confidence);
        fun("sonarCounter", sonarCounter);
        fun("reserveMsg1", reserveMsg1);
        fun("reserveMsg2", reserveMsg2);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("id", id);
        fun("zoneDistance", zoneDistance);
        fun("zoneDistanceTimeStamp", zoneDistanceTimeStamp);
        fun("directDistance", directDistance);
        fun("directDistanceTimeStamp", directDistanceTimeStamp);
        fun("blind", blind);
        fun("crossDistanceLeft", crossDistanceLeft);
        fun("crossDistanceRight", crossDistanceRight);
        fun("crossDistanceLeftTimeStamp", crossDistanceLeftTimeStamp);
        fun("crossDistanceRightTimeStamp", crossDistanceRightTimeStamp);
        fun("confidence", confidence);
        fun("sonarCounter", sonarCounter);
        fun("reserveMsg1", reserveMsg1);
        fun("reserveMsg2", reserveMsg2);
    }

    friend bool operator==(const ::mdc::commondistances::Distances& lhs, const ::mdc::commondistances::Distances& rhs) noexcept
    {
        return (lhs.id == rhs.id) && (lhs.zoneDistance == rhs.zoneDistance) && (lhs.zoneDistanceTimeStamp == rhs.zoneDistanceTimeStamp) && (lhs.directDistance == rhs.directDistance) && (lhs.directDistanceTimeStamp == rhs.directDistanceTimeStamp) && (lhs.blind == rhs.blind) && (lhs.crossDistanceLeft == rhs.crossDistanceLeft) && (lhs.crossDistanceRight == rhs.crossDistanceRight) && (lhs.crossDistanceLeftTimeStamp == rhs.crossDistanceLeftTimeStamp) && (lhs.crossDistanceRightTimeStamp == rhs.crossDistanceRightTimeStamp) && (lhs.confidence == rhs.confidence) && (lhs.sonarCounter == rhs.sonarCounter) && (lhs.reserveMsg1 == rhs.reserveMsg1) && (lhs.reserveMsg2 == rhs.reserveMsg2);
    }
};
} // namespace commondistances
} // namespace mdc


#endif // MDC_COMMONDISTANCES_IMPL_TYPE_DISTANCES_H
