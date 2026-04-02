/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_BODY9000_IMPL_TYPE_TYRESTATUS_H
#define ARA_BODY9000_IMPL_TYPE_TYRESTATUS_H

#include <cfloat>
#include <cmath>
#include "impl_type_float.h"
#include "ara/body9000/impl_type_bodyreportuint8withvalid.h"

namespace ara {
namespace body9000 {
struct TyreStatus {
    ::Float tyrePressureValue{ 0.0F };
    ::ara::body9000::BodyReportUint8WithValid tyrePressureLeakageStatus;
    ::ara::body9000::BodyReportUint8WithValid tyrePressureTirePStatus;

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

    friend bool operator==(const ::ara::body9000::TyreStatus& lhs, const ::ara::body9000::TyreStatus& rhs) noexcept
    {
        return (fabs(static_cast<double>(lhs.tyrePressureValue - rhs.tyrePressureValue)) < DBL_EPSILON) && (lhs.tyrePressureLeakageStatus == rhs.tyrePressureLeakageStatus) && (lhs.tyrePressureTirePStatus == rhs.tyrePressureTirePStatus);
    }
};
} // namespace body9000
} // namespace ara


#endif // ARA_BODY9000_IMPL_TYPE_TYRESTATUS_H
