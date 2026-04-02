/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_CHASSIS_IMPL_TYPE_CHASSISCOMMANDMSG_H
#define ARA_CHASSIS_IMPL_TYPE_CHASSISCOMMANDMSG_H

#include <cfloat>
#include <cmath>
#include "impl_type_uint8.h"
#include "impl_type_uint16.h"
#include "impl_type_float.h"
#include "impl_type_boolean.h"
#include "ara/chassis/impl_type_gearcmd.h"
#include "ara/chassis/impl_type_chassiscmdheader.h"

namespace ara {
namespace chassis {
struct ChassisCommandMsg {
    ::UInt8 source{ 0U };
    ::UInt16 moduleId{ 0U };
    ::UInt16 adsFunction{ 0U };
    ::UInt16 adsWorkStatus{ 0U };
    ::Float steerAngleCmd{ 0.0F };
    ::Boolean steerAngleValid{ false };
    ::UInt8 steerAngleState{ 0U };
    ::UInt8 steerAngleClean{ 0U };
    ::Float steerAngleMaxLimit{ 0.0F };
    ::Float steerAngleRateMaxLimit{ 0.0F };
    ::UInt8 steerAngleMode{ 0U };
    ::Float steerTorqueSmoothFactor{ 0.0F };
    ::Float steerTorqueCmd{ 0.0F };
    ::Boolean steerTorqueValid{ false };
    ::UInt8 steerTorqueState{ 0U };
    ::Float steerTorqueMaxLimit{ 0.0F };
    ::UInt8 steerTorqueMode{ 0U };
    ::UInt8 steerVibrationCmd{ 0U };
    ::UInt8 steerVibrationState{ 0U };
    ::Float steerCrvtCmd{ 0.0F };
    ::Boolean steerCrvtValid{ false };
    ::UInt8 steerCrvtState{ 0U };
    ::Float steerCrvtGrdCmd{ 0.0F };
    ::Float steerFactorSstyCmd{ 0.0F };
    ::UInt8 steerForceLmtReqSts{ 0U };
    ::Float longAccelerationCmd{ 0.0F };
    ::Boolean longAccelerationValid{ false };
    ::UInt8 longAccelerationState{ 0U };
    ::UInt8 longControlMode{ 0U };
    ::Float jerkMax{ 0.0F };
    ::Float jerkMin{ 0.0F };
    ::Float comfortBoundaryUp{ 0.0F };
    ::Float comfortBoundaryLow{ 0.0F };
    ::Float longAccelerationPredictCmd{ 0.0F };
    ::Float aebAccelerationCmd{ 0.0F };
    ::Boolean aebAccelerationValid{ false };
    ::UInt8 aebAccelerationState{ 0U };
    ::UInt8 prefillEnable{ 0U };
    ::UInt8 jerkBrakeEnable{ 0U };
    ::Boolean ebaCtrlEnable{ false };
    ::UInt8 ebaLevel{ 0U };
    ::Float driveTorqueCmd{ 0.0F };
    ::Boolean driveTorqueValid{ false };
    ::UInt8 driveTorqueState{ 0U };
    ::Float driveTorqueLimit{ 0.0F };
    ::UInt8 rapidRespEnable{ 0U };
    ::UInt8 brakePreferEnable{ 0U };
    ::Float brakeTorqueCmd{ 0.0F };
    ::Boolean brakeTorqueValid{ false };
    ::UInt8 brakeTorqueState{ 0U };
    ::UInt8 brakeTorqueMode{ 0U };
    ::Float brakeTorqueLimit{ 0.0F };
    ::UInt8 brakeLightOnReq{ 0U };
    ::Float aebBrakeTorqueCmd{ 0.0F };
    ::Boolean aebBrakeTorqueValid{ false };
    ::UInt8 aebBrakeTorqueState{ 0U };
    ::Float aebBrakeTorqueLimit{ 0.0F };
    ::UInt8 stopEnable{ 0U };
    ::UInt8 driveOffEnable{ 0U };
    ::UInt8 brakeHoldReq{ 0U };
    ::UInt8 emergencyStopEnable{ 0U };
    ::Boolean emergencyStopEnableValid{ false };
    ::UInt8 epbCmd{ 0U };
    ::UInt8 epbCmdState{ 0U };
    ::UInt8 apaDistSpdEnable{ 0U };
    ::Float speedLimit{ 0.0F };
    ::Float distanceRemain{ 0.0F };
    ::UInt8 immediateStopEnable{ 0U };
    ::UInt8 rpaEnable{ 0U };
    ::ara::chassis::GearCmd gearCmd;
    ::Boolean gearCmdValid{ false };
    ::UInt8 gearCmdState{ 0U };
    ::UInt8 gearCmdClean{ 0U };
    ::Float brakePedalCmd{ 0.0F };
    ::Boolean brakePedalValid{ false };
    ::UInt8 brakePedalState{ 0U };
    ::UInt8 brakePedalClean{ 0U };
    ::Float throttlePedalCmd{ 0.0F };
    ::Boolean throttlePedalValid{ false };
    ::UInt8 throttlePedalState{ 0U };
    ::UInt8 throttlePedalClean{ 0U };
    ::ara::chassis::ChassisCmdHeader header;

