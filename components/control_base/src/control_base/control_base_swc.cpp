/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2022. All rights reserved.
 * Description: class swc
 */

#include "mdc/control_base/control_base_swc.h"

#include <cstring>
#include <fstream>
#include <climits>
#include <cstdlib>
#include <sys/stat.h>
#include <unistd.h>
#include "ara/rm/rm.h"
#include "mdc/control_base_logger.h"
#include "mdc/utility/mdc_yaml_node.h"
#include "driver/ascend_hal.h"
#include "mdc/control_base/chassiscommandserviceinterface_server.h"
#include "ara/chassiscmd/chassiscommandserviceinterface_skeleton.h"
#include "mdc/control_base/locationinfointf_client.h"
#include "mdc/control_base/planningresultintf_client.h"
#include "mdc/control_base/chassisreportserviceinterface_client.h"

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
namespace control_base {
using ara::core::String;
using LOG_SPACE = mdc::control_base::ControlBaseLogger;

ControlBaseSwC::ControlBaseSwC()
    : initFlag_(false),
      workFlag_(true),
      initHandler_(nullptr),
      stopHandler_(nullptr),
      identifier_("SWC"),
      loggerId_("SWC")
{}

ControlBaseSwC::~ControlBaseSwC()
{
    if (workFlag_) {
        Stop();
    }
}

bool ControlBaseSwC::Init()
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
    for (auto id : chassisCommandServiceInterfaceServerIdMap_) {
        auto resultToken = ara::chassiscmd::skeleton::ChassisCommandServiceInterfaceSkeleton::Preconstruct(
            ara::com::InstanceIdentifier(ara::core::StringView(std::to_string(id.second).c_str())),
            ara::com::MethodCallProcessingMode::kPoll);
        if (resultToken.HasValue()) {
            chassisCommandServiceInterfaceServerInsMap_[id.first] = std::make_shared<ChassisCommandServiceInterfaceServer>(id.second);
        } else {
            LOG_SPACE::GetLoggerIns("SWC")->LogError() << "Skeleton preconstruct Failed!";
            return false;
        }
        RETURN_IF_INIT_SERVICE_FAILED(
            (chassisCommandServiceInterfaceServerInsMap_[id.first]!= nullptr),
            "ChassisCommandServiceInterfaceSkeleton",
            id.second);
    }
    /* client agent */
    for (auto id : locationInfoIntfClientIdMap_) {
        locationInfoIntfClientInsMap_[id.first] = std::make_shared<LocationInfoIntfClient>(id.second);
        RETURN_IF_INIT_SERVICE_FAILED(
            (locationInfoIntfClientInsMap_[id.first]!= nullptr),
            "LocationInfoIntfProxy",
            id.second);
    }
    /* client agent */
    for (auto id : planningResultIntfClientIdMap_) {
        planningResultIntfClientInsMap_[id.first] = std::make_shared<PlanningResultIntfClient>(id.second);
        RETURN_IF_INIT_SERVICE_FAILED(
            (planningResultIntfClientInsMap_[id.first]!= nullptr),
            "PlanningResultIntfProxy",
            id.second);
    }
    /* client agent */
    for (auto id : chassisReportServiceInterfaceClientIdMap_) {
        chassisReportServiceInterfaceClientInsMap_[id.first] = std::make_shared<ChassisReportServiceInterfaceClient>(id.second);
        RETURN_IF_INIT_SERVICE_FAILED(
            (chassisReportServiceInterfaceClientInsMap_[id.first]!= nullptr),
            "ChassisReportServiceInterfaceProxy",
            id.second);
    }

    if ((initHandler_) && (!initHandler_())) {
        return false;
    }

    initFlag_ = true;
    return true;
}

