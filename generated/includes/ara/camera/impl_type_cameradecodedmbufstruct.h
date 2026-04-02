/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CAMERA_IMPL_TYPE_CAMERADECODEDMBUFSTRUCT_H
#define ARA_CAMERA_IMPL_TYPE_CAMERADECODEDMBUFSTRUCT_H

#include "impl_type_uint32.h"
#include "impl_type_rawbuffer.h"
#include "ara/camera/impl_type_cameraheadermbufstruct.h"

namespace ara {
namespace camera {
struct CameraDecodedMbufStruct {
    ::UInt32 Height{ 0U };
    ::UInt32 Width{ 0U };
    ::UInt32 SendTimeHigh{ 0U };
    ::UInt32 SendTimeLow{ 0U };
    ::UInt32 FrameType{ 0U };
    ::UInt32 DataSize{ 0U };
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
        fun(Height);
        fun(Width);
        fun(SendTimeHigh);
        fun(SendTimeLow);
        fun(FrameType);
        fun(DataSize);
        fun(CameraHeader);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(Height);
        fun(Width);
        fun(SendTimeHigh);
        fun(SendTimeLow);
        fun(FrameType);
        fun(DataSize);
        fun(CameraHeader);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("Height", Height);
        fun("Width", Width);
        fun("SendTimeHigh", SendTimeHigh);
        fun("SendTimeLow", SendTimeLow);
        fun("FrameType", FrameType);
        fun("DataSize", DataSize);
        fun("CameraHeader", CameraHeader);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("Height", Height);
        fun("Width", Width);
        fun("SendTimeHigh", SendTimeHigh);
        fun("SendTimeLow", SendTimeLow);
        fun("FrameType", FrameType);
        fun("DataSize", DataSize);
        fun("CameraHeader", CameraHeader);
    }

    friend bool operator==(const ::ara::camera::CameraDecodedMbufStruct& lhs, const ::ara::camera::CameraDecodedMbufStruct& rhs) noexcept
    {
        return (lhs.Height == rhs.Height) && (lhs.Width == rhs.Width) && (lhs.SendTimeHigh == rhs.SendTimeHigh) && (lhs.SendTimeLow == rhs.SendTimeLow) && (lhs.FrameType == rhs.FrameType) && (lhs.DataSize == rhs.DataSize) && (lhs.RawData == rhs.RawData) && (lhs.CameraHeader == rhs.CameraHeader);
    }
};
} // namespace camera
} // namespace ara


#endif // ARA_CAMERA_IMPL_TYPE_CAMERADECODEDMBUFSTRUCT_H
