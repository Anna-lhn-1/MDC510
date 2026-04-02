/* *
 * Class: ChassisReportServiceInterface server declaration
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * */
#ifndef ARA_CHASSIS_CHASSISREPORTSERVICEINTERFACESERVERIMPL
#define ARA_CHASSIS_CHASSISREPORTSERVICEINTERFACESERVERIMPL

#include <thread>
#include <mutex>
#include <atomic>
#include <condition_variable>
#include "mdc/chassisswc_logger.h"
#include "ara/core/future.h"
#include "ara/com/types.h"
#include "mdc/utility/thread_safe_stack.h"

#include "ara/chassis/chassisreportserviceinterface_skeleton.h"

namespace ara {
namespace chassis {

using ara::com::InstanceIdentifier;
using ara::com::MethodCallProcessingMode;
using ara::chassis::skeleton::ChassisReportServiceInterfaceSkeleton;
using mdcEventDataType = ara::chassis::ChassisReportMsg;
using SendMdcEventType = std::shared_ptr<mdcEventDataType>;

namespace {
using LOG_SPACE = mdc::chassisswc::ChassisswcLogger;
}

class ChassisReportServiceInterfaceServerImpl : public ChassisReportServiceInterfaceSkeleton {
public:
    explicit ChassisReportServiceInterfaceServerImpl(const uint32_t id,
        const ara::com::MethodCallProcessingMode& mode = ara::com::MethodCallProcessingMode::kPoll);

    virtual ~ChassisReportServiceInterfaceServerImpl();

    bool Init();

    void Stop();

    inline bool IsStop() const
    {
        return !workFlag_;
    }

    inline uint32_t GetInstanceId() const
    {
        return instanceId_;
    }
    /* event relative */
    bool SendMdcEventData(const SendMdcEventType& data);
    void ClearMdcEventContainer();
    
    

private:
    /* event relative */
    std::unique_ptr<std::thread> mdcEventThreadPtr_{nullptr};
    void CreateMdcEventThread();
    void MdcEventNotify();
    void TransferMdcEventData();

    /* 服务实例ID */
    uint32_t instanceId_;

    /* 服务标识 */
    std::atomic<bool> workFlag_;

    /* 提供服务标识 */
    std::atomic<bool> offerServFlag_;

    /* event relative */
    mdc::ThreadSafeStack<SendMdcEventType> mdcEventContainer_;
    std::mutex sendmdcEventMtx_;
    std::condition_variable sendmdcEventCv_;
};
} /* namespace chassis */
} /* namespace ara */

#endif