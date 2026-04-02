/* *
 * CLASS: ChassisCommandServiceInterface server implementation
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * */

#include "mdc/control_base/chassiscommandserviceinterface_server.h"
#include "mdc/control_base/chassiscommandserviceinterface_server_impl.h"

namespace ara {
namespace chassiscmd {
class ChassisCommandServiceInterfaceServer::Impl {
public:
    Impl(const uint32_t id,
        const ara::com::MethodCallProcessingMode& mode = ara::com::MethodCallProcessingMode::kPoll)
    {
        ChassisCommandServiceInterfaceServerPtr_ = std::make_unique<ChassisCommandServiceInterfaceServerImpl>(id, mode);
    }
    ~Impl() {}
    const std::unique_ptr<ChassisCommandServiceInterfaceServerImpl>& GetChassisCommandServiceInterfaceServer()
    {
        return ChassisCommandServiceInterfaceServerPtr_;
    }
private:
    std::unique_ptr<ChassisCommandServiceInterfaceServerImpl> ChassisCommandServiceInterfaceServerPtr_;
};

ChassisCommandServiceInterfaceServer::ChassisCommandServiceInterfaceServer(const uint32_t id)
{
    pImpl_ = std::make_unique<ChassisCommandServiceInterfaceServer::Impl>(id);
}

ChassisCommandServiceInterfaceServer::~ChassisCommandServiceInterfaceServer()
{}

bool ChassisCommandServiceInterfaceServer::Init()
{
    return pImpl_->GetChassisCommandServiceInterfaceServer()->Init();
}

void ChassisCommandServiceInterfaceServer::Stop()
{
    pImpl_->GetChassisCommandServiceInterfaceServer()->Stop();
}

bool ChassisCommandServiceInterfaceServer::IsStop() const
{
    return pImpl_->GetChassisCommandServiceInterfaceServer()->IsStop();
}

uint32_t ChassisCommandServiceInterfaceServer::GetInstanceId() const
{
    return pImpl_->GetChassisCommandServiceInterfaceServer()->GetInstanceId();
}

/* event relative */
bool ChassisCommandServiceInterfaceServer::SendMdcEventData(const SendMdcEventType& data)
{
    return pImpl_->GetChassisCommandServiceInterfaceServer()->SendMdcEventData(data);
}
void ChassisCommandServiceInterfaceServer::ClearMdcEventContainer()
{
    pImpl_->GetChassisCommandServiceInterfaceServer()->ClearMdcEventContainer();
}

} /* namespace chassiscmd */
} /* namespace ara */