    static bool IsPlane()
    {
        return false;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(source);
        fun(moduleId);
        fun(adsFunction);
        fun(adsWorkStatus);
        fun(steerAngleCmd);
        fun(steerAngleValid);
        fun(steerAngleState);
        fun(steerAngleClean);
        fun(steerAngleMaxLimit);
        fun(steerAngleRateMaxLimit);
        fun(steerAngleMode);
        fun(steerTorqueSmoothFactor);
        fun(steerTorqueCmd);
        fun(steerTorqueValid);
        fun(steerTorqueState);
        fun(steerTorqueMaxLimit);
        fun(steerTorqueMode);
        fun(steerVibrationCmd);
        fun(steerVibrationState);
        fun(steerCrvtCmd);
        fun(steerCrvtValid);
        fun(steerCrvtState);
        fun(steerCrvtGrdCmd);
        fun(steerFactorSstyCmd);
        fun(steerForceLmtReqSts);
        fun(longAccelerationCmd);
        fun(longAccelerationValid);
        fun(longAccelerationState);
        fun(longControlMode);
        fun(jerkMax);
        fun(jerkMin);
        fun(comfortBoundaryUp);
        fun(comfortBoundaryLow);
        fun(longAccelerationPredictCmd);
        fun(aebAccelerationCmd);
        fun(aebAccelerationValid);
        fun(aebAccelerationState);
        fun(prefillEnable);
        fun(jerkBrakeEnable);
        fun(ebaCtrlEnable);
        fun(ebaLevel);
        fun(driveTorqueCmd);
        fun(driveTorqueValid);
        fun(driveTorqueState);
        fun(driveTorqueLimit);
        fun(rapidRespEnable);
        fun(brakePreferEnable);
        fun(brakeTorqueCmd);
        fun(brakeTorqueValid);
        fun(brakeTorqueState);
        fun(brakeTorqueMode);
        fun(brakeTorqueLimit);
        fun(brakeLightOnReq);
        fun(aebBrakeTorqueCmd);
        fun(aebBrakeTorqueValid);
        fun(aebBrakeTorqueState);
        fun(aebBrakeTorqueLimit);
        fun(stopEnable);
        fun(driveOffEnable);
        fun(brakeHoldReq);
        fun(emergencyStopEnable);
        fun(emergencyStopEnableValid);
        fun(epbCmd);
        fun(epbCmdState);
        fun(apaDistSpdEnable);
        fun(speedLimit);
        fun(distanceRemain);
        fun(immediateStopEnable);
        fun(rpaEnable);
        fun(gearCmd);
        fun(gearCmdValid);
        fun(gearCmdState);
        fun(gearCmdClean);
        fun(brakePedalCmd);
        fun(brakePedalValid);
        fun(brakePedalState);
        fun(brakePedalClean);
        fun(throttlePedalCmd);
        fun(throttlePedalValid);
        fun(throttlePedalState);
        fun(throttlePedalClean);
        fun(header);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(source);
        fun(moduleId);
        fun(adsFunction);
        fun(adsWorkStatus);
        fun(steerAngleCmd);
        fun(steerAngleValid);
        fun(steerAngleState);
        fun(steerAngleClean);
        fun(steerAngleMaxLimit);
        fun(steerAngleRateMaxLimit);
        fun(steerAngleMode);
        fun(steerTorqueSmoothFactor);
        fun(steerTorqueCmd);
        fun(steerTorqueValid);
        fun(steerTorqueState);
        fun(steerTorqueMaxLimit);
        fun(steerTorqueMode);
        fun(steerVibrationCmd);
        fun(steerVibrationState);
        fun(steerCrvtCmd);
        fun(steerCrvtValid);
        fun(steerCrvtState);
        fun(steerCrvtGrdCmd);
        fun(steerFactorSstyCmd);
        fun(steerForceLmtReqSts);
        fun(longAccelerationCmd);
        fun(longAccelerationValid);
        fun(longAccelerationState);
        fun(longControlMode);
        fun(jerkMax);
        fun(jerkMin);
        fun(comfortBoundaryUp);
        fun(comfortBoundaryLow);
        fun(longAccelerationPredictCmd);
        fun(aebAccelerationCmd);
        fun(aebAccelerationValid);
        fun(aebAccelerationState);
        fun(prefillEnable);
        fun(jerkBrakeEnable);
        fun(ebaCtrlEnable);
        fun(ebaLevel);
        fun(driveTorqueCmd);
        fun(driveTorqueValid);
        fun(driveTorqueState);
        fun(driveTorqueLimit);
        fun(rapidRespEnable);
        fun(brakePreferEnable);
        fun(brakeTorqueCmd);
        fun(brakeTorqueValid);
        fun(brakeTorqueState);
        fun(brakeTorqueMode);
        fun(brakeTorqueLimit);
        fun(brakeLightOnReq);
        fun(aebBrakeTorqueCmd);
        fun(aebBrakeTorqueValid);
        fun(aebBrakeTorqueState);
        fun(aebBrakeTorqueLimit);
        fun(stopEnable);
        fun(driveOffEnable);
        fun(brakeHoldReq);
        fun(emergencyStopEnable);
        fun(emergencyStopEnableValid);
        fun(epbCmd);
        fun(epbCmdState);
        fun(apaDistSpdEnable);
        fun(speedLimit);
        fun(distanceRemain);
        fun(immediateStopEnable);
        fun(rpaEnable);
        fun(gearCmd);
        fun(gearCmdValid);
        fun(gearCmdState);
        fun(gearCmdClean);
        fun(brakePedalCmd);
        fun(brakePedalValid);
        fun(brakePedalState);
        fun(brakePedalClean);
        fun(throttlePedalCmd);
        fun(throttlePedalValid);
        fun(throttlePedalState);
        fun(throttlePedalClean);
        fun(header);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("source", source);
        fun("moduleId", moduleId);
        fun("adsFunction", adsFunction);
        fun("adsWorkStatus", adsWorkStatus);
        fun("steerAngleCmd", steerAngleCmd);
        fun("steerAngleValid", steerAngleValid);
        fun("steerAngleState", steerAngleState);
        fun("steerAngleClean", steerAngleClean);
        fun("steerAngleMaxLimit", steerAngleMaxLimit);
        fun("steerAngleRateMaxLimit", steerAngleRateMaxLimit);
        fun("steerAngleMode", steerAngleMode);
        fun("steerTorqueSmoothFactor", steerTorqueSmoothFactor);
        fun("steerTorqueCmd", steerTorqueCmd);
        fun("steerTorqueValid", steerTorqueValid);
        fun("steerTorqueState", steerTorqueState);
        fun("steerTorqueMaxLimit", steerTorqueMaxLimit);
        fun("steerTorqueMode", steerTorqueMode);
        fun("steerVibrationCmd", steerVibrationCmd);
        fun("steerVibrationState", steerVibrationState);
        fun("steerCrvtCmd", steerCrvtCmd);
        fun("steerCrvtValid", steerCrvtValid);
        fun("steerCrvtState", steerCrvtState);
        fun("steerCrvtGrdCmd", steerCrvtGrdCmd);
        fun("steerFactorSstyCmd", steerFactorSstyCmd);
        fun("steerForceLmtReqSts", steerForceLmtReqSts);
        fun("longAccelerationCmd", longAccelerationCmd);
        fun("longAccelerationValid", longAccelerationValid);
        fun("longAccelerationState", longAccelerationState);
        fun("longControlMode", longControlMode);
        fun("jerkMax", jerkMax);
        fun("jerkMin", jerkMin);
        fun("comfortBoundaryUp", comfortBoundaryUp);
        fun("comfortBoundaryLow", comfortBoundaryLow);
        fun("longAccelerationPredictCmd", longAccelerationPredictCmd);
        fun("aebAccelerationCmd", aebAccelerationCmd);
        fun("aebAccelerationValid", aebAccelerationValid);
        fun("aebAccelerationState", aebAccelerationState);
        fun("prefillEnable", prefillEnable);
        fun("jerkBrakeEnable", jerkBrakeEnable);
        fun("ebaCtrlEnable", ebaCtrlEnable);
        fun("ebaLevel", ebaLevel);
        fun("driveTorqueCmd", driveTorqueCmd);
        fun("driveTorqueValid", driveTorqueValid);
        fun("driveTorqueState", driveTorqueState);
        fun("driveTorqueLimit", driveTorqueLimit);
        fun("rapidRespEnable", rapidRespEnable);
        fun("brakePreferEnable", brakePreferEnable);
        fun("brakeTorqueCmd", brakeTorqueCmd);
        fun("brakeTorqueValid", brakeTorqueValid);
        fun("brakeTorqueState", brakeTorqueState);
        fun("brakeTorqueMode", brakeTorqueMode);
        fun("brakeTorqueLimit", brakeTorqueLimit);
        fun("brakeLightOnReq", brakeLightOnReq);
        fun("aebBrakeTorqueCmd", aebBrakeTorqueCmd);
        fun("aebBrakeTorqueValid", aebBrakeTorqueValid);
        fun("aebBrakeTorqueState", aebBrakeTorqueState);
        fun("aebBrakeTorqueLimit", aebBrakeTorqueLimit);
        fun("stopEnable", stopEnable);
        fun("driveOffEnable", driveOffEnable);
        fun("brakeHoldReq", brakeHoldReq);
        fun("emergencyStopEnable", emergencyStopEnable);
        fun("emergencyStopEnableValid", emergencyStopEnableValid);
        fun("epbCmd", epbCmd);
        fun("epbCmdState", epbCmdState);
        fun("apaDistSpdEnable", apaDistSpdEnable);
        fun("speedLimit", speedLimit);
        fun("distanceRemain", distanceRemain);
        fun("immediateStopEnable", immediateStopEnable);
        fun("rpaEnable", rpaEnable);
        fun("gearCmd", gearCmd);
        fun("gearCmdValid", gearCmdValid);
        fun("gearCmdState", gearCmdState);
        fun("gearCmdClean", gearCmdClean);
        fun("brakePedalCmd", brakePedalCmd);
        fun("brakePedalValid", brakePedalValid);
        fun("brakePedalState", brakePedalState);
        fun("brakePedalClean", brakePedalClean);
        fun("throttlePedalCmd", throttlePedalCmd);
        fun("throttlePedalValid", throttlePedalValid);
        fun("throttlePedalState", throttlePedalState);
        fun("throttlePedalClean", throttlePedalClean);
        fun("header", header);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("source", source);
        fun("moduleId", moduleId);
        fun("adsFunction", adsFunction);
        fun("adsWorkStatus", adsWorkStatus);
        fun("steerAngleCmd", steerAngleCmd);
        fun("steerAngleValid", steerAngleValid);
        fun("steerAngleState", steerAngleState);
        fun("steerAngleClean", steerAngleClean);
        fun("steerAngleMaxLimit", steerAngleMaxLimit);
        fun("steerAngleRateMaxLimit", steerAngleRateMaxLimit);
        fun("steerAngleMode", steerAngleMode);
        fun("steerTorqueSmoothFactor", steerTorqueSmoothFactor);
        fun("steerTorqueCmd", steerTorqueCmd);
        fun("steerTorqueValid", steerTorqueValid);
        fun("steerTorqueState", steerTorqueState);
        fun("steerTorqueMaxLimit", steerTorqueMaxLimit);
        fun("steerTorqueMode", steerTorqueMode);
        fun("steerVibrationCmd", steerVibrationCmd);
        fun("steerVibrationState", steerVibrationState);
        fun("steerCrvtCmd", steerCrvtCmd);
        fun("steerCrvtValid", steerCrvtValid);
        fun("steerCrvtState", steerCrvtState);
        fun("steerCrvtGrdCmd", steerCrvtGrdCmd);
        fun("steerFactorSstyCmd", steerFactorSstyCmd);
        fun("steerForceLmtReqSts", steerForceLmtReqSts);
        fun("longAccelerationCmd", longAccelerationCmd);
        fun("longAccelerationValid", longAccelerationValid);
        fun("longAccelerationState", longAccelerationState);
        fun("longControlMode", longControlMode);
        fun("jerkMax", jerkMax);
        fun("jerkMin", jerkMin);
        fun("comfortBoundaryUp", comfortBoundaryUp);
        fun("comfortBoundaryLow", comfortBoundaryLow);
        fun("longAccelerationPredictCmd", longAccelerationPredictCmd);
        fun("aebAccelerationCmd", aebAccelerationCmd);
        fun("aebAccelerationValid", aebAccelerationValid);
        fun("aebAccelerationState", aebAccelerationState);
        fun("prefillEnable", prefillEnable);
        fun("jerkBrakeEnable", jerkBrakeEnable);
        fun("ebaCtrlEnable", ebaCtrlEnable);
        fun("ebaLevel", ebaLevel);
        fun("driveTorqueCmd", driveTorqueCmd);
        fun("driveTorqueValid", driveTorqueValid);
        fun("driveTorqueState", driveTorqueState);
        fun("driveTorqueLimit", driveTorqueLimit);
        fun("rapidRespEnable", rapidRespEnable);
        fun("brakePreferEnable", brakePreferEnable);
        fun("brakeTorqueCmd", brakeTorqueCmd);
        fun("brakeTorqueValid", brakeTorqueValid);
        fun("brakeTorqueState", brakeTorqueState);
        fun("brakeTorqueMode", brakeTorqueMode);
        fun("brakeTorqueLimit", brakeTorqueLimit);
        fun("brakeLightOnReq", brakeLightOnReq);
        fun("aebBrakeTorqueCmd", aebBrakeTorqueCmd);
        fun("aebBrakeTorqueValid", aebBrakeTorqueValid);
        fun("aebBrakeTorqueState", aebBrakeTorqueState);
        fun("aebBrakeTorqueLimit", aebBrakeTorqueLimit);
        fun("stopEnable", stopEnable);
        fun("driveOffEnable", driveOffEnable);
        fun("brakeHoldReq", brakeHoldReq);
        fun("emergencyStopEnable", emergencyStopEnable);
        fun("emergencyStopEnableValid", emergencyStopEnableValid);
        fun("epbCmd", epbCmd);
        fun("epbCmdState", epbCmdState);
        fun("apaDistSpdEnable", apaDistSpdEnable);
        fun("speedLimit", speedLimit);
        fun("distanceRemain", distanceRemain);
        fun("immediateStopEnable", immediateStopEnable);
        fun("rpaEnable", rpaEnable);
        fun("gearCmd", gearCmd);
        fun("gearCmdValid", gearCmdValid);
        fun("gearCmdState", gearCmdState);
        fun("gearCmdClean", gearCmdClean);
        fun("brakePedalCmd", brakePedalCmd);
        fun("brakePedalValid", brakePedalValid);
        fun("brakePedalState", brakePedalState);
        fun("brakePedalClean", brakePedalClean);
        fun("throttlePedalCmd", throttlePedalCmd);
        fun("throttlePedalValid", throttlePedalValid);
        fun("throttlePedalState", throttlePedalState);
        fun("throttlePedalClean", throttlePedalClean);
        fun("header", header);
    }

