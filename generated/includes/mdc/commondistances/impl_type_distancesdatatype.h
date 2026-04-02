/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef MDC_COMMONDISTANCES_IMPL_TYPE_DISTANCESDATATYPE_H
#define MDC_COMMONDISTANCES_IMPL_TYPE_DISTANCESDATATYPE_H

#include "mdc/uss/impl_type_header.h"
#include "impl_type_uint16.h"
#include "mdc/commondistances/impl_type_distancesvec.h"
#include "impl_type_uint8.h"
#include "impl_type_uint32.h"

namespace mdc {
namespace commondistances {
struct DistancesDataType {
    ::mdc::uss::Header header;
    ::UInt16 msgRollingCounterFront{ 0U };
    ::UInt16 msgRollingCounterRear{ 0U };
    ::mdc::commondistances::DistancesVec distanceInfoList;
    ::UInt8 frontNearBrrDist{ 0U };
    ::UInt8 rearNearBrrDist{ 0U };
    ::UInt8 frontSoundIndication{ 0U };
    ::UInt8 rearSoundIndication{ 0U };
    ::UInt8 sideSoundIndication{ 0U };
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
        fun(msgRollingCounterFront);
        fun(msgRollingCounterRear);
        fun(distanceInfoList);
        fun(frontNearBrrDist);
        fun(rearNearBrrDist);
        fun(frontSoundIndication);
        fun(rearSoundIndication);
        fun(sideSoundIndication);
        fun(reserveMsg1);
        fun(reserveMsg2);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(header);
        fun(msgRollingCounterFront);
        fun(msgRollingCounterRear);
        fun(distanceInfoList);
        fun(frontNearBrrDist);
        fun(rearNearBrrDist);
        fun(frontSoundIndication);
        fun(rearSoundIndication);
        fun(sideSoundIndication);
        fun(reserveMsg1);
        fun(reserveMsg2);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("header", header);
        fun("msgRollingCounterFront", msgRollingCounterFront);
        fun("msgRollingCounterRear", msgRollingCounterRear);
        fun("distanceInfoList", distanceInfoList);
        fun("frontNearBrrDist", frontNearBrrDist);
        fun("rearNearBrrDist", rearNearBrrDist);
        fun("frontSoundIndication", frontSoundIndication);
        fun("rearSoundIndication", rearSoundIndication);
        fun("sideSoundIndication", sideSoundIndication);
        fun("reserveMsg1", reserveMsg1);
        fun("reserveMsg2", reserveMsg2);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("header", header);
        fun("msgRollingCounterFront", msgRollingCounterFront);
        fun("msgRollingCounterRear", msgRollingCounterRear);
        fun("distanceInfoList", distanceInfoList);
        fun("frontNearBrrDist", frontNearBrrDist);
        fun("rearNearBrrDist", rearNearBrrDist);
        fun("frontSoundIndication", frontSoundIndication);
        fun("rearSoundIndication", rearSoundIndication);
        fun("sideSoundIndication", sideSoundIndication);
        fun("reserveMsg1", reserveMsg1);
        fun("reserveMsg2", reserveMsg2);
    }

    friend bool operator==(const ::mdc::commondistances::DistancesDataType& lhs, const ::mdc::commondistances::DistancesDataType& rhs) noexcept
    {
        return (lhs.header == rhs.header) && (lhs.msgRollingCounterFront == rhs.msgRollingCounterFront) && (lhs.msgRollingCounterRear == rhs.msgRollingCounterRear) && (lhs.distanceInfoList == rhs.distanceInfoList) && (lhs.frontNearBrrDist == rhs.frontNearBrrDist) && (lhs.rearNearBrrDist == rhs.rearNearBrrDist) && (lhs.frontSoundIndication == rhs.frontSoundIndication) && (lhs.rearSoundIndication == rhs.rearSoundIndication) && (lhs.sideSoundIndication == rhs.sideSoundIndication) && (lhs.reserveMsg1 == rhs.reserveMsg1) && (lhs.reserveMsg2 == rhs.reserveMsg2);
    }
};
} // namespace commondistances
} // namespace mdc


#endif // MDC_COMMONDISTANCES_IMPL_TYPE_DISTANCESDATATYPE_H
