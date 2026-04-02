/* *
 * CLASS: CameraDecodedServiceInterface server implementation
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * */

#include "mdc/camerasurroundswc/cameradecodedserviceinterface_server_impl.h"

namespace mdc {
namespace cam {
namespace camera {
CameraDecodedServiceInterfaceServerImpl::CameraDecodedServiceInterfaceServerImpl(const uint32_t id,
    const ara::com::MethodCallProcessingMode& mode)
    : CameraDecodedServiceInterfaceSkeleton(InstanceIdentifier(ara::core::StringView(std::to_string(id).c_str())),
          mode),
      instanceId_(id),
      workFlag_(true),
      offerServFlag_(false)
{}

CameraDecodedServiceInterfaceServerImpl::~CameraDecodedServiceInterfaceServerImpl()
{
    if (workFlag_) {
        Stop();
    }
}

bool CameraDecodedServiceInterfaceServerImpl::Init()
{
    if (offerServFlag_) {
        return true;
    }

    this->OfferService();
    offerServFlag_ = true;
    return true;
}

void CameraDecodedServiceInterfaceServerImpl::Stop()
{
    workFlag_ = false;
    if (offerServFlag_) {
        this->StopOfferService();
    }
    offerServFlag_ = false;
    LOG_SPACE::GetLoggerIns("SERV")->LogInfo() << "Data send baes stops offer service. idx: " << instanceId_;
}


void CameraDecodedServiceInterfaceServerImpl::CameraPublishDecodedEventNotify()
{
    sendcameraPublishDecodedEventCv_.notify_one();
    return;
}

bool CameraDecodedServiceInterfaceServerImpl::SendCameraPublishDecodedEventData(const SendCameraPublishDecodedEventType& data)
{
    if (!data) {
        LOG_SPACE::GetLoggerIns("SERV")->LogInfo() << "The input data is empty";
        return false;
    }
    auto val = this->cameraPublishDecodedEvent.Allocate();
    *val = *data;
    this->cameraPublishDecodedEvent.Send(std::move(val));
    LOG_SPACE::GetLoggerIns("SERV")->LogInfo() << "Skeleton send object success! Instance id: "
                                               << GetInstanceId();
    return true;
}

void CameraDecodedServiceInterfaceServerImpl::TransferCameraPublishDecodedEventData()
{
    while (workFlag_) {
        std::unique_lock<std::mutex> lck(sendcameraPublishDecodedEventMtx_);
        sendcameraPublishDecodedEventCv_.wait(lck);
        if (!workFlag_) {
            LOG_SPACE::GetLoggerIns("SERV")->LogWarn() << "Got StopFlag! Sending function return";
            return;
        }

        auto data = *cameraPublishDecodedEventContainer_.Pop();
        if (!data) {
            LOG_SPACE::GetLoggerIns("SERV")->LogError() << "The data to be sent is empty";
            continue;
        }
        lck.unlock();

        auto val = this->cameraPublishDecodedEvent.Allocate();
        *val = *data;
        this->cameraPublishDecodedEvent.Send(std::move(val));
        LOG_SPACE::GetLoggerIns("SERV")->LogInfo() << "Skeleton send object success! Instance id: "
                  << GetInstanceId();
    }
}

void CameraDecodedServiceInterfaceServerImpl::ClearCameraPublishDecodedEventContainer()
{
    std::lock_guard<std::mutex> lck(sendcameraPublishDecodedEventMtx_);
    cameraPublishDecodedEventContainer_.Clear();
    return;
}

void CameraDecodedServiceInterfaceServerImpl::CreateCameraPublishDecodedEventThread()
{
    cameraPublishDecodedEventThreadPtr_ = std::make_unique<std::thread>(
        std::bind(&CameraDecodedServiceInterfaceServerImpl::TransferCameraPublishDecodedEventData, this));
}

} /* namespace camera */
} /* namespace cam */
} /* namespace mdc */
