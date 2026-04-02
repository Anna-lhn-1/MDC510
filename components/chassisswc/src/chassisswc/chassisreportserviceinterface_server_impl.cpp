/* *
 * CLASS: ChassisReportServiceInterface server implementation
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * */

#include "mdc/chassisswc/chassisreportserviceinterface_server_impl.h"

namespace ara {
namespace chassis {
ChassisReportServiceInterfaceServerImpl::ChassisReportServiceInterfaceServerImpl(const uint32_t id,
    const ara::com::MethodCallProcessingMode& mode)
    : ChassisReportServiceInterfaceSkeleton(InstanceIdentifier(ara::core::StringView(std::to_string(id).c_str())),
          mode),
      instanceId_(id),
      workFlag_(true),
      offerServFlag_(false)
{}

ChassisReportServiceInterfaceServerImpl::~ChassisReportServiceInterfaceServerImpl()
{
    if (workFlag_) {
        Stop();
    }
}

bool ChassisReportServiceInterfaceServerImpl::Init()
{
    if (offerServFlag_) {
        return true;
    }

    this->OfferService();
    offerServFlag_ = true;
    return true;
}

void ChassisReportServiceInterfaceServerImpl::Stop()
{
    workFlag_ = false;
    if (offerServFlag_) {
        this->StopOfferService();
    }
    offerServFlag_ = false;
    LOG_SPACE::GetLoggerIns("SERV")->LogInfo() << "Data send baes stops offer service. idx: " << instanceId_;
}


void ChassisReportServiceInterfaceServerImpl::MdcEventNotify()
{
    sendmdcEventCv_.notify_one();
    return;
}

bool ChassisReportServiceInterfaceServerImpl::SendMdcEventData(const SendMdcEventType& data)
{
    if (!data) {
        LOG_SPACE::GetLoggerIns("SERV")->LogInfo() << "The input data is empty";
        return false;
    }
    auto val = this->mdcEvent.Allocate();
    *val = *data;
    this->mdcEvent.Send(std::move(val));
    LOG_SPACE::GetLoggerIns("SERV")->LogInfo() << "Skeleton send object success! Instance id: "
                                               << GetInstanceId();
    return true;
}

void ChassisReportServiceInterfaceServerImpl::TransferMdcEventData()
{
    while (workFlag_) {
        std::unique_lock<std::mutex> lck(sendmdcEventMtx_);
        sendmdcEventCv_.wait(lck);
        if (!workFlag_) {
            LOG_SPACE::GetLoggerIns("SERV")->LogWarn() << "Got StopFlag! Sending function return";
            return;
        }

        auto data = *mdcEventContainer_.Pop();
        if (!data) {
            LOG_SPACE::GetLoggerIns("SERV")->LogError() << "The data to be sent is empty";
            continue;
        }
        lck.unlock();

        auto val = this->mdcEvent.Allocate();
        *val = *data;
        this->mdcEvent.Send(std::move(val));
        LOG_SPACE::GetLoggerIns("SERV")->LogInfo() << "Skeleton send object success! Instance id: "
                  << GetInstanceId();
    }
}

void ChassisReportServiceInterfaceServerImpl::ClearMdcEventContainer()
{
    std::lock_guard<std::mutex> lck(sendmdcEventMtx_);
    mdcEventContainer_.Clear();
    return;
}

void ChassisReportServiceInterfaceServerImpl::CreateMdcEventThread()
{
    mdcEventThreadPtr_ = std::make_unique<std::thread>(
        std::bind(&ChassisReportServiceInterfaceServerImpl::TransferMdcEventData, this));
}

} /* namespace chassis */
} /* namespace ara */
