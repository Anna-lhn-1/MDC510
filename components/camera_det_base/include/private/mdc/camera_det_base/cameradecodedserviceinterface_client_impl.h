/* *
 * Class: CameraDecodedServiceInterface client declaration
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * */

#ifndef MDC_CAM_CAMERA_CAMERADECODEDSERVICEINTERFACECLIENT_IMPL
#define MDC_CAM_CAMERA_CAMERADECODEDSERVICEINTERFACECLIENT_IMPL

#include <memory>
#include <vector>
#include <atomic>
#include "mdc/cam/camera/cameradecodedserviceinterface_proxy.h"
#include "ara/exec/execution_client.h"
#include <mutex>
#include <condition_variable>
#include "mdc/utility/thread_safe_stack.h"
#include "mdc/camera_det_base_logger.h"
namespace mdc {
namespace cam {
namespace camera {
using CameraDecodedServiceInterfaceProxy = mdc::cam::camera::proxy::CameraDecodedServiceInterfaceProxy;

using cameraPublishDecodedEventHandlerType = std::function<void (ara::camera::CameraPublishDecodedStruct)>;
using cameraPublishDecodedEventDataType = ara::camera::CameraPublishDecodedStruct;
using RecvCameraPublishDecodedEventType = std::shared_ptr<cameraPublishDecodedEventDataType>;
namespace {
using LOG_SPACE = mdc::camera_det_base::CameraDetBaseLogger;
}

class CameraDecodedServiceInterfaceClientImpl {
public:
    explicit CameraDecodedServiceInterfaceClientImpl(const uint32_t instanceId);
    virtual ~CameraDecodedServiceInterfaceClientImpl();
    bool Init();
    void Stop();

    /* event relative */
    void RegisterCameraPublishDecodedEventNotifyHandler(const cameraPublishDecodedEventHandlerType handler);
    void CameraPublishDecodedEventNotify()
    {
        std::lock_guard<std::mutex> recvLk(cameraPublishDecodedEventMtx_);
        cameraPublishDecodedEventCv_.notify_all();
    }

    void CameraPublishDecodedEventContainerClear()
    {
        cameraPublishDecodedEventContainer_.Clear();
    }

    bool CameraPublishDecodedEventContainerEmpty()
    {
        return cameraPublishDecodedEventContainer_.Empty();
    }

    RecvCameraPublishDecodedEventType GetCameraPublishDecodedEventOneData(const uint32_t freshDataTime = UINT32_MAX);

    RecvCameraPublishDecodedEventType GetCameraPublishDecodedEventOneDataBlocking(const uint32_t blockTimeout = UINT32_MAX);

    std::vector<RecvCameraPublishDecodedEventType> GetCameraPublishDecodedEventNdata(const size_t n);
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

    void CameraDecodedServiceInterfaceCallback(ara::com::ServiceHandleContainer<CameraDecodedServiceInterfaceProxy::HandleType> handles,
        const ara::com::FindServiceHandle findServiceHandle);
    std::unique_ptr<CameraDecodedServiceInterfaceProxy> proxyPtr_{nullptr};
    uint32_t recvQSize_{15U};
    ara::com::FindServiceHandle serviceHandle_{};
    void EmReportExec();

    /* event relative */
    mdc::ThreadSafeStack<RecvCameraPublishDecodedEventType> cameraPublishDecodedEventContainer_;
    std::mutex cameraPublishDecodedEventMtx_;
    std::condition_variable cameraPublishDecodedEventCv_;
    void PushCameraPublishDecodedEventDataToContainer(cameraPublishDecodedEventDataType&& data);
};
} /* namespace camera */
} /* namespace cam */
} /* namespace mdc */
#endif