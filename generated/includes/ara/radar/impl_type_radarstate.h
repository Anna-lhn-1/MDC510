/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_RADAR_IMPL_TYPE_RADARSTATE_H
#define ARA_RADAR_IMPL_TYPE_RADARSTATE_H

#include <cfloat>
#include <cmath>
#include "impl_type_uint8.h"
#include "impl_type_uint16.h"
#include "impl_type_float.h"

namespace ara {
namespace radar {
struct RadarState {
    ::UInt8 sensorId{ 0U };
    ::UInt8 nvmReadStatus{ 0U };
    ::UInt8 nvmWriteStatus{ 0U };
    ::UInt8 persistentError{ 0U };
    ::UInt8 temporaryError{ 0U };
    ::UInt8 interferenceError{ 0U };
    ::UInt8 temperatureError{ 0U };
    ::UInt8 voltageError{ 0U };
    ::UInt16 maxDistance{ 0U };
    ::UInt8 sortIndex{ 0U };
    ::UInt8 radarPower{ 0U };
    ::UInt8 ctrlRelay{ 0U };
    ::UInt8 outputType{ 0U };
    ::UInt8 sendQuality{ 0U };
    ::UInt8 sendExtinfo{ 0U };
    ::UInt8 motionRxState{ 0U };
    ::UInt8 rcsThreshold{ 0U };
    ::UInt8 blockError{ 0U };
    ::UInt8 broadcastError{ 0U };
    ::UInt8 electricAxisError{ 0U };
    ::UInt8 configError{ 0U };
    ::UInt8 calibrationError{ 0U };
    ::UInt8 connectorDirection{ 0U };
    ::UInt8 can0WorkMode{ 0U };
    ::UInt8 can1WorkMode{ 0U };
    ::UInt8 dualCanMode{ 0U };
    ::UInt8 timmingMode{ 0U };
    ::UInt8 powerMode{ 0U };
    ::UInt8 performanceMode{ 0U };
    ::UInt8 radarPosition{ 0U };
    ::UInt8 hwError{ 0U };
    ::UInt8 modulationStatus{ 0U };
    ::UInt8 failureFlag{ 0U };
    ::UInt8 sleepSig{ 0U };
    ::Float objAziAngleCalib{ 0.0F };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(sensorId);
        fun(nvmReadStatus);
        fun(nvmWriteStatus);
        fun(persistentError);
        fun(temporaryError);
        fun(interferenceError);
        fun(temperatureError);
        fun(voltageError);
        fun(maxDistance);
        fun(sortIndex);
        fun(radarPower);
        fun(ctrlRelay);
        fun(outputType);
        fun(sendQuality);
        fun(sendExtinfo);
        fun(motionRxState);
        fun(rcsThreshold);
        fun(blockError);
        fun(broadcastError);
        fun(electricAxisError);
        fun(configError);
        fun(calibrationError);
        fun(connectorDirection);
        fun(can0WorkMode);
        fun(can1WorkMode);
        fun(dualCanMode);
        fun(timmingMode);
        fun(powerMode);
        fun(performanceMode);
        fun(radarPosition);
        fun(hwError);
        fun(modulationStatus);
        fun(failureFlag);
        fun(sleepSig);
        fun(objAziAngleCalib);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(sensorId);
        fun(nvmReadStatus);
        fun(nvmWriteStatus);
        fun(persistentError);
        fun(temporaryError);
        fun(interferenceError);
        fun(temperatureError);
        fun(voltageError);
        fun(maxDistance);
        fun(sortIndex);
        fun(radarPower);
        fun(ctrlRelay);
        fun(outputType);
        fun(sendQuality);
        fun(sendExtinfo);
        fun(motionRxState);
        fun(rcsThreshold);
        fun(blockError);
        fun(broadcastError);
        fun(electricAxisError);
        fun(configError);
        fun(calibrationError);
        fun(connectorDirection);
        fun(can0WorkMode);
        fun(can1WorkMode);
        fun(dualCanMode);
        fun(timmingMode);
        fun(powerMode);
        fun(performanceMode);
        fun(radarPosition);
        fun(hwError);
        fun(modulationStatus);
        fun(failureFlag);
        fun(sleepSig);
        fun(objAziAngleCalib);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("sensorId", sensorId);
        fun("nvmReadStatus", nvmReadStatus);
        fun("nvmWriteStatus", nvmWriteStatus);
        fun("persistentError", persistentError);
        fun("temporaryError", temporaryError);
        fun("interferenceError", interferenceError);
        fun("temperatureError", temperatureError);
        fun("voltageError", voltageError);
        fun("maxDistance", maxDistance);
        fun("sortIndex", sortIndex);
        fun("radarPower", radarPower);
        fun("ctrlRelay", ctrlRelay);
        fun("outputType", outputType);
        fun("sendQuality", sendQuality);
        fun("sendExtinfo", sendExtinfo);
        fun("motionRxState", motionRxState);
        fun("rcsThreshold", rcsThreshold);
        fun("blockError", blockError);
        fun("broadcastError", broadcastError);
        fun("electricAxisError", electricAxisError);
        fun("configError", configError);
        fun("calibrationError", calibrationError);
        fun("connectorDirection", connectorDirection);
        fun("can0WorkMode", can0WorkMode);
        fun("can1WorkMode", can1WorkMode);
        fun("dualCanMode", dualCanMode);
        fun("timmingMode", timmingMode);
        fun("powerMode", powerMode);
        fun("performanceMode", performanceMode);
        fun("radarPosition", radarPosition);
        fun("hwError", hwError);
        fun("modulationStatus", modulationStatus);
        fun("failureFlag", failureFlag);
        fun("sleepSig", sleepSig);
        fun("objAziAngleCalib", objAziAngleCalib);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("sensorId", sensorId);
        fun("nvmReadStatus", nvmReadStatus);
        fun("nvmWriteStatus", nvmWriteStatus);
        fun("persistentError", persistentError);
        fun("temporaryError", temporaryError);
        fun("interferenceError", interferenceError);
        fun("temperatureError", temperatureError);
        fun("voltageError", voltageError);
        fun("maxDistance", maxDistance);
        fun("sortIndex", sortIndex);
        fun("radarPower", radarPower);
        fun("ctrlRelay", ctrlRelay);
        fun("outputType", outputType);
        fun("sendQuality", sendQuality);
        fun("sendExtinfo", sendExtinfo);
        fun("motionRxState", motionRxState);
        fun("rcsThreshold", rcsThreshold);
        fun("blockError", blockError);
        fun("broadcastError", broadcastError);
        fun("electricAxisError", electricAxisError);
        fun("configError", configError);
        fun("calibrationError", calibrationError);
        fun("connectorDirection", connectorDirection);
        fun("can0WorkMode", can0WorkMode);
        fun("can1WorkMode", can1WorkMode);
        fun("dualCanMode", dualCanMode);
        fun("timmingMode", timmingMode);
        fun("powerMode", powerMode);
        fun("performanceMode", performanceMode);
        fun("radarPosition", radarPosition);
        fun("hwError", hwError);
        fun("modulationStatus", modulationStatus);
        fun("failureFlag", failureFlag);
        fun("sleepSig", sleepSig);
        fun("objAziAngleCalib", objAziAngleCalib);
    }

