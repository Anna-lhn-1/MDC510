/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef MDC_COMMONOBSTACLES_OBSTACLESSERVICEINTERFACE_COMMON_H
#define MDC_COMMONOBSTACLES_OBSTACLESSERVICEINTERFACE_COMMON_H

#include "ara/com/types.h"
#include "ara/com/init_config.h"
#include "mdc/commonobstacles/impl_type_obstaclesdatatype.h"
#include <cfloat>
#include <cmath>

namespace mdc {
namespace commonobstacles {

class ObstaclesServiceInterface {
public:
    constexpr ObstaclesServiceInterface() = default;
    constexpr static ara::com::ServiceIdentifierType ServiceIdentifier = ara::com::ServiceIdentifierType("/HuaweiMDC/PlatformServiceInterface/CommonObstaclesServiceInterface/ObstaclesServiceInterface");
    constexpr static ara::com::ServiceVersionType ServiceVersion = ara::com::ServiceVersionType("1.1");
};
} // namespace commonobstacles
} // namespace mdc

#endif // MDC_COMMONOBSTACLES_OBSTACLESSERVICEINTERFACE_COMMON_H
