/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CHASSIS_IMPL_TYPE_STEERINFO_H
#define ARA_CHASSIS_IMPL_TYPE_STEERINFO_H

#include "ara/chassis/impl_type_float32withvalid.h"
#include "ara/chassis/impl_type_uint8withvalid.h"
#include "impl_type_uint8.h"
#include "impl_type_int32.h"
#include "impl_type_boolean.h"

namespace ara {
namespace chassis {
struct SteerInfo {
    ::ara::chassis::Float32WithValid steerAngle;
    ::ara::chassis::Float32WithValid steerAngleRate;
    ::ara::chassis::Float32WithValid steerPinionAngle;
    ::ara::chassis::Float32WithValid steerPinionAngleRate;
    ::ara::chassis::Float32WithValid frontSteerAngle;
    ::ara::chassis::Float32WithValid frontSteerAngleRate;
    ::ara::chassis::Uint8WithValid driverHandOn;
    ::ara::chassis::Float32WithValid driverHandTorque;
    ::ara::chassis::Float32WithValid steerTorque;
    ::ara::chassis::Float32WithValid motorCurrent;
    ::ara::chassis::Uint8WithValid driverOverride;
    ::UInt8 personalMode{ 0U };
    ::UInt8 commandFault{ 0U };
    ::UInt8 epsStatusMaster{ 0U };
    ::UInt8 epsStatusSlave{ 0U };
    ::Int32 faultCode{ 0 };
    ::Boolean drvrSteerMonrEnaSts{ false };
    ::ara::chassis::Uint8WithValid handsOffConf;
    ::ara::chassis::Float32WithValid epsMotorTq;
    ::UInt8 epsMotorTemp{ 0U };
    ::UInt8 ldwWarnSts{ 0U };
    ::UInt8 epsOperMod{ 0U };
    ::UInt8 epsAbortFb{ 0U };
    ::UInt8 epsTqSensSts{ 0U };
    ::UInt8 epsSteerAgSensFilr{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(steerAngle);
        fun(steerAngleRate);
        fun(steerPinionAngle);
        fun(steerPinionAngleRate);
        fun(frontSteerAngle);
        fun(frontSteerAngleRate);
        fun(driverHandOn);
        fun(driverHandTorque);
        fun(steerTorque);
        fun(motorCurrent);
        fun(driverOverride);
        fun(personalMode);
        fun(commandFault);
        fun(epsStatusMaster);
        fun(epsStatusSlave);
        fun(faultCode);
        fun(drvrSteerMonrEnaSts);
        fun(handsOffConf);
        fun(epsMotorTq);
        fun(epsMotorTemp);
        fun(ldwWarnSts);
        fun(epsOperMod);
        fun(epsAbortFb);
        fun(epsTqSensSts);
        fun(epsSteerAgSensFilr);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(steerAngle);
        fun(steerAngleRate);
        fun(steerPinionAngle);
        fun(steerPinionAngleRate);
        fun(frontSteerAngle);
        fun(frontSteerAngleRate);
        fun(driverHandOn);
        fun(driverHandTorque);
        fun(steerTorque);
        fun(motorCurrent);
        fun(driverOverride);
        fun(personalMode);
        fun(commandFault);
        fun(epsStatusMaster);
        fun(epsStatusSlave);
        fun(faultCode);
        fun(drvrSteerMonrEnaSts);
        fun(handsOffConf);
        fun(epsMotorTq);
        fun(epsMotorTemp);
        fun(ldwWarnSts);
        fun(epsOperMod);
        fun(epsAbortFb);
        fun(epsTqSensSts);
        fun(epsSteerAgSensFilr);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("steerAngle", steerAngle);
        fun("steerAngleRate", steerAngleRate);
        fun("steerPinionAngle", steerPinionAngle);
        fun("steerPinionAngleRate", steerPinionAngleRate);
        fun("frontSteerAngle", frontSteerAngle);
        fun("frontSteerAngleRate", frontSteerAngleRate);
        fun("driverHandOn", driverHandOn);
        fun("driverHandTorque", driverHandTorque);
        fun("steerTorque", steerTorque);
        fun("motorCurrent", motorCurrent);
        fun("driverOverride", driverOverride);
        fun("personalMode", personalMode);
        fun("commandFault", commandFault);
        fun("epsStatusMaster", epsStatusMaster);
        fun("epsStatusSlave", epsStatusSlave);
        fun("faultCode", faultCode);
        fun("drvrSteerMonrEnaSts", drvrSteerMonrEnaSts);
        fun("handsOffConf", handsOffConf);
        fun("epsMotorTq", epsMotorTq);
        fun("epsMotorTemp", epsMotorTemp);
        fun("ldwWarnSts", ldwWarnSts);
        fun("epsOperMod", epsOperMod);
        fun("epsAbortFb", epsAbortFb);
        fun("epsTqSensSts", epsTqSensSts);
        fun("epsSteerAgSensFilr", epsSteerAgSensFilr);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("steerAngle", steerAngle);
        fun("steerAngleRate", steerAngleRate);
        fun("steerPinionAngle", steerPinionAngle);
        fun("steerPinionAngleRate", steerPinionAngleRate);
        fun("frontSteerAngle", frontSteerAngle);
        fun("frontSteerAngleRate", frontSteerAngleRate);
        fun("driverHandOn", driverHandOn);
        fun("driverHandTorque", driverHandTorque);
        fun("steerTorque", steerTorque);
        fun("motorCurrent", motorCurrent);
        fun("driverOverride", driverOverride);
        fun("personalMode", personalMode);
        fun("commandFault", commandFault);
        fun("epsStatusMaster", epsStatusMaster);
        fun("epsStatusSlave", epsStatusSlave);
        fun("faultCode", faultCode);
        fun("drvrSteerMonrEnaSts", drvrSteerMonrEnaSts);
        fun("handsOffConf", handsOffConf);
        fun("epsMotorTq", epsMotorTq);
        fun("epsMotorTemp", epsMotorTemp);
        fun("ldwWarnSts", ldwWarnSts);
        fun("epsOperMod", epsOperMod);
        fun("epsAbortFb", epsAbortFb);
        fun("epsTqSensSts", epsTqSensSts);
        fun("epsSteerAgSensFilr", epsSteerAgSensFilr);
    }

