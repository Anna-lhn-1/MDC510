/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef IMPL_TYPE_TYRESTATUS_H
#define IMPL_TYPE_TYRESTATUS_H

#include <cfloat>
#include <cmath>
#include "impl_type_float.h"
#include "impl_type_bodyreportuint8withvalid.h"

struct TyreStatus {
    ::Float tyrePressureValue{ 0.0F };
    ::BodyReportUint8WithValid tyrePressureLeakageStatus;
    ::BodyReportUint8WithValid tyrePressureTirePStatus;

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(tyrePressureValue);
        fun(tyrePressureLeakageStatus);
        fun(tyrePressureTirePStatus);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(tyrePressureValue);
        fun(tyrePressureLeakageStatus);
        fun(tyrePressureTirePStatus);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("tyrePressureValue", tyrePressureValue);
        fun("tyrePressureLeakageStatus", tyrePressureLeakageStatus);
        fun("tyrePressureTirePStatus", tyrePressureTirePStatus);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("tyrePressureValue", tyrePressureValue);
        fun("tyrePressureLeakageStatus", tyrePressureLeakageStatus);
        fun("tyrePressureTirePStatus", tyrePressureTirePStatus);
    }

    friend bool operator==(const ::TyreStatus& lhs, const ::TyreStatus& rhs) noexcept
    {
        return (fabs(static_cast<double>(lhs.tyrePressureValue - rhs.tyrePressureValue)) < DBL_EPSILON) && (lhs.tyrePressureLeakageStatus == rhs.tyrePressureLeakageStatus) && (lhs.tyrePressureTirePStatus == rhs.tyrePressureTirePStatus);
    }
};


#endif // IMPL_TYPE_TYRESTATUS_H
