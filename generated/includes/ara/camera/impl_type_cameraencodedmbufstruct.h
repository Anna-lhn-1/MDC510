/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CAMERA_IMPL_TYPE_CAMERAENCODEDMBUFSTRUCT_H
#define ARA_CAMERA_IMPL_TYPE_CAMERAENCODEDMBUFSTRUCT_H

#include "impl_type_uint32.h"
#include "impl_type_string.h"
#include "impl_type_rawbuffer.h"
#include "ara/camera/impl_type_cameraheadermbufstruct.h"

namespace ara {
namespace camera {
struct CameraEncodedMbufStruct {
    ::UInt32 DataSize{ 0U };
    ::UInt32 SendTimeHigh{ 0U };
    ::UInt32 SendTimeLow{ 0U };
    ::UInt32 FrameType{ 0U };
    ::String VideoFormat;
    ::rawBuffer *RawData{ nullptr };
    ::ara::camera::CameraHeaderMbufStruct CameraHeader;

    static bool IsPlane()
    {
        return false;
    }

    ::rawBuffer* GetMbufPtr() const
    {
        return RawData;
    }

    void SetMbufPtr(::rawBuffer *p)
    {
        RawData = p;
    }

    using IsDpRawDataTag = void;
    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(DataSize);
        fun(SendTimeHigh);
        fun(SendTimeLow);
        fun(FrameType);
        fun(VideoFormat);
        fun(CameraHeader);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(DataSize);
        fun(SendTimeHigh);
        fun(SendTimeLow);
        fun(FrameType);
        fun(VideoFormat);
        fun(CameraHeader);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("DataSize", DataSize);
        fun("SendTimeHigh", SendTimeHigh);
        fun("SendTimeLow", SendTimeLow);
        fun("FrameType", FrameType);
        fun("VideoFormat", VideoFormat);
        fun("CameraHeader", CameraHeader);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("DataSize", DataSize);
        fun("SendTimeHigh", SendTimeHigh);
        fun("SendTimeLow", SendTimeLow);
        fun("FrameType", FrameType);
        fun("VideoFormat", VideoFormat);
        fun("CameraHeader", CameraHeader);
    }

    friend bool operator==(const ::ara::camera::CameraEncodedMbufStruct& lhs, const ::ara::camera::CameraEncodedMbufStruct& rhs) noexcept
    {
        return (lhs.DataSize == rhs.DataSize) && (lhs.SendTimeHigh == rhs.SendTimeHigh) && (lhs.SendTimeLow == rhs.SendTimeLow) && (lhs.FrameType == rhs.FrameType) && (lhs.VideoFormat == rhs.VideoFormat) && (lhs.RawData == rhs.RawData) && (lhs.CameraHeader == rhs.CameraHeader);
    }
};
} // namespace camera
} // namespace ara


#endif // ARA_CAMERA_IMPL_TYPE_CAMERAENCODEDMBUFSTRUCT_H
