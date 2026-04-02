/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_INS_IMPL_TYPE_INSINFO_H
#define ARA_INS_IMPL_TYPE_INSINFO_H

#include <cfloat>
#include <cmath>
#include "ara/gnss/impl_type_header.h"
#include "impl_type_double.h"
#include "ara/gnss/impl_type_geometrypoit.h"
#include "impl_type_int32.h"
#include "impl_type_uint8.h"
#include "impl_type_uint16.h"
#include "impl_type_float.h"
#include "impl_type_uint32.h"

namespace ara {
namespace ins {
struct InsInfo {
    ::ara::gnss::Header header;
    ::Double longitude{ 0.0 };
    ::Double latitude{ 0.0 };
    ::Double elevation{ 0.0 };
    ::ara::gnss::GeometryPoit utmPosition;
    ::Int32 utmZoneNum{ 0 };
    ::UInt8 utmZoneChar{ 0U };
    ::ara::gnss::GeometryPoit attitude;
    ::ara::gnss::GeometryPoit linearVelocity;
    ::ara::gnss::GeometryPoit sdPosition;
    ::ara::gnss::GeometryPoit sdVelocity;
    ::ara::gnss::GeometryPoit sdAttitude;
    ::Double cep68{ 0.0 };
    ::Double cep95{ 0.0 };
    ::Double second{ 0.0 };
    ::Int32 satUseNum{ 0 };
    ::Int32 satInViewNum{ 0 };
    ::UInt16 solutionStatus{ 0U };
    ::UInt16 positionType{ 0U };
    ::Float pDop{ 0.0F };
    ::Float hDop{ 0.0F };
    ::Float vDop{ 0.0F };
    ::ara::gnss::GeometryPoit attitudeDual;
    ::ara::gnss::GeometryPoit sdAngleDual;
    ::Double baseLineLengthDual{ 0.0 };
    ::Int32 solutionStatusDual{ 0 };
    ::Int32 positionTypeDual{ 0 };
    ::Int32 solutionSourceDual{ 0 };
    ::UInt32 aoc{ 0U };
    ::UInt32 rtkBaseline{ 0U };
    ::ara::gnss::GeometryPoit angularVelocity;
    ::ara::gnss::GeometryPoit acceleration;