void ControlBaseSwC::Stop()
{
    workFlag_ = false;
    /* server agent */
    for (auto id : chassisCommandServiceInterfaceServerIdMap_) {
        if (chassisCommandServiceInterfaceServerInsMap_[id.first]) {
            chassisCommandServiceInterfaceServerInsMap_[id.first]->Stop();
        } else {
            LOG_SPACE::GetLoggerIns("SWC")->LogError()<< "Cannot stop because " << id.first << " construction failed";
        }
    }

    /* client agent */
    for (auto id : locationInfoIntfClientIdMap_) {
        if (locationInfoIntfClientInsMap_[id.first]) {
            locationInfoIntfClientInsMap_[id.first]->Stop();
        } else {
            LOG_SPACE::GetLoggerIns("SWC")->LogError()<< "Cannot stop because " << id.first << " construction failed";
        }
    }
    for (auto id : planningResultIntfClientIdMap_) {
        if (planningResultIntfClientInsMap_[id.first]) {
            planningResultIntfClientInsMap_[id.first]->Stop();
        } else {
            LOG_SPACE::GetLoggerIns("SWC")->LogError()<< "Cannot stop because " << id.first << " construction failed";
        }
    }
    for (auto id : chassisReportServiceInterfaceClientIdMap_) {
        if (chassisReportServiceInterfaceClientInsMap_[id.first]) {
            chassisReportServiceInterfaceClientInsMap_[id.first]->Stop();
        } else {
            LOG_SPACE::GetLoggerIns("SWC")->LogError()<< "Cannot stop because " << id.first << " construction failed";
        }
    }

    if (stopHandler_) {
        stopHandler_();
    }
    return;
}


std::shared_ptr<ChassisCommandServiceInterfaceServer> ControlBaseSwC::GetChassisCommandServiceInterfaceServer(const ara::core::String& portName)
{
    std::lock_guard<std::mutex> lck(chassisCommandServiceInterfaceServerInsMapMtx_);
    if (chassisCommandServiceInterfaceServerInsMap_.find(portName) == chassisCommandServiceInterfaceServerInsMap_.end()) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << portName << "does not exist.";
        return nullptr;
    }
    if (!(chassisCommandServiceInterfaceServerInsMap_[portName]->Init())) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << portName << " init failed.";
        return nullptr;
    }
    return chassisCommandServiceInterfaceServerInsMap_[portName];
}
std::shared_ptr<LocationInfoIntfClient> ControlBaseSwC::GetLocationInfoIntfClient(const ara::core::String& portName)
{
    std::lock_guard<std::mutex> lck(locationInfoIntfClientInsMapMtx_);
    if (locationInfoIntfClientInsMap_.find(portName) == locationInfoIntfClientInsMap_.end()) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << portName << "does not exist.";
        return nullptr;
    }
    if (!(locationInfoIntfClientInsMap_[portName]->Init())) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << portName << " init failed.";
        return nullptr;
    }
    return locationInfoIntfClientInsMap_[portName];
}
std::shared_ptr<PlanningResultIntfClient> ControlBaseSwC::GetPlanningResultIntfClient(const ara::core::String& portName)
{
    std::lock_guard<std::mutex> lck(planningResultIntfClientInsMapMtx_);
    if (planningResultIntfClientInsMap_.find(portName) == planningResultIntfClientInsMap_.end()) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << portName << "does not exist.";
        return nullptr;
    }
    if (!(planningResultIntfClientInsMap_[portName]->Init())) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << portName << " init failed.";
        return nullptr;
    }
    return planningResultIntfClientInsMap_[portName];
}
std::shared_ptr<ChassisReportServiceInterfaceClient> ControlBaseSwC::GetChassisReportServiceInterfaceClient(const ara::core::String& portName)
{
    std::lock_guard<std::mutex> lck(chassisReportServiceInterfaceClientInsMapMtx_);
    if (chassisReportServiceInterfaceClientInsMap_.find(portName) == chassisReportServiceInterfaceClientInsMap_.end()) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << portName << "does not exist.";
        return nullptr;
    }
    if (!(chassisReportServiceInterfaceClientInsMap_[portName]->Init())) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << portName << " init failed.";
        return nullptr;
    }
    return chassisReportServiceInterfaceClientInsMap_[portName];
}

bool ControlBaseSwC::LoadConfig()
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

bool ControlBaseSwC::DoesFileExist(const ara::core::String& filePath)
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

bool ControlBaseSwC::IsDirType(const mode_t& fileMode)
{
    if (S_ISDIR(fileMode)) {
        return true;
    }
    return false;
}

