/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_RTRACK_IMPL_TYPE_RADARTRACK_H
#define ARA_RTRACK_IMPL_TYPE_RADARTRACK_H

#include <cfloat>
#include <cmath>
#include "impl_type_uint8.h"
#include "impl_type_float.h"

namespace ara {
namespace rtrack {
struct RadarTrack {
    ::UInt8 id{ 0U };
    ::UInt8 idState{ 0U };
    ::Float lifetime{ 0.0F };
    ::Float x{ 0.0F };
    ::Float y{ 0.0F };
    ::Float z{ 0.0F };
    ::Float vx{ 0.0F };
    ::Float vy{ 0.0F };
    ::Float ax{ 0.0F };
    ::Float ay{ 0.0F };
    ::Float rcs{ 0.0F };
    ::Float snr{ 0.0F };
    ::Float xRms{ 0.0F };
    ::Float yRms{ 0.0F };
    ::Float zRms{ 0.0F };
    ::Float vxRms{ 0.0F };
    ::Float vyRms{ 0.0F };
    ::Float axRms{ 0.0F };
    ::Float ayRms{ 0.0F };
    ::Float orientation{ 0.0F };
    ::Float orientRms{ 0.0F };
    ::Float yawRate{ 0.0F };
    ::Float heading{ 0.0F };
    ::Float length{ 0.0F };
    ::Float width{ 0.0F };
    ::Float height{ 0.0F };
    ::UInt8 fusionSig{ 0U };
    ::UInt8 fusionCamID{ 0U };
    ::Float yawRateRms{ 0.0F };
    ::Float lengthRms{ 0.0F };
    ::Float widthRms{ 0.0F };
    ::Float heightRms{ 0.0F };
    ::Float xQuality{ 0.0F };
    ::Float yQuality{ 0.0F };
    ::Float zQuality{ 0.0F };
    ::Float vxQuality{ 0.0F };
    ::Float vyQuality{ 0.0F };
    ::Float axQuality{ 0.0F };
    ::Float ayQuality{ 0.0F };
    ::Float orientationQuality{ 0.0F };
    ::Float yawRateQuality{ 0.0F };
    ::Float lengthQuality{ 0.0F };
    ::Float widthQuality{ 0.0F };
    ::Float heightQuality{ 0.0F };
    ::Float underpassProbability{ 0.0F };
    ::Float overpassProbability{ 0.0F };
    ::UInt8 existProbability{ 0U };
    ::UInt8 movProperty{ 0U };
    ::UInt8 trackState{ 0U };
    ::UInt8 trackType{ 0U };
    ::UInt8 referencePoint{ 0U };
    ::UInt8 motionDirection{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(id);
        fun(idState);
        fun(lifetime);
        fun(x);
        fun(y);
        fun(z);
        fun(vx);
        fun(vy);
        fun(ax);
        fun(ay);
        fun(rcs);
        fun(snr);
        fun(xRms);
        fun(yRms);
        fun(zRms);
        fun(vxRms);
        fun(vyRms);
        fun(axRms);
        fun(ayRms);
        fun(orientation);
        fun(orientRms);
        fun(yawRate);
        fun(heading);
        fun(length);
        fun(width);
        fun(height);
        fun(fusionSig);
        fun(fusionCamID);
        fun(yawRateRms);
        fun(lengthRms);
        fun(widthRms);
        fun(heightRms);
        fun(xQuality);
        fun(yQuality);
        fun(zQuality);
        fun(vxQuality);
        fun(vyQuality);
        fun(axQuality);
        fun(ayQuality);
        fun(orientationQuality);
        fun(yawRateQuality);
        fun(lengthQuality);
        fun(widthQuality);
        fun(heightQuality);
        fun(underpassProbability);
        fun(overpassProbability);
        fun(existProbability);
        fun(movProperty);
        fun(trackState);
        fun(trackType);
        fun(referencePoint);
        fun(motionDirection);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(id);
        fun(idState);
        fun(lifetime);
        fun(x);
        fun(y);
        fun(z);
        fun(vx);
        fun(vy);
        fun(ax);
        fun(ay);
        fun(rcs);
        fun(snr);
        fun(xRms);
        fun(yRms);
        fun(zRms);
        fun(vxRms);
        fun(vyRms);
        fun(axRms);
        fun(ayRms);
        fun(orientation);
        fun(orientRms);
        fun(yawRate);
        fun(heading);
        fun(length);
        fun(width);
        fun(height);
        fun(fusionSig);
        fun(fusionCamID);
        fun(yawRateRms);
        fun(lengthRms);
        fun(widthRms);
        fun(heightRms);
        fun(xQuality);
        fun(yQuality);
        fun(zQuality);
        fun(vxQuality);
        fun(vyQuality);
        fun(axQuality);
        fun(ayQuality);
        fun(orientationQuality);
        fun(yawRateQuality);
        fun(lengthQuality);
        fun(widthQuality);
        fun(heightQuality);
        fun(underpassProbability);
        fun(overpassProbability);
        fun(existProbability);
        fun(movProperty);
        fun(trackState);
        fun(trackType);
        fun(referencePoint);
        fun(motionDirection);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("id", id);
        fun("idState", idState);
        fun("lifetime", lifetime);
        fun("x", x);
        fun("y", y);
        fun("z", z);
        fun("vx", vx);
        fun("vy", vy);
        fun("ax", ax);
        fun("ay", ay);
        fun("rcs", rcs);
        fun("snr", snr);
        fun("xRms", xRms);
        fun("yRms", yRms);
        fun("zRms", zRms);
        fun("vxRms", vxRms);
        fun("vyRms", vyRms);
        fun("axRms", axRms);
        fun("ayRms", ayRms);
        fun("orientation", orientation);
        fun("orientRms", orientRms);
        fun("yawRate", yawRate);
        fun("heading", heading);
        fun("length", length);
        fun("width", width);
        fun("height", height);
        fun("fusionSig", fusionSig);
        fun("fusionCamID", fusionCamID);
        fun("yawRateRms", yawRateRms);
        fun("lengthRms", lengthRms);
        fun("widthRms", widthRms);
        fun("heightRms", heightRms);
        fun("xQuality", xQuality);
        fun("yQuality", yQuality);
        fun("zQuality", zQuality);
        fun("vxQuality", vxQuality);
        fun("vyQuality", vyQuality);
        fun("axQuality", axQuality);
        fun("ayQuality", ayQuality);
        fun("orientationQuality", orientationQuality);
        fun("yawRateQuality", yawRateQuality);
        fun("lengthQuality", lengthQuality);
        fun("widthQuality", widthQuality);
        fun("heightQuality", heightQuality);
        fun("underpassProbability", underpassProbability);
        fun("overpassProbability", overpassProbability);
        fun("existProbability", existProbability);
        fun("movProperty", movProperty);
        fun("trackState", trackState);
        fun("trackType", trackType);
        fun("referencePoint", referencePoint);
        fun("motionDirection", motionDirection);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("id", id);
        fun("idState", idState);
        fun("lifetime", lifetime);
        fun("x", x);
        fun("y", y);
        fun("z", z);
        fun("vx", vx);
        fun("vy", vy);
        fun("ax", ax);
        fun("ay", ay);
        fun("rcs", rcs);
        fun("snr", snr);
        fun("xRms", xRms);
        fun("yRms", yRms);
        fun("zRms", zRms);
        fun("vxRms", vxRms);
        fun("vyRms", vyRms);
        fun("axRms", axRms);
        fun("ayRms", ayRms);
        fun("orientation", orientation);
        fun("orientRms", orientRms);
        fun("yawRate", yawRate);
        fun("heading", heading);
        fun("length", length);
        fun("width", width);
        fun("height", height);
        fun("fusionSig", fusionSig);
        fun("fusionCamID", fusionCamID);
        fun("yawRateRms", yawRateRms);
        fun("lengthRms", lengthRms);
        fun("widthRms", widthRms);
        fun("heightRms", heightRms);
        fun("xQuality", xQuality);
        fun("yQuality", yQuality);
        fun("zQuality", zQuality);
        fun("vxQuality", vxQuality);
        fun("vyQuality", vyQuality);
        fun("axQuality", axQuality);
        fun("ayQuality", ayQuality);
        fun("orientationQuality", orientationQuality);
        fun("yawRateQuality", yawRateQuality);
        fun("lengthQuality", lengthQuality);
        fun("widthQuality", widthQuality);
        fun("heightQuality", heightQuality);
        fun("underpassProbability", underpassProbability);
        fun("overpassProbability", overpassProbability);
        fun("existProbability", existProbability);
        fun("movProperty", movProperty);
        fun("trackState", trackState);
        fun("trackType", trackType);
        fun("referencePoint", referencePoint);
        fun("motionDirection", motionDirection);
    }

