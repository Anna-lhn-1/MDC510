/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_RADAR_IMPL_TYPE_GUARDNAILINFO_H
#define ARA_RADAR_IMPL_TYPE_GUARDNAILINFO_H

#include <cfloat>
#include <cmath>
#include "impl_type_float.h"

namespace ara {
namespace radar {
struct GuardnailInfo {
    ::Float confidence{ 0.0F };
    ::Float dxStart{ 0.0F };
    ::Float dxEnd{ 0.0F };
    ::Float guardnailC0{ 0.0F };
    ::Float guardnailC1{ 0.0F };
    ::Float guardnailC2{ 0.0F };
    ::Float guardnailC3{ 0.0F };
    ::Float reserved1{ 0.0F };
    ::Float reserved2{ 0.0F };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(confidence);
        fun(dxStart);
        fun(dxEnd);
        fun(guardnailC0);
        fun(guardnailC1);
        fun(guardnailC2);
        fun(guardnailC3);
        fun(reserved1);
        fun(reserved2);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(confidence);
        fun(dxStart);
        fun(dxEnd);
        fun(guardnailC0);
        fun(guardnailC1);
        fun(guardnailC2);
        fun(guardnailC3);
        fun(reserved1);
        fun(reserved2);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("confidence", confidence);
        fun("dxStart", dxStart);
        fun("dxEnd", dxEnd);
        fun("guardnailC0", guardnailC0);
        fun("guardnailC1", guardnailC1);
        fun("guardnailC2", guardnailC2);
        fun("guardnailC3", guardnailC3);
        fun("reserved1", reserved1);
        fun("reserved2", reserved2);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("confidence", confidence);
        fun("dxStart", dxStart);
        fun("dxEnd", dxEnd);
        fun("guardnailC0", guardnailC0);
        fun("guardnailC1", guardnailC1);
        fun("guardnailC2", guardnailC2);
        fun("guardnailC3", guardnailC3);
        fun("reserved1", reserved1);
        fun("reserved2", reserved2);
    }

    friend bool operator==(const ::ara::radar::GuardnailInfo& lhs, const ::ara::radar::GuardnailInfo& rhs) noexcept
    {
        return (fabs(static_cast<double>(lhs.confidence - rhs.confidence)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.dxStart - rhs.dxStart)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.dxEnd - rhs.dxEnd)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.guardnailC0 - rhs.guardnailC0)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.guardnailC1 - rhs.guardnailC1)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.guardnailC2 - rhs.guardnailC2)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.guardnailC3 - rhs.guardnailC3)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.reserved1 - rhs.reserved1)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.reserved2 - rhs.reserved2)) < DBL_EPSILON);
    }
};
} // namespace radar
} // namespace ara


#endif // ARA_RADAR_IMPL_TYPE_GUARDNAILINFO_H
