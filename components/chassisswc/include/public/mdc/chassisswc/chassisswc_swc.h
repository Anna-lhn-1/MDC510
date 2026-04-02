/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * Description: class swc
 */

#ifndef MDC_CHASSISSWCSWC_H
#define MDC_CHASSISSWCSWC_H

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
namespace chassis {
class ChassisReportServiceInterfaceServer;
}
}
namespace ara {
namespace chassiscmd {
class ChassisCommandServiceInterfaceClient;
}
}
namespace mdc {
namespace chassisswc {
namespace {
using ara::chassis::ChassisReportServiceInterfaceServer;
using ara::chassiscmd::ChassisCommandServiceInterfaceClient;
using InitHandleType = std::function<bool()>;
using StopHandleType = std::function<void()>;
}

class ChassisswcSwC {
public:
    explicit ChassisswcSwC();

    virtual ~ChassisswcSwC();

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

    ara::core::Vector<std::string> GetChassisReportServiceInterfaceServerVec()
    {
        std::lock_guard<std::mutex> lck(chassisReportServiceInterfaceServerPortVecMtx_);
        return chassisReportServiceInterfaceServerPortVec_;
    }
    ara::core::Vector<std::string> GetChassisCommandServiceInterfaceClientVec()
    {
        std::lock_guard<std::mutex> lck(chassisCommandServiceInterfaceClientPortVecMtx_);
        return chassisCommandServiceInterfaceClientPortVec_;
    }
    

    std::shared_ptr<ChassisReportServiceInterfaceServer> GetChassisReportServiceInterfaceServer(const ara::core::String& portName);
    std::shared_ptr<ChassisCommandServiceInterfaceClient> GetChassisCommandServiceInterfaceClient(const ara::core::String& portName);
    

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
    ara::core::Vector<uint32_t> chassisReportServiceInterfaceServerIdVec_;
    ara::core::Vector<std::string> chassisReportServiceInterfaceServerPortVec_;
    std::mutex chassisReportServiceInterfaceServerPortVecMtx_;
    ara::core::Map<std::string, uint32_t> chassisReportServiceInterfaceServerIdMap_;
    ara::core::Map<std::string, std::shared_ptr<ChassisReportServiceInterfaceServer>> chassisReportServiceInterfaceServerInsMap_;
    std::mutex chassisReportServiceInterfaceServerInsMapMtx_;
    /* client agent */
    ara::core::Vector<uint32_t> chassisCommandServiceInterfaceClientIdVec_;
    ara::core::Vector<std::string> chassisCommandServiceInterfaceClientPortVec_;
    std::mutex chassisCommandServiceInterfaceClientPortVecMtx_;
    ara::core::Map<std::string, uint32_t> chassisCommandServiceInterfaceClientIdMap_;
    ara::core::Map<std::string, std::shared_ptr<ChassisCommandServiceInterfaceClient>> chassisCommandServiceInterfaceClientInsMap_;
    std::mutex chassisCommandServiceInterfaceClientInsMapMtx_;

};
}  /* namespace chassisswc */
}  /* namespace mdc */

#endif  /* MDC_CHASSISSWCSWC_H */