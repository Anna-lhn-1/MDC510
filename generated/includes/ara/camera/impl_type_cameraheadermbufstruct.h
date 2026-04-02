/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CAMERA_IMPL_TYPE_CAMERAHEADERMBUFSTRUCT_H
#define ARA_CAMERA_IMPL_TYPE_CAMERAHEADERMBUFSTRUCT_H

#include "impl_type_uint32.h"
#include "ara/camera/impl_type_cameraheadtimembufstruct.h"
#include "impl_type_string.h"

namespace ara {
namespace camera {
struct CameraHeaderMbufStruct {
    ::UInt32 Seq{ 0U };
    ::ara::camera::CameraHeadTimeMbufStruct Stamp;
    ::String FrameId;

    static bool IsPlane()
    {
        return false;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(Seq);
        fun(Stamp);
        fun(FrameId);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(Seq);
        fun(Stamp);
        fun(FrameId);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("Seq", Seq);
        fun("Stamp", Stamp);
        fun("FrameId", FrameId);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("Seq", Seq);
        fun("Stamp", Stamp);
        fun("FrameId", FrameId);
    }

    friend bool operator==(const ::ara::camera::CameraHeaderMbufStruct& lhs, const ::ara::camera::CameraHeaderMbufStruct& rhs) noexcept
    {
        return (lhs.Seq == rhs.Seq) && (lhs.Stamp == rhs.Stamp) && (lhs.FrameId == rhs.FrameId);
    }
};
} // namespace camera
} // namespace ara


#endif // ARA_CAMERA_IMPL_TYPE_CAMERAHEADERMBUFSTRUCT_H
