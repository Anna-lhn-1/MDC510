/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CHASSIS9000_IMPL_TYPE_THROTTLEINFO_H
#define ARA_CHASSIS9000_IMPL_TYPE_THROTTLEINFO_H

#include "ara/chassis9000/impl_type_float32withvalid.h"
#include "ara/chassis9000/impl_type_uint8withvalid.h"
#include "impl_type_uint8.h"
#include "impl_type_int32.h"

namespace ara {
namespace chassis9000 {
struct ThrottleInfo {
    ::ara::chassis9000::Float32WithValid throttlePedal;
    ::ara::chassis9000::Float32WithValid throttlePedalRate;
    ::ara::chassis9000::Uint8WithValid driverOverride;
    ::ara::chassis9000::Float32WithValid driveTorque;
    ::ara::chassis9000::Float32WithValid driveTorqueMax;
    ::ara::chassis9000::Float32WithValid driveTorqueMin;
    ::ara::chassis9000::Float32WithValid driverDesiredTorque;
    ::ara::chassis9000::Float32WithValid engineSpeed;
    ::ara::chassis9000::Float32WithValid motorSpeed;
    ::ara::chassis9000::Uint8WithValid powerTrainReady;
    ::UInt8 driveTorqueCtrlAvl{ 0U };
    ::UInt8 driveTorqueActv{ 0U };
    ::UInt8 vcuAbortFbk{ 0U };
    ::ara::chassis9000::Float32WithValid fuelRange;
    ::ara::chassis9000::Float32WithValid socHighVoltBattery;
    ::ara::chassis9000::Float32WithValid sohHighVoltBattery;
    ::ara::chassis9000::Float32WithValid socLowVoltBattery;
    ::ara::chassis9000::Float32WithValid sohLowVoltBattery;
    ::UInt8 vcuStatus{ 0U };
    ::UInt8 personalMode{ 0U };
    ::UInt8 commandFault{ 0U };
    ::Int32 faultCode{ 0 };
    ::ara::chassis9000::Float32WithValid frontMotorSpeed;
    ::ara::chassis9000::Float32WithValid frontAxleActualTorque;
    ::ara::chassis9000::Float32WithValid rearMotorSpeed;
    ::ara::chassis9000::Float32WithValid rearAxleActualTorque;
    ::UInt8 trailerStatus{ 0U };
    ::UInt8 throttleWorkMode{ 0U };
    ::ara::chassis9000::Float32WithValid throttleActualPedal;
    ::ara::chassis9000::Float32WithValid throttleCmd;

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(throttlePedal);
        fun(throttlePedalRate);
        fun(driverOverride);
        fun(driveTorque);
        fun(driveTorqueMax);
        fun(driveTorqueMin);
        fun(driverDesiredTorque);
        fun(engineSpeed);
        fun(motorSpeed);
        fun(powerTrainReady);
        fun(driveTorqueCtrlAvl);
        fun(driveTorqueActv);
        fun(vcuAbortFbk);
        fun(fuelRange);
        fun(socHighVoltBattery);
        fun(sohHighVoltBattery);
        fun(socLowVoltBattery);
        fun(sohLowVoltBattery);
        fun(vcuStatus);
        fun(personalMode);
        fun(commandFault);
        fun(faultCode);
        fun(frontMotorSpeed);
        fun(frontAxleActualTorque);
        fun(rearMotorSpeed);
        fun(rearAxleActualTorque);
        fun(trailerStatus);
        fun(throttleWorkMode);
        fun(throttleActualPedal);
        fun(throttleCmd);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(throttlePedal);
        fun(throttlePedalRate);
        fun(driverOverride);
        fun(driveTorque);
        fun(driveTorqueMax);
        fun(driveTorqueMin);
        fun(driverDesiredTorque);
        fun(engineSpeed);
        fun(motorSpeed);
        fun(powerTrainReady);
        fun(driveTorqueCtrlAvl);
        fun(driveTorqueActv);
        fun(vcuAbortFbk);
        fun(fuelRange);
        fun(socHighVoltBattery);
        fun(sohHighVoltBattery);
        fun(socLowVoltBattery);
        fun(sohLowVoltBattery);
        fun(vcuStatus);
        fun(personalMode);
        fun(commandFault);
        fun(faultCode);
        fun(frontMotorSpeed);
        fun(frontAxleActualTorque);
        fun(rearMotorSpeed);
        fun(rearAxleActualTorque);
        fun(trailerStatus);
        fun(throttleWorkMode);
        fun(throttleActualPedal);
        fun(throttleCmd);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("throttlePedal", throttlePedal);
        fun("throttlePedalRate", throttlePedalRate);
        fun("driverOverride", driverOverride);
        fun("driveTorque", driveTorque);
        fun("driveTorqueMax", driveTorqueMax);
        fun("driveTorqueMin", driveTorqueMin);
        fun("driverDesiredTorque", driverDesiredTorque);
        fun("engineSpeed", engineSpeed);
        fun("motorSpeed", motorSpeed);
        fun("powerTrainReady", powerTrainReady);
        fun("driveTorqueCtrlAvl", driveTorqueCtrlAvl);
        fun("driveTorqueActv", driveTorqueActv);
        fun("vcuAbortFbk", vcuAbortFbk);
        fun("fuelRange", fuelRange);
        fun("socHighVoltBattery", socHighVoltBattery);
        fun("sohHighVoltBattery", sohHighVoltBattery);
        fun("socLowVoltBattery", socLowVoltBattery);
        fun("sohLowVoltBattery", sohLowVoltBattery);
        fun("vcuStatus", vcuStatus);
        fun("personalMode", personalMode);
        fun("commandFault", commandFault);
        fun("faultCode", faultCode);
        fun("frontMotorSpeed", frontMotorSpeed);
        fun("frontAxleActualTorque", frontAxleActualTorque);
        fun("rearMotorSpeed", rearMotorSpeed);
        fun("rearAxleActualTorque", rearAxleActualTorque);
        fun("trailerStatus", trailerStatus);
        fun("throttleWorkMode", throttleWorkMode);
        fun("throttleActualPedal", throttleActualPedal);
        fun("throttleCmd", throttleCmd);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("throttlePedal", throttlePedal);
        fun("throttlePedalRate", throttlePedalRate);
        fun("driverOverride", driverOverride);
        fun("driveTorque", driveTorque);
        fun("driveTorqueMax", driveTorqueMax);
        fun("driveTorqueMin", driveTorqueMin);
        fun("driverDesiredTorque", driverDesiredTorque);
        fun("engineSpeed", engineSpeed);
        fun("motorSpeed", motorSpeed);
        fun("powerTrainReady", powerTrainReady);
        fun("driveTorqueCtrlAvl", driveTorqueCtrlAvl);
        fun("driveTorqueActv", driveTorqueActv);
        fun("vcuAbortFbk", vcuAbortFbk);
        fun("fuelRange", fuelRange);
        fun("socHighVoltBattery", socHighVoltBattery);
        fun("sohHighVoltBattery", sohHighVoltBattery);
        fun("socLowVoltBattery", socLowVoltBattery);
        fun("sohLowVoltBattery", sohLowVoltBattery);
        fun("vcuStatus", vcuStatus);
        fun("personalMode", personalMode);
        fun("commandFault", commandFault);
        fun("faultCode", faultCode);
        fun("frontMotorSpeed", frontMotorSpeed);
        fun("frontAxleActualTorque", frontAxleActualTorque);
        fun("rearMotorSpeed", rearMotorSpeed);
        fun("rearAxleActualTorque", rearAxleActualTorque);
        fun("trailerStatus", trailerStatus);
        fun("throttleWorkMode", throttleWorkMode);
        fun("throttleActualPedal", throttleActualPedal);
        fun("throttleCmd", throttleCmd);
    }

