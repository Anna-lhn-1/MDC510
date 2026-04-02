/* *
 * Class: ChassisCommandServiceInterface client declaration
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * */

#ifndef ARA_CHASSISCMD_CHASSISCOMMANDSERVICEINTERFACECLIENT_IMPL
#define ARA_CHASSISCMD_CHASSISCOMMANDSERVICEINTERFACECLIENT_IMPL

#include <memory>
#include <vector>
#include <atomic>
#include "ara/chassiscmd/chassiscommandserviceinterface_proxy.h"
#include "ara/exec/execution_client.h"
#include <mutex>
#include <condition_variable>
#include "mdc/utility/thread_safe_stack.h"
#include "mdc/chassisswc_logger.h"
namespace ara {
namespace chassiscmd {
using ChassisCommandServiceInterfaceProxy = ara::chassiscmd::proxy::ChassisCommandServiceInterfaceProxy;

using mdcEventHandlerType = std::function<void (ara::chassis::ChassisCommandMsg)>;
using mdcEventDataType = ara::chassis::ChassisCommandMsg;
using RecvMdcEventType = std::shared_ptr<mdcEventDataType>;
namespace {
using LOG_SPACE = mdc::chassisswc::ChassisswcLogger;
}

class ChassisCommandServiceInterfaceClientImpl {
public:
    explicit ChassisCommandServiceInterfaceClientImpl(const uint32_t instanceId);
    virtual ~ChassisCommandServiceInterfaceClientImpl();
    bool Init();
    void Stop();

    /* event relative */
    void RegisterMdcEventNotifyHandler(const mdcEventHandlerType handler);
    void MdcEventNotify()
    {
        std::lock_guard<std::mutex> recvLk(mdcEventMtx_);
        mdcEventCv_.notify_all();
    }

    void MdcEventContainerClear()
    {
        mdcEventContainer_.Clear();
    }

    bool MdcEventContainerEmpty()
    {
        return mdcEventContainer_.Empty();
    }

    RecvMdcEventType GetMdcEventOneData(const uint32_t freshDataTime = UINT32_MAX);

    RecvMdcEventType GetMdcEventOneDataBlocking(const uint32_t blockTimeout = UINT32_MAX);

    std::vector<RecvMdcEventType> GetMdcEventNdata(const size_t n);
    uint32_t GetRecvQSize() const
    {
        return recvQSize_;
    }

    bool IsStop() const
    {
        return !workFlag_;
    }

    uint32_t GetInstanceId() const
    {
        return instanceIdx_;
    }
    
private:
    /* 服务实例ID */
    uint32_t instanceIdx_;

    /* 服务标识 */
    std::atomic<bool> workFlag_;

    /* 寻找服务标识 */
    std::atomic<bool> findServFlag_;

    /* 注册标识 */
    std::atomic<bool> registerFlag_;

    /* EM模块 */
    ara::exec::ExecutionClient execClient_;

    /* EM 上报标识 */
    std::atomic<bool> emReport_;

    /* 服务发现回调 避免多线程同时执行标识 */
    std::once_flag callFlag_{};

    void ChassisCommandServiceInterfaceCallback(ara::com::ServiceHandleContainer<ChassisCommandServiceInterfaceProxy::HandleType> handles,
        const ara::com::FindServiceHandle findServiceHandle);
    std::unique_ptr<ChassisCommandServiceInterfaceProxy> proxyPtr_{nullptr};
    uint32_t recvQSize_{15U};
    ara::com::FindServiceHandle serviceHandle_{};
    void EmReportExec();

    /* event relative */
    mdc::ThreadSafeStack<RecvMdcEventType> mdcEventContainer_;
    std::mutex mdcEventMtx_;
    std::condition_variable mdcEventCv_;
    void PushMdcEventDataToContainer(mdcEventDataType&& data);
};
} /* namespace chassiscmd */
} /* namespace ara */
#endif