    static bool IsPlane()
    {
        return false;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(header);
        fun(longitude);
        fun(latitude);
        fun(elevation);
        fun(utmPosition);
        fun(utmZoneNum);
        fun(utmZoneChar);
        fun(attitude);
        fun(linearVelocity);
        fun(sdPosition);
        fun(sdVelocity);
        fun(sdAttitude);
        fun(cep68);
        fun(cep95);
        fun(second);
        fun(satUseNum);
        fun(satInViewNum);
        fun(solutionStatus);
        fun(positionType);
        fun(pDop);
        fun(hDop);
        fun(vDop);
        fun(attitudeDual);
        fun(sdAngleDual);
        fun(baseLineLengthDual);
        fun(solutionStatusDual);
        fun(positionTypeDual);
        fun(solutionSourceDual);
        fun(aoc);
        fun(rtkBaseline);
        fun(angularVelocity);
        fun(acceleration);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(header);
        fun(longitude);
        fun(latitude);
        fun(elevation);
        fun(utmPosition);
        fun(utmZoneNum);
        fun(utmZoneChar);
        fun(attitude);
        fun(linearVelocity);
        fun(sdPosition);
        fun(sdVelocity);
        fun(sdAttitude);
        fun(cep68);
        fun(cep95);
        fun(second);
        fun(satUseNum);
        fun(satInViewNum);
        fun(solutionStatus);
        fun(positionType);
        fun(pDop);
        fun(hDop);
        fun(vDop);
        fun(attitudeDual);
        fun(sdAngleDual);
        fun(baseLineLengthDual);
        fun(solutionStatusDual);
        fun(positionTypeDual);
        fun(solutionSourceDual);
        fun(aoc);
        fun(rtkBaseline);
        fun(angularVelocity);
        fun(acceleration);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("header", header);
        fun("longitude", longitude);
        fun("latitude", latitude);
        fun("elevation", elevation);
        fun("utmPosition", utmPosition);
        fun("utmZoneNum", utmZoneNum);
        fun("utmZoneChar", utmZoneChar);
        fun("attitude", attitude);
        fun("linearVelocity", linearVelocity);
        fun("sdPosition", sdPosition);
        fun("sdVelocity", sdVelocity);
        fun("sdAttitude", sdAttitude);
        fun("cep68", cep68);
        fun("cep95", cep95);
        fun("second", second);
        fun("satUseNum", satUseNum);
        fun("satInViewNum", satInViewNum);
        fun("solutionStatus", solutionStatus);
        fun("positionType", positionType);
        fun("pDop", pDop);
        fun("hDop", hDop);
        fun("vDop", vDop);
        fun("attitudeDual", attitudeDual);
        fun("sdAngleDual", sdAngleDual);
        fun("baseLineLengthDual", baseLineLengthDual);
        fun("solutionStatusDual", solutionStatusDual);
        fun("positionTypeDual", positionTypeDual);
        fun("solutionSourceDual", solutionSourceDual);
        fun("aoc", aoc);
        fun("rtkBaseline", rtkBaseline);
        fun("angularVelocity", angularVelocity);
        fun("acceleration", acceleration);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("header", header);
        fun("longitude", longitude);
        fun("latitude", latitude);
        fun("elevation", elevation);
        fun("utmPosition", utmPosition);
        fun("utmZoneNum", utmZoneNum);
        fun("utmZoneChar", utmZoneChar);
        fun("attitude", attitude);
        fun("linearVelocity", linearVelocity);
        fun("sdPosition", sdPosition);
        fun("sdVelocity", sdVelocity);
        fun("sdAttitude", sdAttitude);
        fun("cep68", cep68);
        fun("cep95", cep95);
        fun("second", second);
        fun("satUseNum", satUseNum);
        fun("satInViewNum", satInViewNum);
        fun("solutionStatus", solutionStatus);
        fun("positionType", positionType);
        fun("pDop", pDop);
        fun("hDop", hDop);
        fun("vDop", vDop);
        fun("attitudeDual", attitudeDual);
        fun("sdAngleDual", sdAngleDual);
        fun("baseLineLengthDual", baseLineLengthDual);
        fun("solutionStatusDual", solutionStatusDual);
        fun("positionTypeDual", positionTypeDual);
        fun("solutionSourceDual", solutionSourceDual);
        fun("aoc", aoc);
        fun("rtkBaseline", rtkBaseline);
        fun("angularVelocity", angularVelocity);
        fun("acceleration", acceleration);
    }

    friend bool operator==(const ::ara::ins::InsInfo& lhs, const ::ara::ins::InsInfo& rhs) noexcept
    {
        return (lhs.header == rhs.header) && (fabs(static_cast<double>(lhs.longitude - rhs.longitude)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.latitude - rhs.latitude)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.elevation - rhs.elevation)) < DBL_EPSILON) && (lhs.utmPosition == rhs.utmPosition) && (lhs.utmZoneNum == rhs.utmZoneNum) && (lhs.utmZoneChar == rhs.utmZoneChar) && (lhs.attitude == rhs.attitude) && (lhs.linearVelocity == rhs.linearVelocity) && (lhs.sdPosition == rhs.sdPosition) && (lhs.sdVelocity == rhs.sdVelocity) && (lhs.sdAttitude == rhs.sdAttitude) && (fabs(static_cast<double>(lhs.cep68 - rhs.cep68)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.cep95 - rhs.cep95)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.second - rhs.second)) < DBL_EPSILON) && (lhs.satUseNum == rhs.satUseNum) && (lhs.satInViewNum == rhs.satInViewNum) && (lhs.solutionStatus == rhs.solutionStatus) && (lhs.positionType == rhs.positionType) && (fabs(static_cast<double>(lhs.pDop - rhs.pDop)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.hDop - rhs.hDop)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.vDop - rhs.vDop)) < DBL_EPSILON) && (lhs.attitudeDual == rhs.attitudeDual) && (lhs.sdAngleDual == rhs.sdAngleDual) && (fabs(static_cast<double>(lhs.baseLineLengthDual - rhs.baseLineLengthDual)) < DBL_EPSILON) && (lhs.solutionStatusDual == rhs.solutionStatusDual) && (lhs.positionTypeDual == rhs.positionTypeDual) && (lhs.solutionSourceDual == rhs.solutionSourceDual) && (lhs.aoc == rhs.aoc) && (lhs.rtkBaseline == rhs.rtkBaseline) && (lhs.angularVelocity == rhs.angularVelocity) && (lhs.acceleration == rhs.acceleration);
    }
};
} // namespace ins
} // namespace ara


#endif // ARA_INS_IMPL_TYPE_INSINFO_H
