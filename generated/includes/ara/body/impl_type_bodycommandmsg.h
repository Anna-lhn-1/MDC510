/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_BODY_IMPL_TYPE_BODYCOMMANDMSG_H
#define ARA_BODY_IMPL_TYPE_BODYCOMMANDMSG_H

#include "impl_type_uint8.h"
#include "impl_type_uint16.h"
#include "impl_type_boolean.h"
#include "impl_type_bodycmdheader.h"

namespace ara {
namespace body {
struct BodyCommandMsg {
    ::UInt8 source{ 0U };
    ::UInt16 adsFunction{ 0U };
    ::UInt16 adsWorkStatus{ 0U };
    ::UInt16 moduleId{ 0U };
    ::UInt8 turnLightCmd{ 0U };
    ::UInt8 hazardLightCmd{ 0U };
    ::UInt8 reverseLightCmd{ 0U };
    ::UInt8 hornCmd{ 0U };
    ::UInt8 highLowBeamLightCmd{ 0U };
    ::UInt8 dayTimeRunLightCmd{ 0U };
    ::UInt8 sidePositionLightCmd{ 0U };
    ::UInt8 windShieldWashCmd{ 0U };
    ::UInt8 windShieldWiperCmd{ 0U };
    ::UInt8 rearViewMirrorCmd{ 0U };
    ::UInt8 parkFinishRemind{ 0U };
    ::UInt8 leftFrontWindowCmd{ 0U };
    ::UInt8 rightFrontWindowCmd{ 0U };
    ::UInt8 leftRearWindowCmd{ 0U };
    ::UInt8 rightRearWindowCmd{ 0U };
    ::UInt8 topWindowCmd{ 0U };
    ::UInt8 turnLightState{ 0U };
    ::UInt8 hazardLightState{ 0U };
    ::UInt8 brakeLightCmd{ 0U };
    ::UInt8 brakeLightValid{ 0U };
    ::Boolean hazardLightValid{ false };
    ::Boolean highLowBeamLighValid{ false };
    ::Boolean hornValid{ false };
    ::Boolean leftFrontWindowValid{ false };
    ::Boolean leftRearWindowValid{ false };
    ::Boolean rearViewMirrorValid{ false };
    ::Boolean rightFrontWindowValid{ false };
    ::Boolean rightRearWindowValid{ false };
    ::Boolean topWindowValid{ false };
    ::Boolean turnLightValid{ false };
    ::Boolean windShieldWashValid{ false };
    ::Boolean windShieldWiperValid{ false };
    ::BodyCmdHeader header;
    ::UInt8 doorLockCmd{ 0U };
    ::UInt8 turnLightCmdFrequency{ 0U };
    ::UInt8 brakeLightCmdFrequency{ 0U };
    ::UInt8 hazardLightCmdFrequency{ 0U };
    ::Boolean doorLockCmdValid{ false };
    ::UInt8 seatVibrationCmd{ 0U };
    ::UInt8 safeBeltFastenCmd{ 0U };
    ::UInt8 openDoorWarningFL{ 0U };
    ::UInt8 openDoorWarningFR{ 0U };
    ::UInt8 openDoorWarningRL{ 0U };
    ::UInt8 openDoorWarningRR{ 0U };
    ::UInt8 rearViewMirrorWarningLeft{ 0U };
    ::UInt8 rearViewMirrorWarningRight{ 0U };

