/* *
 * Class: CameraDecodedServiceInterface server declaration
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * */
#ifndef MDC_CAM_CAMERA_CAMERADECODEDSERVICEINTERFACESERVERIMPL
#define MDC_CAM_CAMERA_CAMERADECODEDSERVICEINTERFACESERVERIMPL

#include <thread>
#include <mutex>
#include <atomic>
#include <condition_variable>
#include "mdc/camerasurroundswc_logger.h"
#include "ara/core/future.h"
#include "ara/com/types.h"
#include "mdc/utility/thread_safe_stack.h"

#include "mdc/cam/camera/cameradecodedserviceinterface_skeleton.h"

namespace mdc {
namespace cam {
namespace camera {

using ara::com::InstanceIdentifier;
using ara::com::MethodCallProcessingMode;
using mdc::cam::camera::skeleton::CameraDecodedServiceInterfaceSkeleton;
using cameraPublishDecodedEventDataType = ara::camera::CameraPublishDecodedStruct;
using SendCameraPublishDecodedEventType = std::shared_ptr<cameraPublishDecodedEventDataType>;

namespace {
using LOG_SPACE = mdc::camerasurroundswc::CamerasurroundswcLogger;
}

class CameraDecodedServiceInterfaceServerImpl : public CameraDecodedServiceInterfaceSkeleton {
public:
    explicit CameraDecodedServiceInterfaceServerImpl(const uint32_t id,
        const ara::com::MethodCallProcessingMode& mode = ara::com::MethodCallProcessingMode::kPoll);

    virtual ~CameraDecodedServiceInterfaceServerImpl();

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
    bool SendCameraPublishDecodedEventData(const SendCameraPublishDecodedEventType& data);
    void ClearCameraPublishDecodedEventContainer();
    
    

private:
    /* event relative */
    std::unique_ptr<std::thread> cameraPublishDecodedEventThreadPtr_{nullptr};
    void CreateCameraPublishDecodedEventThread();
    void CameraPublishDecodedEventNotify();
    void TransferCameraPublishDecodedEventData();

    /* 服务实例ID */
    uint32_t instanceId_;

    /* 服务标识 */
    std::atomic<bool> workFlag_;

    /* 提供服务标识 */
    std::atomic<bool> offerServFlag_;

    /* event relative */
    mdc::ThreadSafeStack<SendCameraPublishDecodedEventType> cameraPublishDecodedEventContainer_;
    std::mutex sendcameraPublishDecodedEventMtx_;
    std::condition_variable sendcameraPublishDecodedEventCv_;
};
} /* namespace camera */
} /* namespace cam */
} /* namespace mdc */

#endif