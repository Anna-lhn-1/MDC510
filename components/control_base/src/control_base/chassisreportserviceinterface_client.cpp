/* *
 * CLASS: ChassisReportServiceInterface client implementation
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * */

#include "mdc/control_base/chassisreportserviceinterface_client.h"
#include <cstring>
#include <iostream>
#include <algorithm>
#include <unistd.h>
#include <stdio.h>
#include <cstdint>
#include "ara/core/string.h"
#include "mdc/control_base/chassisreportserviceinterface_client_impl.h"

namespace ara {
namespace chassis {
class ChassisReportServiceInterfaceClient::Impl {
public:
    Impl(const uint32_t instanceId)
    {
        ChassisReportServiceInterfaceClientPtr_ = std::make_unique<ChassisReportServiceInterfaceClientImpl>(instanceId);
    }
    ~Impl() {}
    const std::unique_ptr<ChassisReportServiceInterfaceClientImpl>& GetChassisReportServiceInterfaceClient()
    {
        return ChassisReportServiceInterfaceClientPtr_;
    }
private:
    std::unique_ptr<ChassisReportServiceInterfaceClientImpl> ChassisReportServiceInterfaceClientPtr_;
};

ChassisReportServiceInterfaceClient::ChassisReportServiceInterfaceClient(const uint32_t instanceId)
{
    pImpl_ = std::make_unique<ChassisReportServiceInterfaceClient::Impl>(instanceId);
}

ChassisReportServiceInterfaceClient::~ChassisReportServiceInterfaceClient()
{}

bool ChassisReportServiceInterfaceClient::Init()
{
    return pImpl_->GetChassisReportServiceInterfaceClient()->Init();
}

void ChassisReportServiceInterfaceClient::Stop()
{
    pImpl_->GetChassisReportServiceInterfaceClient()->Stop();
}

/* event relative */
void ChassisReportServiceInterfaceClient::RegisterMdcEventNotifyHandler(const mdcEventHandlerType handler)
{
    pImpl_->GetChassisReportServiceInterfaceClient()->RegisterMdcEventNotifyHandler(handler);
}
void ChassisReportServiceInterfaceClient::MdcEventNotify()
{
    pImpl_->GetChassisReportServiceInterfaceClient()->MdcEventNotify();
}
void ChassisReportServiceInterfaceClient::MdcEventContainerClear()
{
    pImpl_->GetChassisReportServiceInterfaceClient()->MdcEventContainerClear();
}
bool ChassisReportServiceInterfaceClient::MdcEventContainerEmpty()
{
    return pImpl_->GetChassisReportServiceInterfaceClient()->MdcEventContainerEmpty();
}
RecvMdcEventType ChassisReportServiceInterfaceClient::GetMdcEventOneData(const uint32_t freshDataTime)
{
    return pImpl_->GetChassisReportServiceInterfaceClient()->GetMdcEventOneData(freshDataTime);
}
RecvMdcEventType ChassisReportServiceInterfaceClient::GetMdcEventOneDataBlocking(const uint32_t blockTimeout)
{
    return pImpl_->GetChassisReportServiceInterfaceClient()->GetMdcEventOneDataBlocking(blockTimeout);
}
std::vector<RecvMdcEventType> ChassisReportServiceInterfaceClient::GetMdcEventNdata(const size_t n)
{
    return pImpl_->GetChassisReportServiceInterfaceClient()->GetMdcEventNdata(n);
}

uint32_t ChassisReportServiceInterfaceClient::GetRecvQSize() const
{
    return pImpl_->GetChassisReportServiceInterfaceClient()->GetRecvQSize();
}
bool ChassisReportServiceInterfaceClient::IsStop() const
{
    return pImpl_->GetChassisReportServiceInterfaceClient()->IsStop();
}
uint32_t ChassisReportServiceInterfaceClient::GetInstanceId() const
{
    return pImpl_->GetChassisReportServiceInterfaceClient()->GetInstanceId();
}



} /* namespace chassis */
} /* namespace ara */
