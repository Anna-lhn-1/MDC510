/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * Description: class swc
 */

#ifndef MDC_CONTROLBASESWC_H
#define MDC_CONTROLBASESWC_H

#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <memory>
#include <atomic>
#include <mutex>
#include <sys/types.h>

#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "ara/core/map.h"

namespace mdc {
class MdcYamlNode;
}

namespace ara {
namespace chassiscmd {
class ChassisCommandServiceInterfaceServer;
}
}
namespace adsfi {
class LocationInfoIntfClient;
}
namespace adsfi {
class PlanningResultIntfClient;
}
namespace ara {
namespace chassis {
class ChassisReportServiceInterfaceClient;
}
}
namespace mdc {
namespace control_base {
namespace {
using ara::chassiscmd::ChassisCommandServiceInterfaceServer;
using adsfi::LocationInfoIntfClient;
using adsfi::PlanningResultIntfClient;
using ara::chassis::ChassisReportServiceInterfaceClient;
using InitHandleType = std::function<bool()>;
using StopHandleType = std::function<void()>;
}

class ControlBaseSwC {
public:
    explicit ControlBaseSwC();

    virtual ~ControlBaseSwC();

    bool Init();

    void Stop();

    inline void SetInitCallback(InitHandleType handler)
    {
        initHandler_ = handler;
    }

    inline void SetStopCallback(StopHandleType handler)
    {
        stopHandler_ = handler;
    }

    inline bool IsStop() const
    {
        return !workFlag_;
    }

    ara::core::Vector<std::string> GetChassisCommandServiceInterfaceServerVec()
    {
        std::lock_guard<std::mutex> lck(chassisCommandServiceInterfaceServerPortVecMtx_);
        return chassisCommandServiceInterfaceServerPortVec_;
    }
    ara::core::Vector<std::string> GetLocationInfoIntfClientVec()
    {
        std::lock_guard<std::mutex> lck(locationInfoIntfClientPortVecMtx_);
        return locationInfoIntfClientPortVec_;
    }
    ara::core::Vector<std::string> GetPlanningResultIntfClientVec()
    {
        std::lock_guard<std::mutex> lck(planningResultIntfClientPortVecMtx_);
        return planningResultIntfClientPortVec_;
    }
    ara::core::Vector<std::string> GetChassisReportServiceInterfaceClientVec()
    {
        std::lock_guard<std::mutex> lck(chassisReportServiceInterfaceClientPortVecMtx_);
        return chassisReportServiceInterfaceClientPortVec_;
    }
    

    std::shared_ptr<ChassisCommandServiceInterfaceServer> GetChassisCommandServiceInterfaceServer(const ara::core::String& portName);
    std::shared_ptr<LocationInfoIntfClient> GetLocationInfoIntfClient(const ara::core::String& portName);
    std::shared_ptr<PlanningResultIntfClient> GetPlanningResultIntfClient(const ara::core::String& portName);
    std::shared_ptr<ChassisReportServiceInterfaceClient> GetChassisReportServiceInterfaceClient(const ara::core::String& portName);
    

private:
    /**
     * @brief 加载instanceID等初始化配置
     *
     */
    bool LoadConfig();

    /**
     * @brief 解析swc管理的interface的instanceID信息
     *
     */
    bool ParsingInstanceId(const std::unique_ptr<MdcYamlNode>& config);

    /**
     * @brief 判断文件是否存在
     *
     */
    bool DoesFileExist(const ara::core::String& filePath);
    bool IsDirType(const mode_t& fileMode);

private:
    /* 初始化标识, 防止多次初始化 */
    std::atomic<bool> initFlag_;

    /* 工作标识 */
    std::atomic<bool> workFlag_;

    /* init回调函数 */
    InitHandleType initHandler_{nullptr};

    /* stop回调函数 */
    StopHandleType stopHandler_{nullptr};

    /* 参数文件路径 */
    ara::core::String configFile_{};

    /* swc标识符 */
    ara::core::String identifier_{};

    /* logger描述符 */
    ara::core::String loggerId_{};
    /* server agent */
    ara::core::Vector<uint32_t> chassisCommandServiceInterfaceServerIdVec_;
    ara::core::Vector<std::string> chassisCommandServiceInterfaceServerPortVec_;
    std::mutex chassisCommandServiceInterfaceServerPortVecMtx_;
    ara::core::Map<std::string, uint32_t> chassisCommandServiceInterfaceServerIdMap_;
    ara::core::Map<std::string, std::shared_ptr<ChassisCommandServiceInterfaceServer>> chassisCommandServiceInterfaceServerInsMap_;
    std::mutex chassisCommandServiceInterfaceServerInsMapMtx_;
    /* client agent */
    ara::core::Vector<uint32_t> locationInfoIntfClientIdVec_;
    ara::core::Vector<std::string> locationInfoIntfClientPortVec_;
    std::mutex locationInfoIntfClientPortVecMtx_;
    ara::core::Map<std::string, uint32_t> locationInfoIntfClientIdMap_;
    ara::core::Map<std::string, std::shared_ptr<LocationInfoIntfClient>> locationInfoIntfClientInsMap_;
    std::mutex locationInfoIntfClientInsMapMtx_;
    /* client agent */
    ara::core::Vector<uint32_t> planningResultIntfClientIdVec_;
    ara::core::Vector<std::string> planningResultIntfClientPortVec_;
    std::mutex planningResultIntfClientPortVecMtx_;
    ara::core::Map<std::string, uint32_t> planningResultIntfClientIdMap_;
    ara::core::Map<std::string, std::shared_ptr<PlanningResultIntfClient>> planningResultIntfClientInsMap_;
    std::mutex planningResultIntfClientInsMapMtx_;
    /* client agent */
    ara::core::Vector<uint32_t> chassisReportServiceInterfaceClientIdVec_;
    ara::core::Vector<std::string> chassisReportServiceInterfaceClientPortVec_;
    std::mutex chassisReportServiceInterfaceClientPortVecMtx_;
    ara::core::Map<std::string, uint32_t> chassisReportServiceInterfaceClientIdMap_;
    ara::core::Map<std::string, std::shared_ptr<ChassisReportServiceInterfaceClient>> chassisReportServiceInterfaceClientInsMap_;
    std::mutex chassisReportServiceInterfaceClientInsMapMtx_;

};
}  /* namespace control_base */
}  /* namespace mdc */

#endif  /* MDC_CONTROLBASESWC_H */