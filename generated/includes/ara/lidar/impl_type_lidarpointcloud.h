/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_LIDAR_IMPL_TYPE_LIDARPOINTCLOUD_H
#define ARA_LIDAR_IMPL_TYPE_LIDARPOINTCLOUD_H

#include "ara/lidar/impl_type_header.h"
#include "impl_type_uint32.h"
#include "ara/lidar/impl_type_lidarpointfield.h"

namespace ara {
namespace lidar {
struct LidarPointCloud {
    ::ara::lidar::Header header;
    ::UInt32 isBigEndian{ 0U };
    ::UInt32 height{ 0U };
    ::UInt32 width{ 0U };
    ::UInt32 pointStep{ 0U };
    ::UInt32 rowStep{ 0U };
    ::UInt32 isDense{ 0U };
    ::ara::lidar::LidarPointField data;

    static bool IsPlane()
    {
        return false;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(header);
        fun(isBigEndian);
        fun(height);
        fun(width);
        fun(pointStep);
        fun(rowStep);
        fun(isDense);
        fun(data);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(header);
        fun(isBigEndian);
        fun(height);
        fun(width);
        fun(pointStep);
        fun(rowStep);
        fun(isDense);
        fun(data);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("header", header);
        fun("isBigEndian", isBigEndian);
        fun("height", height);
        fun("width", width);
        fun("pointStep", pointStep);
        fun("rowStep", rowStep);
        fun("isDense", isDense);
        fun("data", data);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("header", header);
        fun("isBigEndian", isBigEndian);
        fun("height", height);
        fun("width", width);
        fun("pointStep", pointStep);
        fun("rowStep", rowStep);
        fun("isDense", isDense);
        fun("data", data);
    }

    friend bool operator==(const ::ara::lidar::LidarPointCloud& lhs, const ::ara::lidar::LidarPointCloud& rhs) noexcept
    {
        return (lhs.header == rhs.header) && (lhs.isBigEndian == rhs.isBigEndian) && (lhs.height == rhs.height) && (lhs.width == rhs.width) && (lhs.pointStep == rhs.pointStep) && (lhs.rowStep == rhs.rowStep) && (lhs.isDense == rhs.isDense) && (lhs.data == rhs.data);
    }
};
} // namespace lidar
} // namespace ara


#endif // ARA_LIDAR_IMPL_TYPE_LIDARPOINTCLOUD_H
