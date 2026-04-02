/* *
 * Class: ChassisReportServiceInterface client declaration
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * */

#ifndef ARA_CHASSIS_CHASSISREPORTSERVICEINTERFACECLIENT
#define ARA_CHASSIS_CHASSISREPORTSERVICEINTERFACECLIENT

#include <memory>
#include <vector>
#include <atomic>

#include "ara/chassis/impl_type_chassisreportmsg.h"





namespace ara {
namespace chassis {

using mdcEventHandlerType = std::function<void (ara::chassis::ChassisReportMsg)>;
using mdcEventDataType = ara::chassis::ChassisReportMsg;
using RecvMdcEventType = std::shared_ptr<mdcEventDataType>;
class ChassisReportServiceInterfaceClient final {
public:
    ChassisReportServiceInterfaceClient() = delete;
    explicit ChassisReportServiceInterfaceClient(const uint32_t instanceId);
    virtual ~ChassisReportServiceInterfaceClient();
    bool Init();
    void Stop();

    /* event relative */
    void RegisterMdcEventNotifyHandler(const mdcEventHandlerType handler);
    void MdcEventNotify();
    void MdcEventContainerClear();
    bool MdcEventContainerEmpty();
    RecvMdcEventType GetMdcEventOneData(const uint32_t freshDataTime = UINT32_MAX);
    RecvMdcEventType GetMdcEventOneDataBlocking(const uint32_t blockTimeout = UINT32_MAX);
    std::vector<RecvMdcEventType> GetMdcEventNdata(const size_t n);

    uint32_t GetRecvQSize() const;
    bool IsStop() const;
    uint32_t GetInstanceId() const;

    
private:
    class Impl;
    std::unique_ptr<Impl> pImpl_;
};
} /* namespace chassis */
} /* namespace ara */

#endif