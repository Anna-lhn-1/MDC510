/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CHASSIS9000_IMPL_TYPE_BRAKEINFO_H
#define ARA_CHASSIS9000_IMPL_TYPE_BRAKEINFO_H

#include <cfloat>
#include <cmath>
#include "ara/chassis9000/impl_type_float32withvalid.h"
#include "ara/chassis9000/impl_type_uint8withvalid.h"
#include "impl_type_uint8.h"
#include "ara/chassis9000/impl_type_wheelspeed.h"
#include "impl_type_float.h"
#include "impl_type_int32.h"
#include "impl_type_boolean.h"

namespace ara {
namespace chassis9000 {
struct BrakeInfo {
    ::ara::chassis9000::Float32WithValid brakePedal;
    ::ara::chassis9000::Uint8WithValid brakePedalSwitch;
    ::ara::chassis9000::Uint8WithValid driverOverride;
    ::ara::chassis9000::Float32WithValid mastCylinderPressure;
    ::ara::chassis9000::Float32WithValid mastCylinderPosition;
    ::ara::chassis9000::Float32WithValid brakeTorque;
    ::ara::chassis9000::Float32WithValid brakeForce;
    ::ara::chassis9000::Float32WithValid brakeTorqueMax;
    ::ara::chassis9000::Float32WithValid driverDesiredTorque;
    ::ara::chassis9000::Float32WithValid brakeTotalTqReq;
    ::ara::chassis9000::Float32WithValid elecBrkTqReq;
    ::ara::chassis9000::Float32WithValid hydrauBrkTqReq;
    ::UInt8 brakeOverHeatStatus{ 0U };
    ::UInt8 aebAvl{ 0U };
    ::UInt8 aebActv{ 0U };
    ::UInt8 prefillAvl{ 0U };
    ::UInt8 prefillActv{ 0U };
    ::UInt8 brkCtrlAvl{ 0U };
    ::UInt8 brkCtrlActv{ 0U };
    ::UInt8 espAbortFb{ 0U };
    ::ara::chassis9000::Float32WithValid velocity;
    ::ara::chassis9000::WheelSpeed wheelSpeedFl;
    ::ara::chassis9000::WheelSpeed wheelSpeedFr;
    ::ara::chassis9000::WheelSpeed wheelSpeedRl;
    ::ara::chassis9000::WheelSpeed wheelSpeedRr;
    ::ara::chassis9000::Float32WithValid frontWhlIncTarTq;
    ::ara::chassis9000::Float32WithValid frontWhlDecTarTq;
    ::ara::chassis9000::Float32WithValid rearWhlIncTarTq;
    ::ara::chassis9000::Float32WithValid rearWhlDecTarTq;
    ::ara::chassis9000::Uint8WithValid standstill;
    ::ara::chassis9000::Float32WithValid roadFriction;
    ::ara::chassis9000::Float32WithValid brakeTemperature;
    ::ara::chassis9000::Float32WithValid slope;
    ::UInt8 brakeStatusMaster{ 0U };
    ::UInt8 brakeStatusSlave{ 0U };
    ::UInt8 commandFault{ 0U };
    ::UInt8 epbFaultStatus{ 0U };
    ::UInt8 epbLockStatus{ 0U };
    ::UInt8 epbButtonStatus{ 0U };
    ::UInt8 epbOverride{ 0U };
    ::UInt8 epbAvl{ 0U };
    ::Float epbClampForce{ 0.0F };
    ::Int32 faultCode{ 0 };
    ::UInt8 autoHoldActvSts{ 0U };
    ::Boolean ebdActive{ false };
    ::UInt8 ebdStatus{ 0U };
    ::Boolean absActive{ false };
    ::UInt8 absStatus{ 0U };
    ::Boolean escActive{ false };
    ::UInt8 escStatus{ 0U };
    ::Boolean tcsActive{ false };
    ::UInt8 tcsStatus{ 0U };
    ::UInt8 arpActvSts{ 0U };
    ::UInt8 arpFctAvl{ 0U };
    ::UInt8 arpFailrSts{ 0U };
    ::UInt8 dbfActvSts{ 0U };
    ::UInt8 hdcActvSts{ 0U };
    ::UInt8 hhcActvSts{ 0U };
    ::UInt8 ebaActvSts{ 0U };
    ::UInt8 ebaAvl{ 0U };
    ::UInt8 ebaActvRank{ 0U };
    ::UInt8 awbAvl{ 0U };
    ::UInt8 awbActv{ 0U };
    ::UInt8 espABrkDegStWarning{ 0U };
    ::UInt8 espABrkDegSt{ 0U };
    ::UInt8 espPriBrStatus{ 0U };
    ::UInt8 epbWorkMode{ 0U };
    ::ara::chassis9000::Float32WithValid brakeActualPedal;
    ::ara::chassis9000::Float32WithValid brakeCmd;
    ::UInt8 brakeWorkMode{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(brakePedal);
        fun(brakePedalSwitch);
        fun(driverOverride);
        fun(mastCylinderPressure);
        fun(mastCylinderPosition);
        fun(brakeTorque);
        fun(brakeForce);
        fun(brakeTorqueMax);
        fun(driverDesiredTorque);
        fun(brakeTotalTqReq);
        fun(elecBrkTqReq);
        fun(hydrauBrkTqReq);
        fun(brakeOverHeatStatus);
        fun(aebAvl);
        fun(aebActv);
        fun(prefillAvl);
        fun(prefillActv);
        fun(brkCtrlAvl);
        fun(brkCtrlActv);
        fun(espAbortFb);
        fun(velocity);
        fun(wheelSpeedFl);
        fun(wheelSpeedFr);
        fun(wheelSpeedRl);
        fun(wheelSpeedRr);
        fun(frontWhlIncTarTq);
        fun(frontWhlDecTarTq);
        fun(rearWhlIncTarTq);
        fun(rearWhlDecTarTq);
        fun(standstill);
        fun(roadFriction);
        fun(brakeTemperature);
        fun(slope);
        fun(brakeStatusMaster);
        fun(brakeStatusSlave);
        fun(commandFault);
        fun(epbFaultStatus);
        fun(epbLockStatus);
        fun(epbButtonStatus);
        fun(epbOverride);
        fun(epbAvl);
        fun(epbClampForce);
        fun(faultCode);
        fun(autoHoldActvSts);
        fun(ebdActive);
        fun(ebdStatus);
        fun(absActive);
        fun(absStatus);
        fun(escActive);
        fun(escStatus);
        fun(tcsActive);
        fun(tcsStatus);
        fun(arpActvSts);
        fun(arpFctAvl);
        fun(arpFailrSts);
        fun(dbfActvSts);
        fun(hdcActvSts);
        fun(hhcActvSts);
        fun(ebaActvSts);
        fun(ebaAvl);
        fun(ebaActvRank);
        fun(awbAvl);
        fun(awbActv);
        fun(espABrkDegStWarning);
        fun(espABrkDegSt);
        fun(espPriBrStatus);
        fun(epbWorkMode);
        fun(brakeActualPedal);
        fun(brakeCmd);
        fun(brakeWorkMode);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(brakePedal);
        fun(brakePedalSwitch);
        fun(driverOverride);
        fun(mastCylinderPressure);
        fun(mastCylinderPosition);
        fun(brakeTorque);
        fun(brakeForce);
        fun(brakeTorqueMax);
        fun(driverDesiredTorque);
        fun(brakeTotalTqReq);
        fun(elecBrkTqReq);
        fun(hydrauBrkTqReq);
        fun(brakeOverHeatStatus);
        fun(aebAvl);
        fun(aebActv);
        fun(prefillAvl);
        fun(prefillActv);
        fun(brkCtrlAvl);
        fun(brkCtrlActv);
        fun(espAbortFb);
        fun(velocity);
        fun(wheelSpeedFl);
        fun(wheelSpeedFr);
        fun(wheelSpeedRl);
        fun(wheelSpeedRr);
        fun(frontWhlIncTarTq);
        fun(frontWhlDecTarTq);
        fun(rearWhlIncTarTq);
        fun(rearWhlDecTarTq);
        fun(standstill);
        fun(roadFriction);
        fun(brakeTemperature);
        fun(slope);
        fun(brakeStatusMaster);
        fun(brakeStatusSlave);
        fun(commandFault);
        fun(epbFaultStatus);
        fun(epbLockStatus);
        fun(epbButtonStatus);
        fun(epbOverride);
        fun(epbAvl);
        fun(epbClampForce);
        fun(faultCode);
        fun(autoHoldActvSts);
        fun(ebdActive);
        fun(ebdStatus);
        fun(absActive);
        fun(absStatus);
        fun(escActive);
        fun(escStatus);
        fun(tcsActive);
        fun(tcsStatus);
        fun(arpActvSts);
        fun(arpFctAvl);
        fun(arpFailrSts);
        fun(dbfActvSts);
        fun(hdcActvSts);
        fun(hhcActvSts);
        fun(ebaActvSts);
        fun(ebaAvl);
        fun(ebaActvRank);
        fun(awbAvl);
        fun(awbActv);
        fun(espABrkDegStWarning);
        fun(espABrkDegSt);
        fun(espPriBrStatus);
        fun(epbWorkMode);
        fun(brakeActualPedal);
        fun(brakeCmd);
        fun(brakeWorkMode);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("brakePedal", brakePedal);
        fun("brakePedalSwitch", brakePedalSwitch);
        fun("driverOverride", driverOverride);
        fun("mastCylinderPressure", mastCylinderPressure);
        fun("mastCylinderPosition", mastCylinderPosition);
        fun("brakeTorque", brakeTorque);
        fun("brakeForce", brakeForce);
        fun("brakeTorqueMax", brakeTorqueMax);
        fun("driverDesiredTorque", driverDesiredTorque);
        fun("brakeTotalTqReq", brakeTotalTqReq);
        fun("elecBrkTqReq", elecBrkTqReq);
        fun("hydrauBrkTqReq", hydrauBrkTqReq);
        fun("brakeOverHeatStatus", brakeOverHeatStatus);
        fun("aebAvl", aebAvl);
        fun("aebActv", aebActv);
        fun("prefillAvl", prefillAvl);
        fun("prefillActv", prefillActv);
        fun("brkCtrlAvl", brkCtrlAvl);
        fun("brkCtrlActv", brkCtrlActv);
        fun("espAbortFb", espAbortFb);
        fun("velocity", velocity);
        fun("wheelSpeedFl", wheelSpeedFl);
        fun("wheelSpeedFr", wheelSpeedFr);
        fun("wheelSpeedRl", wheelSpeedRl);
        fun("wheelSpeedRr", wheelSpeedRr);
        fun("frontWhlIncTarTq", frontWhlIncTarTq);
        fun("frontWhlDecTarTq", frontWhlDecTarTq);
        fun("rearWhlIncTarTq", rearWhlIncTarTq);
        fun("rearWhlDecTarTq", rearWhlDecTarTq);
        fun("standstill", standstill);
        fun("roadFriction", roadFriction);
        fun("brakeTemperature", brakeTemperature);
        fun("slope", slope);
        fun("brakeStatusMaster", brakeStatusMaster);
        fun("brakeStatusSlave", brakeStatusSlave);
        fun("commandFault", commandFault);
        fun("epbFaultStatus", epbFaultStatus);
        fun("epbLockStatus", epbLockStatus);
        fun("epbButtonStatus", epbButtonStatus);
        fun("epbOverride", epbOverride);
        fun("epbAvl", epbAvl);
        fun("epbClampForce", epbClampForce);
        fun("faultCode", faultCode);
        fun("autoHoldActvSts", autoHoldActvSts);
        fun("ebdActive", ebdActive);
        fun("ebdStatus", ebdStatus);
        fun("absActive", absActive);
        fun("absStatus", absStatus);
        fun("escActive", escActive);
        fun("escStatus", escStatus);
        fun("tcsActive", tcsActive);
        fun("tcsStatus", tcsStatus);
        fun("arpActvSts", arpActvSts);
        fun("arpFctAvl", arpFctAvl);
        fun("arpFailrSts", arpFailrSts);
        fun("dbfActvSts", dbfActvSts);
        fun("hdcActvSts", hdcActvSts);
        fun("hhcActvSts", hhcActvSts);
        fun("ebaActvSts", ebaActvSts);
        fun("ebaAvl", ebaAvl);
        fun("ebaActvRank", ebaActvRank);
        fun("awbAvl", awbAvl);
        fun("awbActv", awbActv);
        fun("espABrkDegStWarning", espABrkDegStWarning);
        fun("espABrkDegSt", espABrkDegSt);
        fun("espPriBrStatus", espPriBrStatus);
        fun("epbWorkMode", epbWorkMode);
        fun("brakeActualPedal", brakeActualPedal);
        fun("brakeCmd", brakeCmd);
        fun("brakeWorkMode", brakeWorkMode);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("brakePedal", brakePedal);
        fun("brakePedalSwitch", brakePedalSwitch);
        fun("driverOverride", driverOverride);
        fun("mastCylinderPressure", mastCylinderPressure);
        fun("mastCylinderPosition", mastCylinderPosition);
        fun("brakeTorque", brakeTorque);
        fun("brakeForce", brakeForce);
        fun("brakeTorqueMax", brakeTorqueMax);
        fun("driverDesiredTorque", driverDesiredTorque);
        fun("brakeTotalTqReq", brakeTotalTqReq);
        fun("elecBrkTqReq", elecBrkTqReq);
        fun("hydrauBrkTqReq", hydrauBrkTqReq);
        fun("brakeOverHeatStatus", brakeOverHeatStatus);
        fun("aebAvl", aebAvl);
        fun("aebActv", aebActv);
        fun("prefillAvl", prefillAvl);
        fun("prefillActv", prefillActv);
        fun("brkCtrlAvl", brkCtrlAvl);
        fun("brkCtrlActv", brkCtrlActv);
        fun("espAbortFb", espAbortFb);
        fun("velocity", velocity);
        fun("wheelSpeedFl", wheelSpeedFl);
        fun("wheelSpeedFr", wheelSpeedFr);
        fun("wheelSpeedRl", wheelSpeedRl);
        fun("wheelSpeedRr", wheelSpeedRr);
        fun("frontWhlIncTarTq", frontWhlIncTarTq);
        fun("frontWhlDecTarTq", frontWhlDecTarTq);
        fun("rearWhlIncTarTq", rearWhlIncTarTq);
        fun("rearWhlDecTarTq", rearWhlDecTarTq);
        fun("standstill", standstill);
        fun("roadFriction", roadFriction);
        fun("brakeTemperature", brakeTemperature);
        fun("slope", slope);
        fun("brakeStatusMaster", brakeStatusMaster);
        fun("brakeStatusSlave", brakeStatusSlave);
        fun("commandFault", commandFault);
        fun("epbFaultStatus", epbFaultStatus);
        fun("epbLockStatus", epbLockStatus);
        fun("epbButtonStatus", epbButtonStatus);
        fun("epbOverride", epbOverride);
        fun("epbAvl", epbAvl);
        fun("epbClampForce", epbClampForce);
        fun("faultCode", faultCode);
        fun("autoHoldActvSts", autoHoldActvSts);
        fun("ebdActive", ebdActive);
        fun("ebdStatus", ebdStatus);
        fun("absActive", absActive);
        fun("absStatus", absStatus);
        fun("escActive", escActive);
        fun("escStatus", escStatus);
        fun("tcsActive", tcsActive);
        fun("tcsStatus", tcsStatus);
        fun("arpActvSts", arpActvSts);
        fun("arpFctAvl", arpFctAvl);
        fun("arpFailrSts", arpFailrSts);
        fun("dbfActvSts", dbfActvSts);
        fun("hdcActvSts", hdcActvSts);
        fun("hhcActvSts", hhcActvSts);
        fun("ebaActvSts", ebaActvSts);
        fun("ebaAvl", ebaAvl);
        fun("ebaActvRank", ebaActvRank);
        fun("awbAvl", awbAvl);
        fun("awbActv", awbActv);
        fun("espABrkDegStWarning", espABrkDegStWarning);
        fun("espABrkDegSt", espABrkDegSt);
        fun("espPriBrStatus", espPriBrStatus);
        fun("epbWorkMode", epbWorkMode);
        fun("brakeActualPedal", brakeActualPedal);
        fun("brakeCmd", brakeCmd);
        fun("brakeWorkMode", brakeWorkMode);
    }

