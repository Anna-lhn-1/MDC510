/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * Description: class swc
 */

#include "mdc/chassisswc/chassisswc_swc.h"

#include <cstring>
#include <fstream>
#include <climits>
#include <cstdlib>
#include <sys/stat.h>
#include <unistd.h>
#include "ara/rm/rm.h"
#include "mdc/chassisswc_logger.h"
#include "mdc/utility/mdc_yaml_node.h"
#include "driver/ascend_hal.h"
#include "mdc/chassisswc/chassisreportserviceinterface_server.h"
#include "ara/chassis/chassisreportserviceinterface_skeleton.h"
#include "mdc/chassisswc/chassiscommandserviceinterface_client.h"

#define RETURN_IF_ERROR(ret, str) \
if (!(ret)) { \
    LOG_SPACE::GetLoggerIns("SWC")->LogError() << "Cannot find " << (str) << " in Config File!"; \
    return (HAF_ERROR); \
}

#define COUT_IF_ERROR(ret, str) \
if (!(ret)) { \
    LOG_SPACE::GetLoggerIns("SWC")->LogError() << "Cannot find " << (str) << " in Config File!"; \
    return (HAF_ERROR); \
}

#define RETURN_IF_INIT_SERVICE_FAILED(ret, str, id) \
if (!(ret)) { \
    LOG_SPACE::GetLoggerIns("SWC")->LogError() << (str) << " create failed, instance ID: " << (id); \
    return false; \
}

namespace {
    /**
     * @brief 删除重复元素, 剩余元素相对位置不变
     *
     */
    template <class T>
    void StableUnique(ara::core::Vector<T>& vv)
    {
        std::unordered_map<T, bool> flag;
        for (auto it = vv.begin(); it != vv.end();) {
            if (!flag[*it]) {
                flag[*it] = true;
                ++it;
            } else {
                it = vv.erase(it);
            }
        }
    }

    /**
     * @brief 将pod数据类型装换为string以便于打印
     *
     */
    template <class T>
    ara::core::String Vec2Str(const ara::core::Vector<T>& vec)
    {
        static_assert(std::is_pod<T>::value, "Template T must be plain old data (POD) type");
        std::ostringstream oss;
        if (!vec.empty()) {
            std::copy(vec.begin(), vec.end() - 1, std::ostream_iterator<T>(oss, ", "));
            oss << vec.back();
        }
        return oss.str();
    }
}

namespace mdc {
namespace chassisswc {
using ara::core::String;
using LOG_SPACE = mdc::chassisswc::ChassisswcLogger;

ChassisswcSwC::ChassisswcSwC()
    : initFlag_(false),
      workFlag_(true),
      initHandler_(nullptr),
      stopHandler_(nullptr),
      identifier_("SWC"),
      loggerId_("SWC")
{}

ChassisswcSwC::~ChassisswcSwC()
{
    if (workFlag_) {
        Stop();
    }
}

bool ChassisswcSwC::Init()
{
    
    if (initFlag_) {
        LOG_SPACE::GetLoggerIns("SWC")->LogWarn()<< "Service has been initialized";
        return false;
    }

    if (!LoadConfig()) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << "Load config failed. Program will now exit.";
        return false;
    }

    BuffCfg bufCfg{};
    const int32_t halRet = halBuffInit(&bufCfg);
    if ((DRV_ERROR_NONE != halRet) && (DRV_ERROR_REPEATED_INIT != halRet)) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << "Hal buffer init failed, hal error code: " << halRet;
        return false;
    }