bool ControlBaseSwC::ParsingInstanceId(const std::unique_ptr<MdcYamlNode>& config)
{
    if (!config->HasKeyValue("control_base")) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << "Cannot find control_base in config file!";
        return false;
    }
    auto swcConfig = (*(config.get()))["control_base"];
    /* server agent */
    if (!swcConfig.HasKeyValue("sendInstanceID")) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << "Cannot find sendInstanceID in config file!";
        return false;
    }
    swcConfig["sendInstanceID"]["ChassisCommandServiceInterface"].GetValue<std::vector<uint32_t>>(
        "instanceId", chassisCommandServiceInterfaceServerIdVec_);
    StableUnique(chassisCommandServiceInterfaceServerIdVec_);
    swcConfig["sendInstanceID"]["ChassisCommandServiceInterface"].GetValue<std::vector<std::string>>(
        "portName", chassisCommandServiceInterfaceServerPortVec_);
    StableUnique(chassisCommandServiceInterfaceServerPortVec_);
    if (chassisCommandServiceInterfaceServerIdVec_.size() != chassisCommandServiceInterfaceServerPortVec_.size()) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << "The port and instance mapping information is incorrect.";
        return false;
    }
    for (size_t i = 0; i < chassisCommandServiceInterfaceServerIdVec_.size(); ++i) {
        chassisCommandServiceInterfaceServerIdMap_[chassisCommandServiceInterfaceServerPortVec_[i]] = chassisCommandServiceInterfaceServerIdVec_[i];
    }

    /* client agent */
    if (!swcConfig.HasKeyValue("recvInstanceID")) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << "Cannot find recvInstanceID in config file!";
        return false;
    }
    swcConfig["recvInstanceID"]["LocationInfoIntf"].GetValue<std::vector<uint32_t>>(
        "instanceId", locationInfoIntfClientIdVec_);
    StableUnique(locationInfoIntfClientIdVec_);
    swcConfig["recvInstanceID"]["LocationInfoIntf"].GetValue<std::vector<std::string>>(
        "portName", locationInfoIntfClientPortVec_);
    StableUnique(locationInfoIntfClientPortVec_);
    if (locationInfoIntfClientIdVec_.size() != locationInfoIntfClientPortVec_.size()) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << "The port and instance mapping information is incorrect.";
        return false;
    }
    for (size_t i = 0; i < locationInfoIntfClientIdVec_.size(); ++i) {
        locationInfoIntfClientIdMap_[locationInfoIntfClientPortVec_[i]] = locationInfoIntfClientIdVec_[i];
    }
    swcConfig["recvInstanceID"]["PlanningResultIntf"].GetValue<std::vector<uint32_t>>(
        "instanceId", planningResultIntfClientIdVec_);
    StableUnique(planningResultIntfClientIdVec_);
    swcConfig["recvInstanceID"]["PlanningResultIntf"].GetValue<std::vector<std::string>>(
        "portName", planningResultIntfClientPortVec_);
    StableUnique(planningResultIntfClientPortVec_);
    if (planningResultIntfClientIdVec_.size() != planningResultIntfClientPortVec_.size()) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << "The port and instance mapping information is incorrect.";
        return false;
    }
    for (size_t i = 0; i < planningResultIntfClientIdVec_.size(); ++i) {
        planningResultIntfClientIdMap_[planningResultIntfClientPortVec_[i]] = planningResultIntfClientIdVec_[i];
    }
    swcConfig["recvInstanceID"]["ChassisReportServiceInterface"].GetValue<std::vector<uint32_t>>(
        "instanceId", chassisReportServiceInterfaceClientIdVec_);
    StableUnique(chassisReportServiceInterfaceClientIdVec_);
    swcConfig["recvInstanceID"]["ChassisReportServiceInterface"].GetValue<std::vector<std::string>>(
        "portName", chassisReportServiceInterfaceClientPortVec_);
    StableUnique(chassisReportServiceInterfaceClientPortVec_);
    if (chassisReportServiceInterfaceClientIdVec_.size() != chassisReportServiceInterfaceClientPortVec_.size()) {
        LOG_SPACE::GetLoggerIns("SWC")->LogError() << "The port and instance mapping information is incorrect.";
        return false;
    }
    for (size_t i = 0; i < chassisReportServiceInterfaceClientIdVec_.size(); ++i) {
        chassisReportServiceInterfaceClientIdMap_[chassisReportServiceInterfaceClientPortVec_[i]] = chassisReportServiceInterfaceClientIdVec_[i];
    }
    return true;
}
}  /* namespace control_base */
}  /* namespace mdc */