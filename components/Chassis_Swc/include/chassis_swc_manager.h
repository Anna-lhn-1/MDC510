/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * Description: MDC平台AP标准框架
 */
#ifndef ARA_CHASSIS_SWC_CHASSIS_SWC_MANAGER_H
#define ARA_CHASSIS_SWC_CHASSIS_SWC_MANAGER_H

#include "mdc/mdc_adaptive_application.h"
#include "ara/core/string.h"
#include "mdc/sample.h"
namespace mdc {
namespace chassis_swc {
class ChassisSwcManager : public MdcAdaptiveApplication {
public:
    /* 若需传入参数，请手动添加 */
    ChassisSwcManager() = default;
    virtual ~ChassisSwcManager() = default;

protected:
    virtual bool OnInitialize() override;
    virtual void Run() override;
    virtual void OnTerminate() override;
private:
    std::unique_ptr<mdc::Sample> samplePtr_;
};
} /* namespace chassis_swc */
} /* namespace mdc */
#endif /* ARA_CHASSIS_SWC_CHASSIS_SWC_MANAGER_H */