    friend bool operator==(const ::ara::chassis::SteerInfo& lhs, const ::ara::chassis::SteerInfo& rhs) noexcept
    {
        return (lhs.steerAngle == rhs.steerAngle) && (lhs.steerAngleRate == rhs.steerAngleRate) && (lhs.steerPinionAngle == rhs.steerPinionAngle) && (lhs.steerPinionAngleRate == rhs.steerPinionAngleRate) && (lhs.frontSteerAngle == rhs.frontSteerAngle) && (lhs.frontSteerAngleRate == rhs.frontSteerAngleRate) && (lhs.driverHandOn == rhs.driverHandOn) && (lhs.driverHandTorque == rhs.driverHandTorque) && (lhs.steerTorque == rhs.steerTorque) && (lhs.motorCurrent == rhs.motorCurrent) && (lhs.driverOverride == rhs.driverOverride) && (lhs.personalMode == rhs.personalMode) && (lhs.commandFault == rhs.commandFault) && (lhs.epsStatusMaster == rhs.epsStatusMaster) && (lhs.epsStatusSlave == rhs.epsStatusSlave) && (lhs.faultCode == rhs.faultCode) && (lhs.drvrSteerMonrEnaSts == rhs.drvrSteerMonrEnaSts) && (lhs.handsOffConf == rhs.handsOffConf) && (lhs.epsMotorTq == rhs.epsMotorTq) && (lhs.epsMotorTemp == rhs.epsMotorTemp) && (lhs.ldwWarnSts == rhs.ldwWarnSts) && (lhs.epsOperMod == rhs.epsOperMod) && (lhs.epsAbortFb == rhs.epsAbortFb) && (lhs.epsTqSensSts == rhs.epsTqSensSts) && (lhs.epsSteerAgSensFilr == rhs.epsSteerAgSensFilr);
    }
};
} // namespace chassis
} // namespace ara


#endif // ARA_CHASSIS_IMPL_TYPE_STEERINFO_H
