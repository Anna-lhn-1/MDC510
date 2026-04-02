/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef MDC_COMMONPARKSLOTS_PARKSLOTSSERVICEINTERFACE_COMMON_H
#define MDC_COMMONPARKSLOTS_PARKSLOTSSERVICEINTERFACE_COMMON_H

#include "ara/com/types.h"
#include "ara/com/init_config.h"
#include "mdc/commonparkslots/impl_type_parkslotsdatatype.h"
#include <cfloat>
#include <cmath>

namespace mdc {
namespace commonparkslots {

class ParkSlotsServiceInterface {
public:
    constexpr ParkSlotsServiceInterface() = default;
    constexpr static ara::com::ServiceIdentifierType ServiceIdentifier = ara::com::ServiceIdentifierType("/HuaweiMDC/PlatformServiceInterface/CommonParkSlotsServiceInterface/ParkSlotsServiceInterface");
    constexpr static ara::com::ServiceVersionType ServiceVersion = ara::com::ServiceVersionType("1.1");
};
} // namespace commonparkslots
} // namespace mdc

#endif // MDC_COMMONPARKSLOTS_PARKSLOTSSERVICEINTERFACE_COMMON_H
