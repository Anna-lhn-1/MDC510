/* *
 * CLASS: CameraDecodedServiceInterface client implementation
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * */

#include "mdc/camera_det_base/cameradecodedserviceinterface_client_impl.h"
#include <cstring>
#include <iostream>
#include <algorithm>
#include <unistd.h>
#include <stdio.h>
#include <cstdint>
#include "ara/core/string.h"

namespace mdc {
namespace cam {
namespace camera {
CameraDecodedServiceInterfaceClientImpl::CameraDecodedServiceInterfaceClientImpl(const uint32_t instanceId)
    : instanceIdx_(instanceId),
      workFlag_(true),
      findServFlag_(false),
      registerFlag_(false),
      emReport_(false)
{}

CameraDecodedServiceInterfaceClientImpl::~CameraDecodedServiceInterfaceClientImpl()
{
    if (workFlag_) {
        Stop();
    }
}

bool CameraDecodedServiceInterfaceClientImpl::Init()
{
    if (findServFlag_) {
        return true;
    }
    ara::core::String insIdStr = std::to_string(instanceIdx_);
    serviceHandle_ = CameraDecodedServiceInterfaceProxy::StartFindService([this](
        ara::com::ServiceHandleContainer<CameraDecodedServiceInterfaceProxy::HandleType> handles,
        const ara::com::FindServiceHandle findServiceHandle) {
            CameraDecodedServiceInterfaceCallback(std::move(handles), findServiceHandle);
            },
        ara::com::InstanceIdentifier(ara::core::StringView(insIdStr)));
    (void)serviceHandle_;
    const uint32_t maxTimeoutCount = 10U;
    for (uint32_t timeoutCount = 0U; timeoutCount < maxTimeoutCount; timeoutCount++) {
        if (proxyPtr_ != nullptr) {
            findServFlag_ = true;
            return true;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100U));
    }
    LOG_SPACE::GetLoggerIns("CLNT")->LogError() << "Failed to find the service. instance id:" << insIdStr;
    CameraDecodedServiceInterfaceProxy::StopFindService(serviceHandle_);
    return false;
}

void CameraDecodedServiceInterfaceClientImpl::CameraDecodedServiceInterfaceCallback(
    ara::com::ServiceHandleContainer<CameraDecodedServiceInterfaceProxy::HandleType> handles,
    const ara::com::FindServiceHandle findServiceHandle)
{
    (void)findServiceHandle;
    if (proxyPtr_ != nullptr) {
        return;
    }

    for (auto singleHandle : handles) {
        ara::core::String insIdStr = std::to_string(instanceIdx_);
        if (singleHandle.GetInstanceId().ToString() == insIdStr) {
            /* 查找到指定服务实例后, 创建服务的Proxy实例 */
            std::call_once(callFlag_, [&singleHandle, this]() {
                this->proxyPtr_ = std::make_unique<CameraDecodedServiceInterfaceProxy>(singleHandle);
            });
            break;
        }
    }
    return;
}

void CameraDecodedServiceInterfaceClientImpl::Stop()
{
    workFlag_ = false;
    if (findServFlag_) {
        CameraDecodedServiceInterfaceProxy::StopFindService(serviceHandle_);
    }
    if (proxyPtr_ != nullptr) {
        if (proxyPtr_->cameraPublishDecodedEvent.IsSubscribed()) {
            proxyPtr_->cameraPublishDecodedEvent.Unsubscribe();
            proxyPtr_->cameraPublishDecodedEvent.UnsetReceiveHandler();
        }
        proxyPtr_ = nullptr;
    }
    LOG_SPACE::GetLoggerIns("CLNT")->LogInfo() << "Data receive baes stoped. idx: " << instanceIdx_;
}

void CameraDecodedServiceInterfaceClientImpl::EmReportExec()
{
    const auto sleepInterval = std::chrono::milliseconds(5U);
    const uint8_t EM_REPORT_TIME_MAX = 3U;
    int count = 0;
    ara::core::Result<void> res;
    while (count < EM_REPORT_TIME_MAX) {
        res = execClient_.ReportExecutionState(ara::exec::ExecutionState::kRunning);
        if (res.HasValue()) {
            break;
        } else {
            std::this_thread::sleep_for(sleepInterval);
            count++;
        }
    }
    if (count == EM_REPORT_TIME_MAX) {
        LOG_SPACE::GetLoggerIns("CLNT")->LogError() << "EM report kRunning failed.";
    }
    return;
}

void CameraDecodedServiceInterfaceClientImpl::RegisterCameraPublishDecodedEventNotifyHandler(const cameraPublishDecodedEventHandlerType handler)
{
    if (proxyPtr_ == nullptr) {
        LOG_SPACE::GetLoggerIns("CLNT")->LogError() << "Failed to find the service instance.";
        return;
    }
    if (!handler) {
        LOG_SPACE::GetLoggerIns("CLNT")->LogError() << "Can't register a null handler. Otherwise, data will not be received.";
        return;
    }
    if (registerFlag_) {
        return;
    }
    auto NotifyCallback = [this, handler]() {
        (void)proxyPtr_->cameraPublishDecodedEvent.GetNewSamples([this, handler](
            const ara::com::SamplePtr<cameraPublishDecodedEventDataType const> ptr) {
            const auto& notifyData = ptr.Get();
            auto data = *notifyData;
            handler(data);
            PushCameraPublishDecodedEventDataToContainer(std::move(data));
            LOG_SPACE::GetLoggerIns("CLNT")->LogInfo() << "cameraPublishDecodedEvent: data received. instanceId: " << instanceIdx_;
        });
    };
    proxyPtr_->cameraPublishDecodedEvent.SetReceiveHandler([NotifyCallback]() { NotifyCallback(); });
    proxyPtr_->cameraPublishDecodedEvent.Subscribe(recvQSize_);
    EmReportExec();
    registerFlag_ = true;
    return;
}

void CameraDecodedServiceInterfaceClientImpl::PushCameraPublishDecodedEventDataToContainer(cameraPublishDecodedEventDataType&& data)
{
    RecvCameraPublishDecodedEventType ptr = std::make_shared<cameraPublishDecodedEventDataType>(std::forward<cameraPublishDecodedEventDataType>(data));
    cameraPublishDecodedEventContainer_.Push(std::move(ptr));
    cameraPublishDecodedEventCv_.notify_all();
    return;
}

RecvCameraPublishDecodedEventType CameraDecodedServiceInterfaceClientImpl::GetCameraPublishDecodedEventOneData(const uint32_t freshDataTime)
{
    if (!workFlag_) {
        LOG_SPACE::GetLoggerIns("CLNT")->LogError() << "Data receive got stopFlag signal.";
        return nullptr;
    }
    auto dataPtr = cameraPublishDecodedEventContainer_.GetOneData(freshDataTime);
    if (dataPtr == nullptr) {
        LOG_SPACE::GetLoggerIns("CLNT")->LogError() << "Get data is nullptr.";
        return nullptr;
    }
    LOG_SPACE::GetLoggerIns("CLNT")->LogInfo() << "Get one data successfully.";
    return *dataPtr;
}

RecvCameraPublishDecodedEventType CameraDecodedServiceInterfaceClientImpl::GetCameraPublishDecodedEventOneDataBlocking(const uint32_t blockTimeout)
{
    std::unique_lock<std::mutex> recvLk(cameraPublishDecodedEventMtx_);
    if (cameraPublishDecodedEventCv_.wait_for(recvLk, std::chrono::milliseconds(blockTimeout)) == std::cv_status::timeout) {
        LOG_SPACE::GetLoggerIns("CLNT")->LogError() << "No new data arrived since this api called. timeout(ms): " <<
            blockTimeout;
        return nullptr;
    }
    if (!workFlag_) {
        LOG_SPACE::GetLoggerIns("CLNT")->LogWarn() << "Data receive got stopFlag.";
        return nullptr;
    }
    auto dataPtr = cameraPublishDecodedEventContainer_.GetOneData();
    recvLk.unlock();
    if (dataPtr == nullptr) {
        LOG_SPACE::GetLoggerIns("CLNT")->LogError() << "Get one data in block mode is nullptr.";
        return nullptr;
    }
    LOG_SPACE::GetLoggerIns("CLNT")->LogInfo() << "Get one data in block mode successfully.";
    return *dataPtr;
}

std::vector<RecvCameraPublishDecodedEventType> CameraDecodedServiceInterfaceClientImpl::GetCameraPublishDecodedEventNdata(const size_t n)
{
    if (!workFlag_) {
        LOG_SPACE::GetLoggerIns("CLNT")->LogWarn() << "Data receive got stopFlag";
        return {};
    }

    auto result = cameraPublishDecodedEventContainer_.GetNdata(n);

    std::vector<RecvCameraPublishDecodedEventType> output;
    output.reserve(result.size());

    for (auto& it : result) {
        if (it != nullptr) {
            output.push_back(*it);
        }
    }
    if (output.size() < n) {
        LOG_SPACE::GetLoggerIns("CLNT")->LogWarn()
            << "Failed to obtain " << n << " data records, because the length of the received data is "<< output.size();
        return output;
    }
    LOG_SPACE::GetLoggerIns("CLNT")->LogInfo() << "Get " << n << " data successfully.";
    return output;
}
} /* namespace camera */
} /* namespace cam */
} /* namespace mdc */
