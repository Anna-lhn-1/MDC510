/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_INTFUARTFWD_UARTFWDSERVICEINTERFACE_COMMON_H
#define ARA_INTFUARTFWD_UARTFWDSERVICEINTERFACE_COMMON_H

#include "ara/com/types.h"
#include "ara/com/init_config.h"
#include "ara/intfuartfwd/impl_type_uartbusdatatype.h"
#include <cfloat>
#include <cmath>

namespace ara {
namespace intfuartfwd {

class UartFwdServiceInterface {
public:
    constexpr UartFwdServiceInterface() = default;
    constexpr static ara::com::ServiceIdentifierType ServiceIdentifier = ara::com::ServiceIdentifierType("/HuaweiMDC/PlatformServiceInterface/UartFwdServiceInterface/UartFwdServiceInterface");
    constexpr static ara::com::ServiceVersionType ServiceVersion = ara::com::ServiceVersionType("1.1");
};
} // namespace intfuartfwd
} // namespace ara

#endif // ARA_INTFUARTFWD_UARTFWDSERVICEINTERFACE_COMMON_H