    friend bool operator==(const ::ara::rtrack::RadarTrack& lhs, const ::ara::rtrack::RadarTrack& rhs) noexcept
    {
        return (lhs.id == rhs.id) && (lhs.idState == rhs.idState) && (fabs(static_cast<double>(lhs.lifetime - rhs.lifetime)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.x - rhs.x)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.y - rhs.y)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.z - rhs.z)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.vx - rhs.vx)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.vy - rhs.vy)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.ax - rhs.ax)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.ay - rhs.ay)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.rcs - rhs.rcs)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.snr - rhs.snr)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.xRms - rhs.xRms)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.yRms - rhs.yRms)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.zRms - rhs.zRms)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.vxRms - rhs.vxRms)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.vyRms - rhs.vyRms)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.axRms - rhs.axRms)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.ayRms - rhs.ayRms)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.orientation - rhs.orientation)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.orientRms - rhs.orientRms)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.yawRate - rhs.yawRate)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.heading - rhs.heading)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.length - rhs.length)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.width - rhs.width)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.height - rhs.height)) < DBL_EPSILON) && (lhs.fusionSig == rhs.fusionSig) && (lhs.fusionCamID == rhs.fusionCamID) && (fabs(static_cast<double>(lhs.yawRateRms - rhs.yawRateRms)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.lengthRms - rhs.lengthRms)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.widthRms - rhs.widthRms)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.heightRms - rhs.heightRms)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.xQuality - rhs.xQuality)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.yQuality - rhs.yQuality)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.zQuality - rhs.zQuality)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.vxQuality - rhs.vxQuality)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.vyQuality - rhs.vyQuality)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.axQuality - rhs.axQuality)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.ayQuality - rhs.ayQuality)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.orientationQuality - rhs.orientationQuality)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.yawRateQuality - rhs.yawRateQuality)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.lengthQuality - rhs.lengthQuality)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.widthQuality - rhs.widthQuality)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.heightQuality - rhs.heightQuality)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.underpassProbability - rhs.underpassProbability)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.overpassProbability - rhs.overpassProbability)) < DBL_EPSILON) && (lhs.existProbability == rhs.existProbability) && (lhs.movProperty == rhs.movProperty) && (lhs.trackState == rhs.trackState) && (lhs.trackType == rhs.trackType) && (lhs.referencePoint == rhs.referencePoint) && (lhs.motionDirection == rhs.motionDirection);
    }
};
} // namespace rtrack
} // namespace ara


#endif // ARA_RTRACK_IMPL_TYPE_RADARTRACK_H
