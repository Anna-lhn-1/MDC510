/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef MDC_COMMONDISTANCES_DISTANCESSERVICEINTERFACE_COMMON_H
#define MDC_COMMONDISTANCES_DISTANCESSERVICEINTERFACE_COMMON_H

#include "ara/com/types.h"
#include "ara/com/init_config.h"
#include "mdc/commondistances/impl_type_distancesdatatype.h"
#include <cfloat>
#include <cmath>

namespace mdc {
namespace commondistances {

class DistancesServiceInterface {
public:
    constexpr DistancesServiceInterface() = default;
    constexpr static ara::com::ServiceIdentifierType ServiceIdentifier = ara::com::ServiceIdentifierType("/HuaweiMDC/PlatformServiceInterface/CommonDistancesServiceInterface/DistancesServiceInterface");
    constexpr static ara::com::ServiceVersionType ServiceVersion = ara::com::ServiceVersionType("1.1");
};
} // namespace commondistances
} // namespace mdc

#endif // MDC_COMMONDISTANCES_DISTANCESSERVICEINTERFACE_COMMON_H
