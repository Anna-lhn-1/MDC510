/* *
 * Class: CameraDecodedServiceInterface server declaration
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * */
#ifndef MDC_CAM_CAMERA_CAMERADECODEDSERVICEINTERFACESERVER
#define MDC_CAM_CAMERA_CAMERADECODEDSERVICEINTERFACESERVER
#include <memory>

#include "ara/camera/impl_type_camerapublishdecodedstruct.h"





namespace mdc {
namespace cam {
namespace camera {

using cameraPublishDecodedEventDataType = ara::camera::CameraPublishDecodedStruct;
using SendCameraPublishDecodedEventType = std::shared_ptr<cameraPublishDecodedEventDataType>;


class CameraDecodedServiceInterfaceServer final {
public:
    CameraDecodedServiceInterfaceServer() = delete;

    explicit CameraDecodedServiceInterfaceServer(const uint32_t id);

    virtual ~CameraDecodedServiceInterfaceServer();

    bool Init();

    void Stop();

    bool IsStop() const;

    uint32_t GetInstanceId() const;

    /* event relative */
    bool SendCameraPublishDecodedEventData(const SendCameraPublishDecodedEventType& data);
    void ClearCameraPublishDecodedEventContainer();
    
    

private:
    class Impl;
    std::unique_ptr<Impl> pImpl_;
};
} /* namespace camera */
} /* namespace cam */
} /* namespace mdc */

#endif