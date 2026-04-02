/* *
 * Class: ChassisReportServiceInterface server declaration
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * */
#ifndef ARA_CHASSIS_CHASSISREPORTSERVICEINTERFACESERVER
#define ARA_CHASSIS_CHASSISREPORTSERVICEINTERFACESERVER
#include <memory>

#include "ara/chassis/impl_type_chassisreportmsg.h"





namespace ara {
namespace chassis {

using mdcEventDataType = ara::chassis::ChassisReportMsg;
using SendMdcEventType = std::shared_ptr<mdcEventDataType>;


class ChassisReportServiceInterfaceServer final {
public:
    ChassisReportServiceInterfaceServer() = delete;

    explicit ChassisReportServiceInterfaceServer(const uint32_t id);

    virtual ~ChassisReportServiceInterfaceServer();

    bool Init();

    void Stop();

    bool IsStop() const;

    uint32_t GetInstanceId() const;

    /* event relative */
    bool SendMdcEventData(const SendMdcEventType& data);
    void ClearMdcEventContainer();
    
    

private:
    class Impl;
    std::unique_ptr<Impl> pImpl_;
};
} /* namespace chassis */
} /* namespace ara */

#endif