    static bool IsPlane()
    {
        return false;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(source);
        fun(adsFunction);
        fun(adsWorkStatus);
        fun(moduleId);
        fun(turnLightCmd);
        fun(hazardLightCmd);
        fun(reverseLightCmd);
        fun(hornCmd);
        fun(highLowBeamLightCmd);
        fun(dayTimeRunLightCmd);
        fun(sidePositionLightCmd);
        fun(windShieldWashCmd);
        fun(windShieldWiperCmd);
        fun(rearViewMirrorCmd);
        fun(parkFinishRemind);
        fun(leftFrontWindowCmd);
        fun(rightFrontWindowCmd);
        fun(leftRearWindowCmd);
        fun(rightRearWindowCmd);
        fun(topWindowCmd);
        fun(turnLightState);
        fun(hazardLightState);
        fun(brakeLightCmd);
        fun(brakeLightValid);
        fun(hazardLightValid);
        fun(highLowBeamLighValid);
        fun(hornValid);
        fun(leftFrontWindowValid);
        fun(leftRearWindowValid);
        fun(rearViewMirrorValid);
        fun(rightFrontWindowValid);
        fun(rightRearWindowValid);
        fun(topWindowValid);
        fun(turnLightValid);
        fun(windShieldWashValid);
        fun(windShieldWiperValid);
        fun(header);
        fun(doorLockCmd);
        fun(turnLightCmdFrequency);
        fun(brakeLightCmdFrequency);
        fun(hazardLightCmdFrequency);
        fun(doorLockCmdValid);
        fun(seatVibrationCmd);
        fun(safeBeltFastenCmd);
        fun(openDoorWarningFL);
        fun(openDoorWarningFR);
        fun(openDoorWarningRL);
        fun(openDoorWarningRR);
        fun(rearViewMirrorWarningLeft);
        fun(rearViewMirrorWarningRight);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(source);
        fun(adsFunction);
        fun(adsWorkStatus);
        fun(moduleId);
        fun(turnLightCmd);
        fun(hazardLightCmd);
        fun(reverseLightCmd);
        fun(hornCmd);
        fun(highLowBeamLightCmd);
        fun(dayTimeRunLightCmd);
        fun(sidePositionLightCmd);
        fun(windShieldWashCmd);
        fun(windShieldWiperCmd);
        fun(rearViewMirrorCmd);
        fun(parkFinishRemind);
        fun(leftFrontWindowCmd);
        fun(rightFrontWindowCmd);
        fun(leftRearWindowCmd);
        fun(rightRearWindowCmd);
        fun(topWindowCmd);
        fun(turnLightState);
        fun(hazardLightState);
        fun(brakeLightCmd);
        fun(brakeLightValid);
        fun(hazardLightValid);
        fun(highLowBeamLighValid);
        fun(hornValid);
        fun(leftFrontWindowValid);
        fun(leftRearWindowValid);
        fun(rearViewMirrorValid);
        fun(rightFrontWindowValid);
        fun(rightRearWindowValid);
        fun(topWindowValid);
        fun(turnLightValid);
        fun(windShieldWashValid);
        fun(windShieldWiperValid);
        fun(header);
        fun(doorLockCmd);
        fun(turnLightCmdFrequency);
        fun(brakeLightCmdFrequency);
        fun(hazardLightCmdFrequency);
        fun(doorLockCmdValid);
        fun(seatVibrationCmd);
        fun(safeBeltFastenCmd);
        fun(openDoorWarningFL);
        fun(openDoorWarningFR);
        fun(openDoorWarningRL);
        fun(openDoorWarningRR);
        fun(rearViewMirrorWarningLeft);
        fun(rearViewMirrorWarningRight);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("source", source);
        fun("adsFunction", adsFunction);
        fun("adsWorkStatus", adsWorkStatus);
        fun("moduleId", moduleId);
        fun("turnLightCmd", turnLightCmd);
        fun("hazardLightCmd", hazardLightCmd);
        fun("reverseLightCmd", reverseLightCmd);
        fun("hornCmd", hornCmd);
        fun("highLowBeamLightCmd", highLowBeamLightCmd);
        fun("dayTimeRunLightCmd", dayTimeRunLightCmd);
        fun("sidePositionLightCmd", sidePositionLightCmd);
        fun("windShieldWashCmd", windShieldWashCmd);
        fun("windShieldWiperCmd", windShieldWiperCmd);
        fun("rearViewMirrorCmd", rearViewMirrorCmd);
        fun("parkFinishRemind", parkFinishRemind);
        fun("leftFrontWindowCmd", leftFrontWindowCmd);
        fun("rightFrontWindowCmd", rightFrontWindowCmd);
        fun("leftRearWindowCmd", leftRearWindowCmd);
        fun("rightRearWindowCmd", rightRearWindowCmd);
        fun("topWindowCmd", topWindowCmd);
        fun("turnLightState", turnLightState);
        fun("hazardLightState", hazardLightState);
        fun("brakeLightCmd", brakeLightCmd);
        fun("brakeLightValid", brakeLightValid);
        fun("hazardLightValid", hazardLightValid);
        fun("highLowBeamLighValid", highLowBeamLighValid);
        fun("hornValid", hornValid);
        fun("leftFrontWindowValid", leftFrontWindowValid);
        fun("leftRearWindowValid", leftRearWindowValid);
        fun("rearViewMirrorValid", rearViewMirrorValid);
        fun("rightFrontWindowValid", rightFrontWindowValid);
        fun("rightRearWindowValid", rightRearWindowValid);
        fun("topWindowValid", topWindowValid);
        fun("turnLightValid", turnLightValid);
        fun("windShieldWashValid", windShieldWashValid);
        fun("windShieldWiperValid", windShieldWiperValid);
        fun("header", header);
        fun("doorLockCmd", doorLockCmd);
        fun("turnLightCmdFrequency", turnLightCmdFrequency);
        fun("brakeLightCmdFrequency", brakeLightCmdFrequency);
        fun("hazardLightCmdFrequency", hazardLightCmdFrequency);
        fun("doorLockCmdValid", doorLockCmdValid);
        fun("seatVibrationCmd", seatVibrationCmd);
        fun("safeBeltFastenCmd", safeBeltFastenCmd);
        fun("openDoorWarningFL", openDoorWarningFL);
        fun("openDoorWarningFR", openDoorWarningFR);
        fun("openDoorWarningRL", openDoorWarningRL);
        fun("openDoorWarningRR", openDoorWarningRR);
        fun("rearViewMirrorWarningLeft", rearViewMirrorWarningLeft);
        fun("rearViewMirrorWarningRight", rearViewMirrorWarningRight);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("source", source);
        fun("adsFunction", adsFunction);
        fun("adsWorkStatus", adsWorkStatus);
        fun("moduleId", moduleId);
        fun("turnLightCmd", turnLightCmd);
        fun("hazardLightCmd", hazardLightCmd);
        fun("reverseLightCmd", reverseLightCmd);
        fun("hornCmd", hornCmd);
        fun("highLowBeamLightCmd", highLowBeamLightCmd);
        fun("dayTimeRunLightCmd", dayTimeRunLightCmd);
        fun("sidePositionLightCmd", sidePositionLightCmd);
        fun("windShieldWashCmd", windShieldWashCmd);
        fun("windShieldWiperCmd", windShieldWiperCmd);
        fun("rearViewMirrorCmd", rearViewMirrorCmd);
        fun("parkFinishRemind", parkFinishRemind);
        fun("leftFrontWindowCmd", leftFrontWindowCmd);
        fun("rightFrontWindowCmd", rightFrontWindowCmd);
        fun("leftRearWindowCmd", leftRearWindowCmd);
        fun("rightRearWindowCmd", rightRearWindowCmd);
        fun("topWindowCmd", topWindowCmd);
        fun("turnLightState", turnLightState);
        fun("hazardLightState", hazardLightState);
        fun("brakeLightCmd", brakeLightCmd);
        fun("brakeLightValid", brakeLightValid);
        fun("hazardLightValid", hazardLightValid);
        fun("highLowBeamLighValid", highLowBeamLighValid);
        fun("hornValid", hornValid);
        fun("leftFrontWindowValid", leftFrontWindowValid);
        fun("leftRearWindowValid", leftRearWindowValid);
        fun("rearViewMirrorValid", rearViewMirrorValid);
        fun("rightFrontWindowValid", rightFrontWindowValid);
        fun("rightRearWindowValid", rightRearWindowValid);
        fun("topWindowValid", topWindowValid);
        fun("turnLightValid", turnLightValid);
        fun("windShieldWashValid", windShieldWashValid);
        fun("windShieldWiperValid", windShieldWiperValid);
        fun("header", header);
        fun("doorLockCmd", doorLockCmd);
        fun("turnLightCmdFrequency", turnLightCmdFrequency);
        fun("brakeLightCmdFrequency", brakeLightCmdFrequency);
        fun("hazardLightCmdFrequency", hazardLightCmdFrequency);
        fun("doorLockCmdValid", doorLockCmdValid);
        fun("seatVibrationCmd", seatVibrationCmd);
        fun("safeBeltFastenCmd", safeBeltFastenCmd);
        fun("openDoorWarningFL", openDoorWarningFL);
        fun("openDoorWarningFR", openDoorWarningFR);
        fun("openDoorWarningRL", openDoorWarningRL);
        fun("openDoorWarningRR", openDoorWarningRR);
        fun("rearViewMirrorWarningLeft", rearViewMirrorWarningLeft);
        fun("rearViewMirrorWarningRight", rearViewMirrorWarningRight);
    }

