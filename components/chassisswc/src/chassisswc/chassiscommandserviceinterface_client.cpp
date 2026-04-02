/* *
 * CLASS: ChassisCommandServiceInterface client implementation
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * */

#include "mdc/chassisswc/chassiscommandserviceinterface_client.h"
#include <cstring>
#include <iostream>
#include <algorithm>
#include <unistd.h>
#include <stdio.h>
#include <cstdint>
#include "ara/core/string.h"
#include "mdc/chassisswc/chassiscommandserviceinterface_client_impl.h"

namespace ara {
namespace chassiscmd {
class ChassisCommandServiceInterfaceClient::Impl {
public:
    Impl(const uint32_t instanceId)
    {
        ChassisCommandServiceInterfaceClientPtr_ = std::make_unique<ChassisCommandServiceInterfaceClientImpl>(instanceId);
    }
    ~Impl() {}
    const std::unique_ptr<ChassisCommandServiceInterfaceClientImpl>& GetChassisCommandServiceInterfaceClient()
    {
        return ChassisCommandServiceInterfaceClientPtr_;
    }
private:
    std::unique_ptr<ChassisCommandServiceInterfaceClientImpl> ChassisCommandServiceInterfaceClientPtr_;
};

ChassisCommandServiceInterfaceClient::ChassisCommandServiceInterfaceClient(const uint32_t instanceId)
{
    pImpl_ = std::make_unique<ChassisCommandServiceInterfaceClient::Impl>(instanceId);
}

ChassisCommandServiceInterfaceClient::~ChassisCommandServiceInterfaceClient()
{}

bool ChassisCommandServiceInterfaceClient::Init()
{
    return pImpl_->GetChassisCommandServiceInterfaceClient()->Init();
}

void ChassisCommandServiceInterfaceClient::Stop()
{
    pImpl_->GetChassisCommandServiceInterfaceClient()->Stop();
}

/* event relative */
void ChassisCommandServiceInterfaceClient::RegisterMdcEventNotifyHandler(const mdcEventHandlerType handler)
{
    pImpl_->GetChassisCommandServiceInterfaceClient()->RegisterMdcEventNotifyHandler(handler);
}
void ChassisCommandServiceInterfaceClient::MdcEventNotify()
{
    pImpl_->GetChassisCommandServiceInterfaceClient()->MdcEventNotify();
}
void ChassisCommandServiceInterfaceClient::MdcEventContainerClear()
{
    pImpl_->GetChassisCommandServiceInterfaceClient()->MdcEventContainerClear();
}
bool ChassisCommandServiceInterfaceClient::MdcEventContainerEmpty()
{
    return pImpl_->GetChassisCommandServiceInterfaceClient()->MdcEventContainerEmpty();
}
RecvMdcEventType ChassisCommandServiceInterfaceClient::GetMdcEventOneData(const uint32_t freshDataTime)
{
    return pImpl_->GetChassisCommandServiceInterfaceClient()->GetMdcEventOneData(freshDataTime);
}
RecvMdcEventType ChassisCommandServiceInterfaceClient::GetMdcEventOneDataBlocking(const uint32_t blockTimeout)
{
    return pImpl_->GetChassisCommandServiceInterfaceClient()->GetMdcEventOneDataBlocking(blockTimeout);
}
std::vector<RecvMdcEventType> ChassisCommandServiceInterfaceClient::GetMdcEventNdata(const size_t n)
{
    return pImpl_->GetChassisCommandServiceInterfaceClient()->GetMdcEventNdata(n);
}

uint32_t ChassisCommandServiceInterfaceClient::GetRecvQSize() const
{
    return pImpl_->GetChassisCommandServiceInterfaceClient()->GetRecvQSize();
}
bool ChassisCommandServiceInterfaceClient::IsStop() const
{
    return pImpl_->GetChassisCommandServiceInterfaceClient()->IsStop();
}
uint32_t ChassisCommandServiceInterfaceClient::GetInstanceId() const
{
    return pImpl_->GetChassisCommandServiceInterfaceClient()->GetInstanceId();
}



} /* namespace chassiscmd */
} /* namespace ara */
