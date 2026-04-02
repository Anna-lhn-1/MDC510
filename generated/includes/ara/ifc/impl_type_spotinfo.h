/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_IFC_IMPL_TYPE_SPOTINFO_H
#define ARA_IFC_IMPL_TYPE_SPOTINFO_H

#include <cfloat>
#include <cmath>
#include "impl_type_float.h"
#include "impl_type_uint16.h"
#include "impl_type_uint8.h"
#include "impl_type_uint32.h"

namespace ara {
namespace ifc {
struct SpotInfo {
    ::Float horizontalPosLeftAngle{ 0.0F };
    ::Float horizontalPosRightAngle{ 0.0F };
    ::UInt16 distance{ 0U };
    ::UInt8 type{ 0U };
    ::UInt32 validFlag{ 0U };
    ::Float horizontalMovingSpeed{ 0.0F };
    ::Float verticalPosAngle{ 0.0F };
    ::UInt8 objClass{ 0U };
    ::UInt8 trackingFlag{ 0U };
    ::UInt32 reserved1{ 0U };
    ::UInt32 reserved2{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(horizontalPosLeftAngle);
        fun(horizontalPosRightAngle);
        fun(distance);
        fun(type);
        fun(validFlag);
        fun(horizontalMovingSpeed);
        fun(verticalPosAngle);
        fun(objClass);
        fun(trackingFlag);
        fun(reserved1);
        fun(reserved2);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(horizontalPosLeftAngle);
        fun(horizontalPosRightAngle);
        fun(distance);
        fun(type);
        fun(validFlag);
        fun(horizontalMovingSpeed);
        fun(verticalPosAngle);
        fun(objClass);
        fun(trackingFlag);
        fun(reserved1);
        fun(reserved2);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("horizontalPosLeftAngle", horizontalPosLeftAngle);
        fun("horizontalPosRightAngle", horizontalPosRightAngle);
        fun("distance", distance);
        fun("type", type);
        fun("validFlag", validFlag);
        fun("horizontalMovingSpeed", horizontalMovingSpeed);
        fun("verticalPosAngle", verticalPosAngle);
        fun("objClass", objClass);
        fun("trackingFlag", trackingFlag);
        fun("reserved1", reserved1);
        fun("reserved2", reserved2);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("horizontalPosLeftAngle", horizontalPosLeftAngle);
        fun("horizontalPosRightAngle", horizontalPosRightAngle);
        fun("distance", distance);
        fun("type", type);
        fun("validFlag", validFlag);
        fun("horizontalMovingSpeed", horizontalMovingSpeed);
        fun("verticalPosAngle", verticalPosAngle);
        fun("objClass", objClass);
        fun("trackingFlag", trackingFlag);
        fun("reserved1", reserved1);
        fun("reserved2", reserved2);
    }

    friend bool operator==(const ::ara::ifc::SpotInfo& lhs, const ::ara::ifc::SpotInfo& rhs) noexcept
    {
        return (fabs(static_cast<double>(lhs.horizontalPosLeftAngle - rhs.horizontalPosLeftAngle)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.horizontalPosRightAngle - rhs.horizontalPosRightAngle)) < DBL_EPSILON) && (lhs.distance == rhs.distance) && (lhs.type == rhs.type) && (lhs.validFlag == rhs.validFlag) && (fabs(static_cast<double>(lhs.horizontalMovingSpeed - rhs.horizontalMovingSpeed)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.verticalPosAngle - rhs.verticalPosAngle)) < DBL_EPSILON) && (lhs.objClass == rhs.objClass) && (lhs.trackingFlag == rhs.trackingFlag) && (lhs.reserved1 == rhs.reserved1) && (lhs.reserved2 == rhs.reserved2);
    }
};
} // namespace ifc
} // namespace ara


#endif // ARA_IFC_IMPL_TYPE_SPOTINFO_H
