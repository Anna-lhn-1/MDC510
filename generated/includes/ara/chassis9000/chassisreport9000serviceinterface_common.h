/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CHASSIS9000_CHASSISREPORT9000SERVICEINTERFACE_COMMON_H
#define ARA_CHASSIS9000_CHASSISREPORT9000SERVICEINTERFACE_COMMON_H

#include "ara/com/types.h"
#include "ara/com/init_config.h"
#include "ara/chassis9000/impl_type_chassisreport9000msg.h"
#include <cfloat>
#include <cmath>

namespace ara {
namespace chassis9000 {

class ChassisReport9000ServiceInterface {
public:
    constexpr ChassisReport9000ServiceInterface() = default;
    constexpr static ara::com::ServiceIdentifierType ServiceIdentifier = ara::com::ServiceIdentifierType("/HuaweiMDC/PlatformServiceInterface/Chassis9000ServiceInterface/ChassisReport9000ServiceInterface");
    constexpr static ara::com::ServiceVersionType ServiceVersion = ara::com::ServiceVersionType("1.1");
};
} // namespace chassis9000
} // namespace ara

#endif // ARA_CHASSIS9000_CHASSISREPORT9000SERVICEINTERFACE_COMMON_H