    if (!ara::rm::RegisterHisiResource()) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << "Register process to RM failed! Check if RM has been started.";
        return false;
    }
    /* server agent */
    for (auto id : chassisReportServiceInterfaceServerIdMap_) {
        auto resultToken = ara::chassis::skeleton::ChassisReportServiceInterfaceSkeleton::Preconstruct(
            ara::com::InstanceIdentifier(ara::core::StringView(std::to_string(id.second).c_str())),
            ara::com::MethodCallProcessingMode::kPoll);
        if (resultToken.HasValue()) {
            chassisReportServiceInterfaceServerInsMap_[id.first] = std::make_shared<ChassisReportServiceInterfaceServer>(id.second);
        } else {
            LOG_SPACE::GetLoggerIns("SWC")->LogError() << "Skeleton preconstruct Failed!";
            return false;
        }
        RETURN_IF_INIT_SERVICE_FAILED(
            (chassisReportServiceInterfaceServerInsMap_[id.first]!= nullptr),
            "ChassisReportServiceInterfaceSkeleton",
            id.second);
    }
    /* client agent */
    for (auto id : chassisCommandServiceInterfaceClientIdMap_) {
        chassisCommandServiceInterfaceClientInsMap_[id.first] = std::make_shared<ChassisCommandServiceInterfaceClient>(id.second);
        RETURN_IF_INIT_SERVICE_FAILED(
            (chassisCommandServiceInterfaceClientInsMap_[id.first]!= nullptr),
            "ChassisCommandServiceInterfaceProxy",
            id.second);
    }

    if ((initHandler_) && (!initHandler_())) {
        return false;
    }

    initFlag_ = true;
    return true;
}

void ChassisswcSwC::Stop()
{
    workFlag_ = false;
    /* server agent */
    for (auto id : chassisReportServiceInterfaceServerIdMap_) {
        if (chassisReportServiceInterfaceServerInsMap_[id.first]) {
            chassisReportServiceInterfaceServerInsMap_[id.first]->Stop();
        } else {
            LOG_SPACE::GetLoggerIns("SWC")->LogError()<< "Cannot stop because " << id.first << " construction failed";
        }
    }

    /* client agent */
    for (auto id : chassisCommandServiceInterfaceClientIdMap_) {
        if (chassisCommandServiceInterfaceClientInsMap_[id.first]) {
            chassisCommandServiceInterfaceClientInsMap_[id.first]->Stop();
        } else {
            LOG_SPACE::GetLoggerIns("SWC")->LogError()<< "Cannot stop because " << id.first << " construction failed";
        }
    }

    if (stopHandler_) {
        stopHandler_();
    }
    return;
}


std::shared_ptr<ChassisReportServiceInterfaceServer> ChassisswcSwC::GetChassisReportServiceInterfaceServer(const ara::core::String& portName)
{
    std::lock_guard<std::mutex> lck(chassisReportServiceInterfaceServerInsMapMtx_);
    if (chassisReportServiceInterfaceServerInsMap_.find(portName) == chassisReportServiceInterfaceServerInsMap_.end()) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << portName << "does not exist.";
        return nullptr;
    }
    if (!(chassisReportServiceInterfaceServerInsMap_[portName]->Init())) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << portName << " init failed.";
        return nullptr;
    }
    return chassisReportServiceInterfaceServerInsMap_[portName];
}
std::shared_ptr<ChassisCommandServiceInterfaceClient> ChassisswcSwC::GetChassisCommandServiceInterfaceClient(const ara::core::String& portName)
{
    std::lock_guard<std::mutex> lck(chassisCommandServiceInterfaceClientInsMapMtx_);
    if (chassisCommandServiceInterfaceClientInsMap_.find(portName) == chassisCommandServiceInterfaceClientInsMap_.end()) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << portName << "does not exist.";
        return nullptr;
    }
    if (!(chassisCommandServiceInterfaceClientInsMap_[portName]->Init())) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << portName << " init failed.";
        return nullptr;
    }
    return chassisCommandServiceInterfaceClientInsMap_[portName];
}

