/* *
 * CLASS: CameraDecodedServiceInterface server implementation
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * */

#include "mdc/camerasurroundswc/cameradecodedserviceinterface_server.h"
#include "mdc/camerasurroundswc/cameradecodedserviceinterface_server_impl.h"

namespace mdc {
namespace cam {
namespace camera {
class CameraDecodedServiceInterfaceServer::Impl {
public:
    Impl(const uint32_t id,
        const ara::com::MethodCallProcessingMode& mode = ara::com::MethodCallProcessingMode::kPoll)
    {
        CameraDecodedServiceInterfaceServerPtr_ = std::make_unique<CameraDecodedServiceInterfaceServerImpl>(id, mode);
    }
    ~Impl() {}
    const std::unique_ptr<CameraDecodedServiceInterfaceServerImpl>& GetCameraDecodedServiceInterfaceServer()
    {
        return CameraDecodedServiceInterfaceServerPtr_;
    }
private:
    std::unique_ptr<CameraDecodedServiceInterfaceServerImpl> CameraDecodedServiceInterfaceServerPtr_;
};

CameraDecodedServiceInterfaceServer::CameraDecodedServiceInterfaceServer(const uint32_t id)
{
    pImpl_ = std::make_unique<CameraDecodedServiceInterfaceServer::Impl>(id);
}

CameraDecodedServiceInterfaceServer::~CameraDecodedServiceInterfaceServer()
{}

bool CameraDecodedServiceInterfaceServer::Init()
{
    return pImpl_->GetCameraDecodedServiceInterfaceServer()->Init();
}

void CameraDecodedServiceInterfaceServer::Stop()
{
    pImpl_->GetCameraDecodedServiceInterfaceServer()->Stop();
}

bool CameraDecodedServiceInterfaceServer::IsStop() const
{
    return pImpl_->GetCameraDecodedServiceInterfaceServer()->IsStop();
}

uint32_t CameraDecodedServiceInterfaceServer::GetInstanceId() const
{
    return pImpl_->GetCameraDecodedServiceInterfaceServer()->GetInstanceId();
}

/* event relative */
bool CameraDecodedServiceInterfaceServer::SendCameraPublishDecodedEventData(const SendCameraPublishDecodedEventType& data)
{
    return pImpl_->GetCameraDecodedServiceInterfaceServer()->SendCameraPublishDecodedEventData(data);
}
void CameraDecodedServiceInterfaceServer::ClearCameraPublishDecodedEventContainer()
{
    pImpl_->GetCameraDecodedServiceInterfaceServer()->ClearCameraPublishDecodedEventContainer();
}

} /* namespace camera */
} /* namespace cam */
} /* namespace mdc */
