/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_RDETECT_IMPL_TYPE_RADARDETECT_H
#define ARA_RDETECT_IMPL_TYPE_RADARDETECT_H

#include <cfloat>
#include <cmath>
#include "impl_type_uint8.h"
#include "impl_type_float.h"

namespace ara {
namespace rdetect {
struct RadarDetect {
    ::UInt8 id{ 0U };
    ::UInt8 idPair{ 0U };
    ::UInt8 coordinate{ 0U };
    ::Float x{ 0.0F };
    ::Float y{ 0.0F };
    ::Float z{ 0.0F };
    ::Float vx{ 0.0F };
    ::Float vy{ 0.0F };
    ::Float rcs{ 0.0F };
    ::Float snr{ 0.0F };
    ::Float xRms{ 0.0F };
    ::Float yRms{ 0.0F };
    ::Float zRms{ 0.0F };
    ::Float vxRms{ 0.0F };
    ::Float vyRms{ 0.0F };
    ::Float xQuality{ 0.0F };
    ::Float yQuality{ 0.0F };
    ::Float zQuality{ 0.0F };
    ::Float vxQuality{ 0.0F };
    ::Float vyQuality{ 0.0F };
    ::UInt8 existProbability{ 0U };
    ::UInt8 falseProbability{ 0U };
    ::UInt8 movProperty{ 0U };
    ::UInt8 invalidState{ 0U };
    ::UInt8 ambiguity{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(id);
        fun(idPair);
        fun(coordinate);
        fun(x);
        fun(y);
        fun(z);
        fun(vx);
        fun(vy);
        fun(rcs);
        fun(snr);
        fun(xRms);
        fun(yRms);
        fun(zRms);
        fun(vxRms);
        fun(vyRms);
        fun(xQuality);
        fun(yQuality);
        fun(zQuality);
        fun(vxQuality);
        fun(vyQuality);
        fun(existProbability);
        fun(falseProbability);
        fun(movProperty);
        fun(invalidState);
        fun(ambiguity);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(id);
        fun(idPair);
        fun(coordinate);
        fun(x);
        fun(y);
        fun(z);
        fun(vx);
        fun(vy);
        fun(rcs);
        fun(snr);
        fun(xRms);
        fun(yRms);
        fun(zRms);
        fun(vxRms);
        fun(vyRms);
        fun(xQuality);
        fun(yQuality);
        fun(zQuality);
        fun(vxQuality);
        fun(vyQuality);
        fun(existProbability);
        fun(falseProbability);
        fun(movProperty);
        fun(invalidState);
        fun(ambiguity);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("id", id);
        fun("idPair", idPair);
        fun("coordinate", coordinate);
        fun("x", x);
        fun("y", y);
        fun("z", z);
        fun("vx", vx);
        fun("vy", vy);
        fun("rcs", rcs);
        fun("snr", snr);
        fun("xRms", xRms);
        fun("yRms", yRms);
        fun("zRms", zRms);
        fun("vxRms", vxRms);
        fun("vyRms", vyRms);
        fun("xQuality", xQuality);
        fun("yQuality", yQuality);
        fun("zQuality", zQuality);
        fun("vxQuality", vxQuality);
        fun("vyQuality", vyQuality);
        fun("existProbability", existProbability);
        fun("falseProbability", falseProbability);
        fun("movProperty", movProperty);
        fun("invalidState", invalidState);
        fun("ambiguity", ambiguity);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("id", id);
        fun("idPair", idPair);
        fun("coordinate", coordinate);
        fun("x", x);
        fun("y", y);
        fun("z", z);
        fun("vx", vx);
        fun("vy", vy);
        fun("rcs", rcs);
        fun("snr", snr);
        fun("xRms", xRms);
        fun("yRms", yRms);
        fun("zRms", zRms);
        fun("vxRms", vxRms);
        fun("vyRms", vyRms);
        fun("xQuality", xQuality);
        fun("yQuality", yQuality);
        fun("zQuality", zQuality);
        fun("vxQuality", vxQuality);
        fun("vyQuality", vyQuality);
        fun("existProbability", existProbability);
        fun("falseProbability", falseProbability);
        fun("movProperty", movProperty);
        fun("invalidState", invalidState);
        fun("ambiguity", ambiguity);
    }

    friend bool operator==(const ::ara::rdetect::RadarDetect& lhs, const ::ara::rdetect::RadarDetect& rhs) noexcept
    {
        return (lhs.id == rhs.id) && (lhs.idPair == rhs.idPair) && (lhs.coordinate == rhs.coordinate) && (fabs(static_cast<double>(lhs.x - rhs.x)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.y - rhs.y)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.z - rhs.z)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.vx - rhs.vx)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.vy - rhs.vy)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.rcs - rhs.rcs)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.snr - rhs.snr)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.xRms - rhs.xRms)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.yRms - rhs.yRms)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.zRms - rhs.zRms)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.vxRms - rhs.vxRms)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.vyRms - rhs.vyRms)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.xQuality - rhs.xQuality)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.yQuality - rhs.yQuality)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.zQuality - rhs.zQuality)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.vxQuality - rhs.vxQuality)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.vyQuality - rhs.vyQuality)) < DBL_EPSILON) && (lhs.existProbability == rhs.existProbability) && (lhs.falseProbability == rhs.falseProbability) && (lhs.movProperty == rhs.movProperty) && (lhs.invalidState == rhs.invalidState) && (lhs.ambiguity == rhs.ambiguity);
    }
};
} // namespace rdetect
} // namespace ara


#endif // ARA_RDETECT_IMPL_TYPE_RADARDETECT_H
