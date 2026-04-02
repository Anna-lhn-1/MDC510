/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef MDC_COMMONOBSTACLES_IMPL_TYPE_OBSTACLES_H
#define MDC_COMMONOBSTACLES_IMPL_TYPE_OBSTACLES_H

#include <cfloat>
#include <cmath>
#include "impl_type_uint8.h"
#include "impl_type_float.h"
#include "impl_type_uint64.h"
#include "impl_type_uint32.h"

namespace mdc {
namespace commonobstacles {
struct Obstacles {
    ::UInt8 objType{ 0U };
    ::Float objConfidence{ 0.0F };
    ::UInt8 objHeight{ 0U };
    ::Float objHeightConfidence{ 0.0F };
    ::Float objStartX{ 0.0F };
    ::Float objStartY{ 0.0F };
    ::UInt8 objStartStatus{ 0U };
    ::Float objStartAlpha{ 0.0F };
    ::Float objEndX{ 0.0F };
    ::Float objEndY{ 0.0F };
    ::UInt8 objEndStatus{ 0U };
    ::Float objEndAlpha{ 0.0F };
    ::UInt64 objTimeStamp{ 0U };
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
        fun(objType);
        fun(objConfidence);
        fun(objHeight);
        fun(objHeightConfidence);
        fun(objStartX);
        fun(objStartY);
        fun(objStartStatus);
        fun(objStartAlpha);
        fun(objEndX);
        fun(objEndY);
        fun(objEndStatus);
        fun(objEndAlpha);
        fun(objTimeStamp);
        fun(reserveMsg1);
        fun(reserveMsg2);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(objType);
        fun(objConfidence);
        fun(objHeight);
        fun(objHeightConfidence);
        fun(objStartX);
        fun(objStartY);
        fun(objStartStatus);
        fun(objStartAlpha);
        fun(objEndX);
        fun(objEndY);
        fun(objEndStatus);
        fun(objEndAlpha);
        fun(objTimeStamp);
        fun(reserveMsg1);
        fun(reserveMsg2);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("objType", objType);
        fun("objConfidence", objConfidence);
        fun("objHeight", objHeight);
        fun("objHeightConfidence", objHeightConfidence);
        fun("objStartX", objStartX);
        fun("objStartY", objStartY);
        fun("objStartStatus", objStartStatus);
        fun("objStartAlpha", objStartAlpha);
        fun("objEndX", objEndX);
        fun("objEndY", objEndY);
        fun("objEndStatus", objEndStatus);
        fun("objEndAlpha", objEndAlpha);
        fun("objTimeStamp", objTimeStamp);
        fun("reserveMsg1", reserveMsg1);
        fun("reserveMsg2", reserveMsg2);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("objType", objType);
        fun("objConfidence", objConfidence);
        fun("objHeight", objHeight);
        fun("objHeightConfidence", objHeightConfidence);
        fun("objStartX", objStartX);
        fun("objStartY", objStartY);
        fun("objStartStatus", objStartStatus);
        fun("objStartAlpha", objStartAlpha);
        fun("objEndX", objEndX);
        fun("objEndY", objEndY);
        fun("objEndStatus", objEndStatus);
        fun("objEndAlpha", objEndAlpha);
        fun("objTimeStamp", objTimeStamp);
        fun("reserveMsg1", reserveMsg1);
        fun("reserveMsg2", reserveMsg2);
    }

    friend bool operator==(const ::mdc::commonobstacles::Obstacles& lhs, const ::mdc::commonobstacles::Obstacles& rhs) noexcept
    {
        return (lhs.objType == rhs.objType) && (fabs(static_cast<double>(lhs.objConfidence - rhs.objConfidence)) < DBL_EPSILON) && (lhs.objHeight == rhs.objHeight) && (fabs(static_cast<double>(lhs.objHeightConfidence - rhs.objHeightConfidence)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.objStartX - rhs.objStartX)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.objStartY - rhs.objStartY)) < DBL_EPSILON) && (lhs.objStartStatus == rhs.objStartStatus) && (fabs(static_cast<double>(lhs.objStartAlpha - rhs.objStartAlpha)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.objEndX - rhs.objEndX)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.objEndY - rhs.objEndY)) < DBL_EPSILON) && (lhs.objEndStatus == rhs.objEndStatus) && (fabs(static_cast<double>(lhs.objEndAlpha - rhs.objEndAlpha)) < DBL_EPSILON) && (lhs.objTimeStamp == rhs.objTimeStamp) && (lhs.reserveMsg1 == rhs.reserveMsg1) && (lhs.reserveMsg2 == rhs.reserveMsg2);
    }
};
} // namespace commonobstacles
} // namespace mdc


#endif // MDC_COMMONOBSTACLES_IMPL_TYPE_OBSTACLES_H