bool ChassisswcSwC::LoadConfig()
{
    /* 通过环境变量获取配置文件路径 */
    char* path = secure_getenv("CM_CONFIG_FILE_PATH");
    if (path == nullptr) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << "Empty process config path!";
        return false;
    }
    char fileRealPath[PATH_MAX + 1] = {0};
    if (realpath(path, &fileRealPath[0]) == nullptr) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << "Invalid process config path!";
        return false;
    }

    configFile_ = path;
    configFile_ += "/scfi_mapping.yaml";

    /* 配置文件路径为空或非yaml文件 */
    if (configFile_.empty()) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << "config path must be a valid yaml file!";
        return false;
    }

    if (!DoesFileExist(configFile_)) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << configFile_ << " does not exist.";
        return false;
    }

    auto config = std::make_unique<MdcYamlNode>(configFile_);
    if (!config->GetValue<std::string>("identifier", identifier_)) {
        LOG_SPACE::GetLoggerIns("SWC")->LogWarn() << "Warning: swc identifier not specified, use default config.";
    }

    if (!ParsingInstanceId(config)) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << "Failed to parse instance id!";
        return false;
    }
    return true;
}

bool ChassisswcSwC::DoesFileExist(const ara::core::String& filePath)
{
    struct stat fileInfo = {};
    if (memset_s(&fileInfo, sizeof(fileInfo), 0, sizeof(fileInfo)) != 0) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << "DoesFileExist Initialization of fileInfo failed.";
        return false;
    }
    if (lstat(filePath.c_str(), &fileInfo) != 0) {
        return false;
    }
    if (!IsDirType(fileInfo.st_mode)) {
        return true;
    }
    return false;
}

bool ChassisswcSwC::IsDirType(const mode_t& fileMode)
{
    if (S_ISDIR(fileMode)) {
        return true;
    }
    return false;
}

bool ChassisswcSwC::ParsingInstanceId(const std::unique_ptr<MdcYamlNode>& config)
{
    if (!config->HasKeyValue("chassisswc")) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << "Cannot find chassisswc in config file!";
        return false;
    }
    auto swcConfig = (*(config.get()))["chassisswc"];
    /* server agent */
    if (!swcConfig.HasKeyValue("sendInstanceID")) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << "Cannot find sendInstanceID in config file!";
        return false;
    }
    swcConfig["sendInstanceID"]["ChassisReportServiceInterface"].GetValue<std::vector<uint32_t>>(
        "instanceId", chassisReportServiceInterfaceServerIdVec_);
    StableUnique(chassisReportServiceInterfaceServerIdVec_);
    swcConfig["sendInstanceID"]["ChassisReportServiceInterface"].GetValue<std::vector<std::string>>(
        "portName", chassisReportServiceInterfaceServerPortVec_);
    StableUnique(chassisReportServiceInterfaceServerPortVec_);
    if (chassisReportServiceInterfaceServerIdVec_.size() != chassisReportServiceInterfaceServerPortVec_.size()) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << "The port and instance mapping information is incorrect.";
        return false;
    }
    for (size_t i = 0; i < chassisReportServiceInterfaceServerIdVec_.size(); ++i) {
        chassisReportServiceInterfaceServerIdMap_[chassisReportServiceInterfaceServerPortVec_[i]] = chassisReportServiceInterfaceServerIdVec_[i];
    }

    /* client agent */
    if (!swcConfig.HasKeyValue("recvInstanceID")) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << "Cannot find recvInstanceID in config file!";
        return false;
    }
    swcConfig["recvInstanceID"]["ChassisCommandServiceInterface"].GetValue<std::vector<uint32_t>>(
        "instanceId", chassisCommandServiceInterfaceClientIdVec_);
    StableUnique(chassisCommandServiceInterfaceClientIdVec_);
    swcConfig["recvInstanceID"]["ChassisCommandServiceInterface"].GetValue<std::vector<std::string>>(
        "portName", chassisCommandServiceInterfaceClientPortVec_);
    StableUnique(chassisCommandServiceInterfaceClientPortVec_);
    if (chassisCommandServiceInterfaceClientIdVec_.size() != chassisCommandServiceInterfaceClientPortVec_.size()) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << "The port and instance mapping information is incorrect.";
        return false;
    }
    for (size_t i = 0; i < chassisCommandServiceInterfaceClientIdVec_.size(); ++i) {
        chassisCommandServiceInterfaceClientIdMap_[chassisCommandServiceInterfaceClientPortVec_[i]] = chassisCommandServiceInterfaceClientIdVec_[i];
    }
    return true;
}
}  /* namespace chassisswc */
}  /* namespace mdc */