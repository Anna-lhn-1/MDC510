/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_RTRACK_IMPL_TYPE_RADARTRACKARRAY_H
#define ARA_RTRACK_IMPL_TYPE_RADARTRACKARRAY_H

#include "ara/radar/impl_type_header.h"
#include "ara/radar/impl_type_version.h"
#include "impl_type_uint8.h"
#include "ara/radar/impl_type_radarstate.h"
#include "impl_type_tracklist.h"
#include "ara/radar/impl_type_guardnailinfo.h"
#include "ara/radar/impl_type_timestampinfo.h"

namespace ara {
namespace rtrack {
struct RadarTrackArray {
    ::ara::radar::Header header;
    ::ara::radar::Version version;
    ::UInt8 sensorId{ 0U };
    ::ara::radar::RadarState radarState;
    ::TrackList trackList;
    ::ara::radar::GuardnailInfo guardnailInfo;
    ::ara::radar::TimeStampInfo timeStampInfo;

    static bool IsPlane()
    {
        return false;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(header);
        fun(version);
        fun(sensorId);
        fun(radarState);
        fun(trackList);
        fun(guardnailInfo);
        fun(timeStampInfo);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(header);
        fun(version);
        fun(sensorId);
        fun(radarState);
        fun(trackList);
        fun(guardnailInfo);
        fun(timeStampInfo);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("header", header);
        fun("version", version);
        fun("sensorId", sensorId);
        fun("radarState", radarState);
        fun("trackList", trackList);
        fun("guardnailInfo", guardnailInfo);
        fun("timeStampInfo", timeStampInfo);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("header", header);
        fun("version", version);
        fun("sensorId", sensorId);
        fun("radarState", radarState);
        fun("trackList", trackList);
        fun("guardnailInfo", guardnailInfo);
        fun("timeStampInfo", timeStampInfo);
    }

    friend bool operator==(const ::ara::rtrack::RadarTrackArray& lhs, const ::ara::rtrack::RadarTrackArray& rhs) noexcept
    {
        return (lhs.header == rhs.header) && (lhs.version == rhs.version) && (lhs.sensorId == rhs.sensorId) && (lhs.radarState == rhs.radarState) && (lhs.trackList == rhs.trackList) && (lhs.guardnailInfo == rhs.guardnailInfo) && (lhs.timeStampInfo == rhs.timeStampInfo);
    }
};
} // namespace rtrack
} // namespace ara


#endif // ARA_RTRACK_IMPL_TYPE_RADARTRACKARRAY_H