    friend bool operator==(const ::ara::radar::RadarState& lhs, const ::ara::radar::RadarState& rhs) noexcept
    {
        return (lhs.sensorId == rhs.sensorId) && (lhs.nvmReadStatus == rhs.nvmReadStatus) && (lhs.nvmWriteStatus == rhs.nvmWriteStatus) && (lhs.persistentError == rhs.persistentError) && (lhs.temporaryError == rhs.temporaryError) && (lhs.interferenceError == rhs.interferenceError) && (lhs.temperatureError == rhs.temperatureError) && (lhs.voltageError == rhs.voltageError) && (lhs.maxDistance == rhs.maxDistance) && (lhs.sortIndex == rhs.sortIndex) && (lhs.radarPower == rhs.radarPower) && (lhs.ctrlRelay == rhs.ctrlRelay) && (lhs.outputType == rhs.outputType) && (lhs.sendQuality == rhs.sendQuality) && (lhs.sendExtinfo == rhs.sendExtinfo) && (lhs.motionRxState == rhs.motionRxState) && (lhs.rcsThreshold == rhs.rcsThreshold) && (lhs.blockError == rhs.blockError) && (lhs.broadcastError == rhs.broadcastError) && (lhs.electricAxisError == rhs.electricAxisError) && (lhs.configError == rhs.configError) && (lhs.calibrationError == rhs.calibrationError) && (lhs.connectorDirection == rhs.connectorDirection) && (lhs.can0WorkMode == rhs.can0WorkMode) && (lhs.can1WorkMode == rhs.can1WorkMode) && (lhs.dualCanMode == rhs.dualCanMode) && (lhs.timmingMode == rhs.timmingMode) && (lhs.powerMode == rhs.powerMode) && (lhs.performanceMode == rhs.performanceMode) && (lhs.radarPosition == rhs.radarPosition) && (lhs.hwError == rhs.hwError) && (lhs.modulationStatus == rhs.modulationStatus) && (lhs.failureFlag == rhs.failureFlag) && (lhs.sleepSig == rhs.sleepSig) && (fabs(static_cast<double>(lhs.objAziAngleCalib - rhs.objAziAngleCalib)) < DBL_EPSILON);
    }
};
} // namespace radar
} // namespace ara


#endif // ARA_RADAR_IMPL_TYPE_RADARSTATE_H
