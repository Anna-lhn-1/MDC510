/* *
 * CLASS: ChassisReportServiceInterface server implementation
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * */

#include "mdc/chassisswc/chassisreportserviceinterface_server.h"
#include "mdc/chassisswc/chassisreportserviceinterface_server_impl.h"

namespace ara {
namespace chassis {
class ChassisReportServiceInterfaceServer::Impl {
public:
    Impl(const uint32_t id,
        const ara::com::MethodCallProcessingMode& mode = ara::com::MethodCallProcessingMode::kPoll)
    {
        ChassisReportServiceInterfaceServerPtr_ = std::make_unique<ChassisReportServiceInterfaceServerImpl>(id, mode);
    }
    ~Impl() {}
    const std::unique_ptr<ChassisReportServiceInterfaceServerImpl>& GetChassisReportServiceInterfaceServer()
    {
        return ChassisReportServiceInterfaceServerPtr_;
    }
private:
    std::unique_ptr<ChassisReportServiceInterfaceServerImpl> ChassisReportServiceInterfaceServerPtr_;
};

ChassisReportServiceInterfaceServer::ChassisReportServiceInterfaceServer(const uint32_t id)
{
    pImpl_ = std::make_unique<ChassisReportServiceInterfaceServer::Impl>(id);
}

ChassisReportServiceInterfaceServer::~ChassisReportServiceInterfaceServer()
{}

bool ChassisReportServiceInterfaceServer::Init()
{
    return pImpl_->GetChassisReportServiceInterfaceServer()->Init();
}

void ChassisReportServiceInterfaceServer::Stop()
{
    pImpl_->GetChassisReportServiceInterfaceServer()->Stop();
}

bool ChassisReportServiceInterfaceServer::IsStop() const
{
    return pImpl_->GetChassisReportServiceInterfaceServer()->IsStop();
}

uint32_t ChassisReportServiceInterfaceServer::GetInstanceId() const
{
    return pImpl_->GetChassisReportServiceInterfaceServer()->GetInstanceId();
}

/* event relative */
bool ChassisReportServiceInterfaceServer::SendMdcEventData(const SendMdcEventType& data)
{
    return pImpl_->GetChassisReportServiceInterfaceServer()->SendMdcEventData(data);
}
void ChassisReportServiceInterfaceServer::ClearMdcEventContainer()
{
    pImpl_->GetChassisReportServiceInterfaceServer()->ClearMdcEventContainer();
}

} /* namespace chassis */
} /* namespace ara */