    friend bool operator==(const ::ara::chassis9000::ThrottleInfo& lhs, const ::ara::chassis9000::ThrottleInfo& rhs) noexcept
    {
        return (lhs.throttlePedal == rhs.throttlePedal) && (lhs.throttlePedalRate == rhs.throttlePedalRate) && (lhs.driverOverride == rhs.driverOverride) && (lhs.driveTorque == rhs.driveTorque) && (lhs.driveTorqueMax == rhs.driveTorqueMax) && (lhs.driveTorqueMin == rhs.driveTorqueMin) && (lhs.driverDesiredTorque == rhs.driverDesiredTorque) && (lhs.engineSpeed == rhs.engineSpeed) && (lhs.motorSpeed == rhs.motorSpeed) && (lhs.powerTrainReady == rhs.powerTrainReady) && (lhs.driveTorqueCtrlAvl == rhs.driveTorqueCtrlAvl) && (lhs.driveTorqueActv == rhs.driveTorqueActv) && (lhs.vcuAbortFbk == rhs.vcuAbortFbk) && (lhs.fuelRange == rhs.fuelRange) && (lhs.socHighVoltBattery == rhs.socHighVoltBattery) && (lhs.sohHighVoltBattery == rhs.sohHighVoltBattery) && (lhs.socLowVoltBattery == rhs.socLowVoltBattery) && (lhs.sohLowVoltBattery == rhs.sohLowVoltBattery) && (lhs.vcuStatus == rhs.vcuStatus) && (lhs.personalMode == rhs.personalMode) && (lhs.commandFault == rhs.commandFault) && (lhs.faultCode == rhs.faultCode) && (lhs.frontMotorSpeed == rhs.frontMotorSpeed) && (lhs.frontAxleActualTorque == rhs.frontAxleActualTorque) && (lhs.rearMotorSpeed == rhs.rearMotorSpeed) && (lhs.rearAxleActualTorque == rhs.rearAxleActualTorque) && (lhs.trailerStatus == rhs.trailerStatus) && (lhs.throttleWorkMode == rhs.throttleWorkMode) && (lhs.throttleActualPedal == rhs.throttleActualPedal) && (lhs.throttleCmd == rhs.throttleCmd);
    }
};
} // namespace chassis9000
} // namespace ara


#endif // ARA_CHASSIS9000_IMPL_TYPE_THROTTLEINFO_H