    friend bool operator==(const ::ara::chassis::ChassisCommandMsg& lhs, const ::ara::chassis::ChassisCommandMsg& rhs) noexcept
    {
        return (lhs.source == rhs.source) && (lhs.moduleId == rhs.moduleId) && (lhs.adsFunction == rhs.adsFunction) && (lhs.adsWorkStatus == rhs.adsWorkStatus) && (fabs(static_cast<double>(lhs.steerAngleCmd - rhs.steerAngleCmd)) < DBL_EPSILON) && (lhs.steerAngleValid == rhs.steerAngleValid) && (lhs.steerAngleState == rhs.steerAngleState) && (lhs.steerAngleClean == rhs.steerAngleClean) && (fabs(static_cast<double>(lhs.steerAngleMaxLimit - rhs.steerAngleMaxLimit)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.steerAngleRateMaxLimit - rhs.steerAngleRateMaxLimit)) < DBL_EPSILON) && (lhs.steerAngleMode == rhs.steerAngleMode) && (fabs(static_cast<double>(lhs.steerTorqueSmoothFactor - rhs.steerTorqueSmoothFactor)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.steerTorqueCmd - rhs.steerTorqueCmd)) < DBL_EPSILON) && (lhs.steerTorqueValid == rhs.steerTorqueValid) && (lhs.steerTorqueState == rhs.steerTorqueState) && (fabs(static_cast<double>(lhs.steerTorqueMaxLimit - rhs.steerTorqueMaxLimit)) < DBL_EPSILON) && (lhs.steerTorqueMode == rhs.steerTorqueMode) && (lhs.steerVibrationCmd == rhs.steerVibrationCmd) && (lhs.steerVibrationState == rhs.steerVibrationState) && (fabs(static_cast<double>(lhs.steerCrvtCmd - rhs.steerCrvtCmd)) < DBL_EPSILON) && (lhs.steerCrvtValid == rhs.steerCrvtValid) && (lhs.steerCrvtState == rhs.steerCrvtState) && (fabs(static_cast<double>(lhs.steerCrvtGrdCmd - rhs.steerCrvtGrdCmd)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.steerFactorSstyCmd - rhs.steerFactorSstyCmd)) < DBL_EPSILON) && (lhs.steerForceLmtReqSts == rhs.steerForceLmtReqSts) && (fabs(static_cast<double>(lhs.longAccelerationCmd - rhs.longAccelerationCmd)) < DBL_EPSILON) && (lhs.longAccelerationValid == rhs.longAccelerationValid) && (lhs.longAccelerationState == rhs.longAccelerationState) && (lhs.longControlMode == rhs.longControlMode) && (fabs(static_cast<double>(lhs.jerkMax - rhs.jerkMax)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.jerkMin - rhs.jerkMin)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.comfortBoundaryUp - rhs.comfortBoundaryUp)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.comfortBoundaryLow - rhs.comfortBoundaryLow)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.longAccelerationPredictCmd - rhs.longAccelerationPredictCmd)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.aebAccelerationCmd - rhs.aebAccelerationCmd)) < DBL_EPSILON) && (lhs.aebAccelerationValid == rhs.aebAccelerationValid) && (lhs.aebAccelerationState == rhs.aebAccelerationState) && (lhs.prefillEnable == rhs.prefillEnable) && (lhs.jerkBrakeEnable == rhs.jerkBrakeEnable) && (lhs.ebaCtrlEnable == rhs.ebaCtrlEnable) && (lhs.ebaLevel == rhs.ebaLevel) && (fabs(static_cast<double>(lhs.driveTorqueCmd - rhs.driveTorqueCmd)) < DBL_EPSILON) && (lhs.driveTorqueValid == rhs.driveTorqueValid) && (lhs.driveTorqueState == rhs.driveTorqueState) && (fabs(static_cast<double>(lhs.driveTorqueLimit - rhs.driveTorqueLimit)) < DBL_EPSILON) && (lhs.rapidRespEnable == rhs.rapidRespEnable) && (lhs.brakePreferEnable == rhs.brakePreferEnable) && (fabs(static_cast<double>(lhs.brakeTorqueCmd - rhs.brakeTorqueCmd)) < DBL_EPSILON) && (lhs.brakeTorqueValid == rhs.brakeTorqueValid) && (lhs.brakeTorqueState == rhs.brakeTorqueState) && (lhs.brakeTorqueMode == rhs.brakeTorqueMode) && (fabs(static_cast<double>(lhs.brakeTorqueLimit - rhs.brakeTorqueLimit)) < DBL_EPSILON) && (lhs.brakeLightOnReq == rhs.brakeLightOnReq) && (fabs(static_cast<double>(lhs.aebBrakeTorqueCmd - rhs.aebBrakeTorqueCmd)) < DBL_EPSILON) && (lhs.aebBrakeTorqueValid == rhs.aebBrakeTorqueValid) && (lhs.aebBrakeTorqueState == rhs.aebBrakeTorqueState) && (fabs(static_cast<double>(lhs.aebBrakeTorqueLimit - rhs.aebBrakeTorqueLimit)) < DBL_EPSILON) && (lhs.stopEnable == rhs.stopEnable) && (lhs.driveOffEnable == rhs.driveOffEnable) && (lhs.brakeHoldReq == rhs.brakeHoldReq) && (lhs.emergencyStopEnable == rhs.emergencyStopEnable) && (lhs.emergencyStopEnableValid == rhs.emergencyStopEnableValid) && (lhs.epbCmd == rhs.epbCmd) && (lhs.epbCmdState == rhs.epbCmdState) && (lhs.apaDistSpdEnable == rhs.apaDistSpdEnable) && (fabs(static_cast<double>(lhs.speedLimit - rhs.speedLimit)) < DBL_EPSILON) && (fabs(static_cast<double>(lhs.distanceRemain - rhs.distanceRemain)) < DBL_EPSILON) && (lhs.immediateStopEnable == rhs.immediateStopEnable) && (lhs.rpaEnable == rhs.rpaEnable) && (lhs.gearCmd == rhs.gearCmd) && (lhs.gearCmdValid == rhs.gearCmdValid) && (lhs.gearCmdState == rhs.gearCmdState) && (lhs.gearCmdClean == rhs.gearCmdClean) && (fabs(static_cast<double>(lhs.brakePedalCmd - rhs.brakePedalCmd)) < DBL_EPSILON) && (lhs.brakePedalValid == rhs.brakePedalValid) && (lhs.brakePedalState == rhs.brakePedalState) && (lhs.brakePedalClean == rhs.brakePedalClean) && (fabs(static_cast<double>(lhs.throttlePedalCmd - rhs.throttlePedalCmd)) < DBL_EPSILON) && (lhs.throttlePedalValid == rhs.throttlePedalValid) && (lhs.throttlePedalState == rhs.throttlePedalState) && (lhs.throttlePedalClean == rhs.throttlePedalClean) && (lhs.header == rhs.header);
    }
};
} // namespace chassis
} // namespace ara


#endif // ARA_CHASSIS_IMPL_TYPE_CHASSISCOMMANDMSG_H
