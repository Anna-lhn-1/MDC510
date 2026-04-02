/* *
 * CLASS: CameraDecodedServiceInterface client implementation
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * */

#include "mdc/camera_det_base/cameradecodedserviceinterface_client.h"
#include <cstring>
#include <iostream>
#include <algorithm>
#include <unistd.h>
#include <stdio.h>
#include <cstdint>
#include "ara/core/string.h"
#include "mdc/camera_det_base/cameradecodedserviceinterface_client_impl.h"

namespace mdc {
namespace cam {
namespace camera {
class CameraDecodedServiceInterfaceClient::Impl {
public:
    Impl(const uint32_t instanceId)
    {
        CameraDecodedServiceInterfaceClientPtr_ = std::make_unique<CameraDecodedServiceInterfaceClientImpl>(instanceId);
    }
    ~Impl() {}
    const std::unique_ptr<CameraDecodedServiceInterfaceClientImpl>& GetCameraDecodedServiceInterfaceClient()
    {
        return CameraDecodedServiceInterfaceClientPtr_;
    }
private:
    std::unique_ptr<CameraDecodedServiceInterfaceClientImpl> CameraDecodedServiceInterfaceClientPtr_;
};

CameraDecodedServiceInterfaceClient::CameraDecodedServiceInterfaceClient(const uint32_t instanceId)
{
    pImpl_ = std::make_unique<CameraDecodedServiceInterfaceClient::Impl>(instanceId);
}

CameraDecodedServiceInterfaceClient::~CameraDecodedServiceInterfaceClient()
{}

bool CameraDecodedServiceInterfaceClient::Init()
{
    return pImpl_->GetCameraDecodedServiceInterfaceClient()->Init();
}

void CameraDecodedServiceInterfaceClient::Stop()
{
    pImpl_->GetCameraDecodedServiceInterfaceClient()->Stop();
}

/* event relative */
void CameraDecodedServiceInterfaceClient::RegisterCameraPublishDecodedEventNotifyHandler(const cameraPublishDecodedEventHandlerType handler)
{
    pImpl_->GetCameraDecodedServiceInterfaceClient()->RegisterCameraPublishDecodedEventNotifyHandler(handler);
}
void CameraDecodedServiceInterfaceClient::CameraPublishDecodedEventNotify()
{
    pImpl_->GetCameraDecodedServiceInterfaceClient()->CameraPublishDecodedEventNotify();
}
void CameraDecodedServiceInterfaceClient::CameraPublishDecodedEventContainerClear()
{
    pImpl_->GetCameraDecodedServiceInterfaceClient()->CameraPublishDecodedEventContainerClear();
}
bool CameraDecodedServiceInterfaceClient::CameraPublishDecodedEventContainerEmpty()
{
    return pImpl_->GetCameraDecodedServiceInterfaceClient()->CameraPublishDecodedEventContainerEmpty();
}
RecvCameraPublishDecodedEventType CameraDecodedServiceInterfaceClient::GetCameraPublishDecodedEventOneData(const uint32_t freshDataTime)
{
    return pImpl_->GetCameraDecodedServiceInterfaceClient()->GetCameraPublishDecodedEventOneData(freshDataTime);
}
RecvCameraPublishDecodedEventType CameraDecodedServiceInterfaceClient::GetCameraPublishDecodedEventOneDataBlocking(const uint32_t blockTimeout)
{
    return pImpl_->GetCameraDecodedServiceInterfaceClient()->GetCameraPublishDecodedEventOneDataBlocking(blockTimeout);
}
std::vector<RecvCameraPublishDecodedEventType> CameraDecodedServiceInterfaceClient::GetCameraPublishDecodedEventNdata(const size_t n)
{
    return pImpl_->GetCameraDecodedServiceInterfaceClient()->GetCameraPublishDecodedEventNdata(n);
}

uint32_t CameraDecodedServiceInterfaceClient::GetRecvQSize() const
{
    return pImpl_->GetCameraDecodedServiceInterfaceClient()->GetRecvQSize();
}
bool CameraDecodedServiceInterfaceClient::IsStop() const
{
    return pImpl_->GetCameraDecodedServiceInterfaceClient()->IsStop();
}
uint32_t CameraDecodedServiceInterfaceClient::GetInstanceId() const
{
    return pImpl_->GetCameraDecodedServiceInterfaceClient()->GetInstanceId();
}



} /* namespace camera */
} /* namespace cam */
} /* namespace mdc */
