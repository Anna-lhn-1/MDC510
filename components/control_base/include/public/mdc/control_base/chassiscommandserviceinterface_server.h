/* *
 * Class: ChassisCommandServiceInterface server declaration
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * */
#ifndef ARA_CHASSISCMD_CHASSISCOMMANDSERVICEINTERFACESERVER
#define ARA_CHASSISCMD_CHASSISCOMMANDSERVICEINTERFACESERVER
#include <memory>

#include "ara/chassis/impl_type_chassiscommandmsg.h"





namespace ara {
namespace chassiscmd {

using mdcEventDataType = ara::chassis::ChassisCommandMsg;
using SendMdcEventType = std::shared_ptr<mdcEventDataType>;


class ChassisCommandServiceInterfaceServer final {
public:
    ChassisCommandServiceInterfaceServer() = delete;

    explicit ChassisCommandServiceInterfaceServer(const uint32_t id);

    virtual ~ChassisCommandServiceInterfaceServer();

    bool Init();

    void Stop();

    bool IsStop() const;

    uint32_t GetInstanceId() const;

    /* event relative */
    bool SendMdcEventData(const SendMdcEventType& data);
    void ClearMdcEventContainer();
    
    

private:
    class Impl;
    std::unique_ptr<Impl> pImpl_;
};
} /* namespace chassiscmd */
} /* namespace ara */

#endif