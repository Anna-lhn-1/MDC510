/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_BODY9000_BODYREPORT9000SERVICEINTERFACE_COMMON_H
#define ARA_BODY9000_BODYREPORT9000SERVICEINTERFACE_COMMON_H

#include "ara/com/types.h"
#include "ara/com/init_config.h"
#include "ara/body9000/impl_type_bodyreport9000msg.h"
#include <cfloat>
#include <cmath>

namespace ara {
namespace body9000 {

class BodyReport9000ServiceInterface {
public:
    constexpr BodyReport9000ServiceInterface() = default;
    constexpr static ara::com::ServiceIdentifierType ServiceIdentifier = ara::com::ServiceIdentifierType("/HuaweiMDC/PlatformServiceInterface/Body9000ServiceInterface/BodyReport9000ServiceInterface");
    constexpr static ara::com::ServiceVersionType ServiceVersion = ara::com::ServiceVersionType("1.1");
};
} // namespace body9000
} // namespace ara

#endif // ARA_BODY9000_BODYREPORT9000SERVICEINTERFACE_COMMON_H
