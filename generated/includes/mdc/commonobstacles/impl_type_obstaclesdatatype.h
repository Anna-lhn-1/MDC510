/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef MDC_COMMONOBSTACLES_IMPL_TYPE_OBSTACLESDATATYPE_H
#define MDC_COMMONOBSTACLES_IMPL_TYPE_OBSTACLESDATATYPE_H

#include "mdc/uss/impl_type_header.h"
#include "impl_type_uint16.h"
#include "mdc/commonobstacles/impl_type_obstaclesvec.h"
#include "impl_type_uint32.h"

namespace mdc {
namespace commonobstacles {
struct ObstaclesDataType {
    ::mdc::uss::Header header;
    ::UInt16 msgRollingCounter1{ 0U };
    ::UInt16 msgRollingCounter2{ 0U };
    ::UInt16 msgRollingCounter3{ 0U };
    ::UInt16 msgRollingCounter4{ 0U };
    ::mdc::commonobstacles::ObstaclesVec obstacleList;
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
        fun(msgRollingCounter1);
        fun(msgRollingCounter2);
        fun(msgRollingCounter3);
        fun(msgRollingCounter4);
        fun(obstacleList);
        fun(reserveMsg1);
        fun(reserveMsg2);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(header);
        fun(msgRollingCounter1);
        fun(msgRollingCounter2);
        fun(msgRollingCounter3);
        fun(msgRollingCounter4);
        fun(obstacleList);
        fun(reserveMsg1);
        fun(reserveMsg2);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("header", header);
        fun("msgRollingCounter1", msgRollingCounter1);
        fun("msgRollingCounter2", msgRollingCounter2);
        fun("msgRollingCounter3", msgRollingCounter3);
        fun("msgRollingCounter4", msgRollingCounter4);
        fun("obstacleList", obstacleList);
        fun("reserveMsg1", reserveMsg1);
        fun("reserveMsg2", reserveMsg2);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("header", header);
        fun("msgRollingCounter1", msgRollingCounter1);
        fun("msgRollingCounter2", msgRollingCounter2);
        fun("msgRollingCounter3", msgRollingCounter3);
        fun("msgRollingCounter4", msgRollingCounter4);
        fun("obstacleList", obstacleList);
        fun("reserveMsg1", reserveMsg1);
        fun("reserveMsg2", reserveMsg2);
    }

    friend bool operator==(const ::mdc::commonobstacles::ObstaclesDataType& lhs, const ::mdc::commonobstacles::ObstaclesDataType& rhs) noexcept
    {
        return (lhs.header == rhs.header) && (lhs.msgRollingCounter1 == rhs.msgRollingCounter1) && (lhs.msgRollingCounter2 == rhs.msgRollingCounter2) && (lhs.msgRollingCounter3 == rhs.msgRollingCounter3) && (lhs.msgRollingCounter4 == rhs.msgRollingCounter4) && (lhs.obstacleList == rhs.obstacleList) && (lhs.reserveMsg1 == rhs.reserveMsg1) && (lhs.reserveMsg2 == rhs.reserveMsg2);
    }
};
} // namespace commonobstacles
} // namespace mdc


#endif // MDC_COMMONOBSTACLES_IMPL_TYPE_OBSTACLESDATATYPE_H