    friend bool operator==(const ::ara::body::BodyCommandMsg& lhs, const ::ara::body::BodyCommandMsg& rhs) noexcept
    {
        return (lhs.source == rhs.source) && (lhs.adsFunction == rhs.adsFunction) && (lhs.adsWorkStatus == rhs.adsWorkStatus) && (lhs.moduleId == rhs.moduleId) && (lhs.turnLightCmd == rhs.turnLightCmd) && (lhs.hazardLightCmd == rhs.hazardLightCmd) && (lhs.reverseLightCmd == rhs.reverseLightCmd) && (lhs.hornCmd == rhs.hornCmd) && (lhs.highLowBeamLightCmd == rhs.highLowBeamLightCmd) && (lhs.dayTimeRunLightCmd == rhs.dayTimeRunLightCmd) && (lhs.sidePositionLightCmd == rhs.sidePositionLightCmd) && (lhs.windShieldWashCmd == rhs.windShieldWashCmd) && (lhs.windShieldWiperCmd == rhs.windShieldWiperCmd) && (lhs.rearViewMirrorCmd == rhs.rearViewMirrorCmd) && (lhs.parkFinishRemind == rhs.parkFinishRemind) && (lhs.leftFrontWindowCmd == rhs.leftFrontWindowCmd) && (lhs.rightFrontWindowCmd == rhs.rightFrontWindowCmd) && (lhs.leftRearWindowCmd == rhs.leftRearWindowCmd) && (lhs.rightRearWindowCmd == rhs.rightRearWindowCmd) && (lhs.topWindowCmd == rhs.topWindowCmd) && (lhs.turnLightState == rhs.turnLightState) && (lhs.hazardLightState == rhs.hazardLightState) && (lhs.brakeLightCmd == rhs.brakeLightCmd) && (lhs.brakeLightValid == rhs.brakeLightValid) && (lhs.hazardLightValid == rhs.hazardLightValid) && (lhs.highLowBeamLighValid == rhs.highLowBeamLighValid) && (lhs.hornValid == rhs.hornValid) && (lhs.leftFrontWindowValid == rhs.leftFrontWindowValid) && (lhs.leftRearWindowValid == rhs.leftRearWindowValid) && (lhs.rearViewMirrorValid == rhs.rearViewMirrorValid) && (lhs.rightFrontWindowValid == rhs.rightFrontWindowValid) && (lhs.rightRearWindowValid == rhs.rightRearWindowValid) && (lhs.topWindowValid == rhs.topWindowValid) && (lhs.turnLightValid == rhs.turnLightValid) && (lhs.windShieldWashValid == rhs.windShieldWashValid) && (lhs.windShieldWiperValid == rhs.windShieldWiperValid) && (lhs.header == rhs.header) && (lhs.doorLockCmd == rhs.doorLockCmd) && (lhs.turnLightCmdFrequency == rhs.turnLightCmdFrequency) && (lhs.brakeLightCmdFrequency == rhs.brakeLightCmdFrequency) && (lhs.hazardLightCmdFrequency == rhs.hazardLightCmdFrequency) && (lhs.doorLockCmdValid == rhs.doorLockCmdValid) && (lhs.seatVibrationCmd == rhs.seatVibrationCmd) && (lhs.safeBeltFastenCmd == rhs.safeBeltFastenCmd) && (lhs.openDoorWarningFL == rhs.openDoorWarningFL) && (lhs.openDoorWarningFR == rhs.openDoorWarningFR) && (lhs.openDoorWarningRL == rhs.openDoorWarningRL) && (lhs.openDoorWarningRR == rhs.openDoorWarningRR) && (lhs.rearViewMirrorWarningLeft == rhs.rearViewMirrorWarningLeft) && (lhs.rearViewMirrorWarningRight == rhs.rearViewMirrorWarningRight);
    }
};
} // namespace body
} // namespace ara


#endif // ARA_BODY_IMPL_TYPE_BODYCOMMANDMSG_H
