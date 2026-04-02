/* *
 * Class: CameraDecodedServiceInterface client declaration
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * */

#ifndef MDC_CAM_CAMERA_CAMERADECODEDSERVICEINTERFACECLIENT
#define MDC_CAM_CAMERA_CAMERADECODEDSERVICEINTERFACECLIENT

#include <memory>
#include <vector>
#include <atomic>

#include "ara/camera/impl_type_camerapublishdecodedstruct.h"





namespace mdc {
namespace cam {
namespace camera {

using cameraPublishDecodedEventHandlerType = std::function<void (ara::camera::CameraPublishDecodedStruct)>;
using cameraPublishDecodedEventDataType = ara::camera::CameraPublishDecodedStruct;
using RecvCameraPublishDecodedEventType = std::shared_ptr<cameraPublishDecodedEventDataType>;
class CameraDecodedServiceInterfaceClient final {
public:
    CameraDecodedServiceInterfaceClient() = delete;
    explicit CameraDecodedServiceInterfaceClient(const uint32_t instanceId);
    virtual ~CameraDecodedServiceInterfaceClient();
    bool Init();
    void Stop();

    /* event relative */
    void RegisterCameraPublishDecodedEventNotifyHandler(const cameraPublishDecodedEventHandlerType handler);
    void CameraPublishDecodedEventNotify();
    void CameraPublishDecodedEventContainerClear();
    bool CameraPublishDecodedEventContainerEmpty();
    RecvCameraPublishDecodedEventType GetCameraPublishDecodedEventOneData(const uint32_t freshDataTime = UINT32_MAX);
    RecvCameraPublishDecodedEventType GetCameraPublishDecodedEventOneDataBlocking(const uint32_t blockTimeout = UINT32_MAX);
    std::vector<RecvCameraPublishDecodedEventType> GetCameraPublishDecodedEventNdata(const size_t n);

    uint32_t GetRecvQSize() const;
    bool IsStop() const;
    uint32_t GetInstanceId() const;

    
private:
    class Impl;
    std::unique_ptr<Impl> pImpl_;
};
} /* namespace camera */
} /* namespace cam */
} /* namespace mdc */

#endif