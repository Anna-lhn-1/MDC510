/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_IFC_IMPL_TYPE_LINEINFO_H
#define ARA_IFC_IMPL_TYPE_LINEINFO_H

#include <cfloat>
#include <cmath>
#include "impl_type_uint8.h"
#include "impl_type_float.h"
#include "impl_type_uint32.h"

namespace ara {
namespace ifc {
struct LineInfo {
    ::UInt8 lineId{ 0U };
    ::Float dy{ 0.0F };
    ::UInt8 type{ 0U };
    ::Float curvChange{ 0.0F };
    ::UInt8 colorClass{ 0U };
    ::Float curv{ 0.0F };
    ::Float lineWidth{ 0.0F };
    ::UInt8 measureType{ 0U };
    ::Float typeConf{ 0.0F };
    ::Float existProb{ 0.0F };
    ::Float dxStart{ 0.0F };
    ::Float dxEnd{ 0.0F };
    ::Float headingAngle{ 0.0F };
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
        fun(lineId);
        fun(dy);
        fun(type);
        fun(curvChange);
        fun(colorClass);
        fun(curv);
        fun(lineWidth);
        fun(measureType);
        fun(typeConf);
        fun(existProb);
        fun(dxStart);
        fun(dxEnd);
        fun(headingAngle);
        fun(reserved1);
        fun(reserved2);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(lineId);
        fun(dy);
        fun(type);
        fun(curvChange);
        fun(colorClass);
        fun(curv);
        fun(lineWidth);
        fun(measureType);
        fun(typeConf);
        fun(existProb);
        fun(dxStart);
        fun(dxEnd);
        fun(headingAngle);
        fun(reserved1);
        fun(reserved2);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("lineId", lineId);
        fun("dy", dy);
        fun("type", type);
        fun("curvChange", curvChange);
        fun("colorClass", colorClass);
        fun("curv", curv);
        fun("lineWidth", lineWidth);
        fun("measureType", measureType);
        fun("typeConf", typeConf);
        fun("existProb", existProb);
        fun("dxStart", dxStart);
        fun("dxEnd", dxEnd);
        fun("headingAngle", headingAngle);
        fun("reserved1", reserved1);
        fun("reserved2", reserved2);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("lineId", lineId);
        fun("dy", dy);
        fun("type", type);
        fun("curvChange", curvChange);
        fun("colorClass", colorClass);
        fun("curv", curv);
        fun("lineWidth", lineWidth);
        fun("measureType", measureType);
        fun("typeConf", typeConf);
        fun("existProb", existProb);
        fun("dxStart", dxStart);
        fun("dxEnd", dxEnd);
        fun("headingAngle", headingAngle);
        fun("reserved1", reserved1);
        fun("reserved2", reserved2);
    }

    friend bool operator==(const ::ara::ifc::LineInfo& lhs, const ::ara::ifc::LineInfo& rhs) noexcept
    {
        return (lhs.lineId == rhs.lineId) && (fabs(static_cast<double>(lhs.dy - rhs.dy)) < DBL_EPSILON) && (lhs.type == rhs.type) && (fabs(static_cast<double>(lhs.curvChange - rhs.curvChange)) < DBL_EPSILON) && (lhs.colorClass == rhs.colorClass) && (fabs(static_cast<double>(lhs.curv - rhs.curv)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.lineWidth - rhs.lineWidth)) < DBL_EPSILON) && (lhs.measureType == rhs.measureType) && (fabs(static_cast<double>(lhs.typeConf - rhs.typeConf)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.existProb - rhs.existProb)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.dxStart - rhs.dxStart)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.dxEnd - rhs.dxEnd)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.headingAngle - rhs.headingAngle)) < DBL_EPSILON) && (lhs.reserved1 == rhs.reserved1) && (lhs.reserved2 == rhs.reserved2);
    }
};
} // namespace ifc
} // namespace ara


#endif // ARA_IFC_IMPL_TYPE_LINEINFO_H
