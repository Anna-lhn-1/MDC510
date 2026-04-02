/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_RAWLIDAR_LIDARRAWSERVICEINTERFACE_COMMON_H
#define ARA_RAWLIDAR_LIDARRAWSERVICEINTERFACE_COMMON_H

#include "ara/com/types.h"
#include "ara/com/init_config.h"
#include "ara/lidar/impl_type_lidarrawpointcloud.h"
#include <cfloat>
#include <cmath>

namespace ara {
namespace rawlidar {

class LidarRawServiceInterface {
public:
    constexpr LidarRawServiceInterface() = default;
    constexpr static ara::com::ServiceIdentifierType ServiceIdentifier = ara::com::ServiceIdentifierType("/HuaweiMDC/PlatformServiceInterface/LidarRawServiceInterface/LidarRawServiceInterface");
    constexpr static ara::com::ServiceVersionType ServiceVersion = ara::com::ServiceVersionType("1.1");
};
} // namespace rawlidar
} // namespace ara

#endif // ARA_RAWLIDAR_LIDARRAWSERVICEINTERFACE_COMMON_H