    friend bool operator==(const ::ara::chassis9000::BrakeInfo& lhs, const ::ara::chassis9000::BrakeInfo& rhs) noexcept
    {
        return (lhs.brakePedal == rhs.brakePedal) && (lhs.brakePedalSwitch == rhs.brakePedalSwitch) && (lhs.driverOverride == rhs.driverOverride) && (lhs.mastCylinderPressure == rhs.mastCylinderPressure) && (lhs.mastCylinderPosition == rhs.mastCylinderPosition) && (lhs.brakeTorque == rhs.brakeTorque) && (lhs.brakeForce == rhs.brakeForce) && (lhs.brakeTorqueMax == rhs.brakeTorqueMax) && (lhs.driverDesiredTorque == rhs.driverDesiredTorque) && (lhs.brakeTotalTqReq == rhs.brakeTotalTqReq) && (lhs.elecBrkTqReq == rhs.elecBrkTqReq) && (lhs.hydrauBrkTqReq == rhs.hydrauBrkTqReq) && (lhs.brakeOverHeatStatus == rhs.brakeOverHeatStatus) && (lhs.aebAvl == rhs.aebAvl) && (lhs.aebActv == rhs.aebActv) && (lhs.prefillAvl == rhs.prefillAvl) && (lhs.prefillActv == rhs.prefillActv) && (lhs.brkCtrlAvl == rhs.brkCtrlAvl) && (lhs.brkCtrlActv == rhs.brkCtrlActv) && (lhs.espAbortFb == rhs.espAbortFb) && (lhs.velocity == rhs.velocity) && (lhs.wheelSpeedFl == rhs.wheelSpeedFl) && (lhs.wheelSpeedFr == rhs.wheelSpeedFr) && (lhs.wheelSpeedRl == rhs.wheelSpeedRl) && (lhs.wheelSpeedRr == rhs.wheelSpeedRr) && (lhs.frontWhlIncTarTq == rhs.frontWhlIncTarTq) && (lhs.frontWhlDecTarTq == rhs.frontWhlDecTarTq) && (lhs.rearWhlIncTarTq == rhs.rearWhlIncTarTq) && (lhs.rearWhlDecTarTq == rhs.rearWhlDecTarTq) && (lhs.standstill == rhs.standstill) && (lhs.roadFriction == rhs.roadFriction) && (lhs.brakeTemperature == rhs.brakeTemperature) && (lhs.slope == rhs.slope) && (lhs.brakeStatusMaster == rhs.brakeStatusMaster) && (lhs.brakeStatusSlave == rhs.brakeStatusSlave) && (lhs.commandFault == rhs.commandFault) && (lhs.epbFaultStatus == rhs.epbFaultStatus) && (lhs.epbLockStatus == rhs.epbLockStatus) && (lhs.epbButtonStatus == rhs.epbButtonStatus) && (lhs.epbOverride == rhs.epbOverride) && (lhs.epbAvl == rhs.epbAvl) && (fabs(static_cast<double>(lhs.epbClampForce - rhs.epbClampForce)) < DBL_EPSILON) && (lhs.faultCode == rhs.faultCode) && (lhs.autoHoldActvSts == rhs.autoHoldActvSts) && (lhs.ebdActive == rhs.ebdActive) && (lhs.ebdStatus == rhs.ebdStatus) && (lhs.absActive == rhs.absActive) && (lhs.absStatus == rhs.absStatus) && (lhs.escActive == rhs.escActive) && (lhs.escStatus == rhs.escStatus) && (lhs.tcsActive == rhs.tcsActive) && (lhs.tcsStatus == rhs.tcsStatus) && (lhs.arpActvSts == rhs.arpActvSts) && (lhs.arpFctAvl == rhs.arpFctAvl) && (lhs.arpFailrSts == rhs.arpFailrSts) && (lhs.dbfActvSts == rhs.dbfActvSts) && (lhs.hdcActvSts == rhs.hdcActvSts) && (lhs.hhcActvSts == rhs.hhcActvSts) && (lhs.ebaActvSts == rhs.ebaActvSts) && (lhs.ebaAvl == rhs.ebaAvl) && (lhs.ebaActvRank == rhs.ebaActvRank) && (lhs.awbAvl == rhs.awbAvl) && (lhs.awbActv == rhs.awbActv) && (lhs.espABrkDegStWarning == rhs.espABrkDegStWarning) && (lhs.espABrkDegSt == rhs.espABrkDegSt) && (lhs.espPriBrStatus == rhs.espPriBrStatus) && (lhs.epbWorkMode == rhs.epbWorkMode) && (lhs.brakeActualPedal == rhs.brakeActualPedal) && (lhs.brakeCmd == rhs.brakeCmd) && (lhs.brakeWorkMode == rhs.brakeWorkMode);
    }
};
} // namespace chassis9000
} // namespace ara


#endif // ARA_CHASSIS9000_IMPL_TYPE_BRAKEINFO_H
