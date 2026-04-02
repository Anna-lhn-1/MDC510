/* *
 * Class: ChassisCommandServiceInterface client declaration
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * */

#ifndef ARA_CHASSISCMD_CHASSISCOMMANDSERVICEINTERFACECLIENT
#define ARA_CHASSISCMD_CHASSISCOMMANDSERVICEINTERFACECLIENT

#include <memory>
#include <vector>
#include <atomic>

#include "ara/chassis/impl_type_chassiscommandmsg.h"





namespace ara {
namespace chassiscmd {

using mdcEventHandlerType = std::function<void (ara::chassis::ChassisCommandMsg)>;
using mdcEventDataType = ara::chassis::ChassisCommandMsg;
using RecvMdcEventType = std::shared_ptr<mdcEventDataType>;
class ChassisCommandServiceInterfaceClient final {
public:
    ChassisCommandServiceInterfaceClient() = delete;
    explicit ChassisCommandServiceInterfaceClient(const uint32_t instanceId);
    virtual ~ChassisCommandServiceInterfaceClient();
    bool Init();
    void Stop();

    /* event relative */
    void RegisterMdcEventNotifyHandler(const mdcEventHandlerType handler);
    void MdcEventNotify();
    void MdcEventContainerClear();
    bool MdcEventContainerEmpty();
    RecvMdcEventType GetMdcEventOneData(const uint32_t freshDataTime = UINT32_MAX);
    RecvMdcEventType GetMdcEventOneDataBlocking(const uint32_t blockTimeout = UINT32_MAX);
    std::vector<RecvMdcEventType> GetMdcEventNdata(const size_t n);

    uint32_t GetRecvQSize() const;
    bool IsStop() const;
    uint32_t GetInstanceId() const;

    
private:
    class Impl;
    std::unique_ptr<Impl> pImpl_;
};
} /* namespace chassiscmd */
} /* namespace ara */

#endif