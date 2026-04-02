/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_BODY_IMPL_TYPE_BODYREPORTMSG_H
#define ARA_BODY_IMPL_TYPE_BODYREPORTMSG_H

#include "impl_type_lightswitch.h"
#include "impl_type_modeswitch.h"
#include "impl_type_mirrorswitch.h"
#include "impl_type_wiper.h"
#include "impl_type_padswitch.h"
#include "impl_type_lightstatus.h"
#include "impl_type_doorstatus.h"
#include "impl_type_doorswitch.h"
#include "impl_type_windowstatus.h"
#include "impl_type_tyrestatus.h"
#include "impl_type_safetystatus.h"
#include "impl_type_commonstatus.h"
#include "impl_type_pepsswitch.h"
#include "impl_type_bodyreportheader.h"

namespace ara {
namespace body {
struct BodyReportMsg {
    ::LightSwitch lightSwitch;
    ::ModeSwitch modeSwitch;
    ::MirrorSwitch mirrorSwitch;
    ::Wiper wiperFrontSwitch;
    ::Wiper wiperRearSwitch;
    ::Wiper wiperFrontStatus;
    ::Wiper wiperRearStatus;
    ::PadSwitch padSwitch;
    ::LightStatus lightStatus;
    ::DoorStatus doorStatus;
    ::DoorSwitch doorSwitch;
    ::WindowStatus windowStatus;
    ::TyreStatus tyreFlStatus;
    ::TyreStatus tyreFrStatus;
    ::TyreStatus tyreRlStatus;
    ::TyreStatus tyreRrStatus;
    ::SafetyStatus safetyStatus;
    ::CommonStatus commonStatus;
    ::PepsSwitch pepsSwitch;
    ::BodyReportHeader header;

    static bool IsPlane()
    {
        return false;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(lightSwitch);
        fun(modeSwitch);
        fun(mirrorSwitch);
        fun(wiperFrontSwitch);
        fun(wiperRearSwitch);
        fun(wiperFrontStatus);
        fun(wiperRearStatus);
        fun(padSwitch);
        fun(lightStatus);
        fun(doorStatus);
        fun(doorSwitch);
        fun(windowStatus);
        fun(tyreFlStatus);
        fun(tyreFrStatus);
        fun(tyreRlStatus);
        fun(tyreRrStatus);
        fun(safetyStatus);
        fun(commonStatus);
        fun(pepsSwitch);
        fun(header);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(lightSwitch);
        fun(modeSwitch);
        fun(mirrorSwitch);
        fun(wiperFrontSwitch);
        fun(wiperRearSwitch);
        fun(wiperFrontStatus);
        fun(wiperRearStatus);
        fun(padSwitch);
        fun(lightStatus);
        fun(doorStatus);
        fun(doorSwitch);
        fun(windowStatus);
        fun(tyreFlStatus);
        fun(tyreFrStatus);
        fun(tyreRlStatus);
        fun(tyreRrStatus);
        fun(safetyStatus);
        fun(commonStatus);
        fun(pepsSwitch);
        fun(header);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("lightSwitch", lightSwitch);
        fun("modeSwitch", modeSwitch);
        fun("mirrorSwitch", mirrorSwitch);
        fun("wiperFrontSwitch", wiperFrontSwitch);
        fun("wiperRearSwitch", wiperRearSwitch);
        fun("wiperFrontStatus", wiperFrontStatus);
        fun("wiperRearStatus", wiperRearStatus);
        fun("padSwitch", padSwitch);
        fun("lightStatus", lightStatus);
        fun("doorStatus", doorStatus);
        fun("doorSwitch", doorSwitch);
        fun("windowStatus", windowStatus);
        fun("tyreFlStatus", tyreFlStatus);
        fun("tyreFrStatus", tyreFrStatus);
        fun("tyreRlStatus", tyreRlStatus);
        fun("tyreRrStatus", tyreRrStatus);
        fun("safetyStatus", safetyStatus);
        fun("commonStatus", commonStatus);
        fun("pepsSwitch", pepsSwitch);
        fun("header", header);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("lightSwitch", lightSwitch);
        fun("modeSwitch", modeSwitch);
        fun("mirrorSwitch", mirrorSwitch);
        fun("wiperFrontSwitch", wiperFrontSwitch);
        fun("wiperRearSwitch", wiperRearSwitch);
        fun("wiperFrontStatus", wiperFrontStatus);
        fun("wiperRearStatus", wiperRearStatus);
        fun("padSwitch", padSwitch);
        fun("lightStatus", lightStatus);
        fun("doorStatus", doorStatus);
        fun("doorSwitch", doorSwitch);
        fun("windowStatus", windowStatus);
        fun("tyreFlStatus", tyreFlStatus);
        fun("tyreFrStatus", tyreFrStatus);
        fun("tyreRlStatus", tyreRlStatus);
        fun("tyreRrStatus", tyreRrStatus);
        fun("safetyStatus", safetyStatus);
        fun("commonStatus", commonStatus);
        fun("pepsSwitch", pepsSwitch);
        fun("header", header);
    }

    friend bool operator==(const ::ara::body::BodyReportMsg& lhs, const ::ara::body::BodyReportMsg& rhs) noexcept
    {
        return (lhs.lightSwitch == rhs.lightSwitch) && (lhs.modeSwitch == rhs.modeSwitch) && (lhs.mirrorSwitch == rhs.mirrorSwitch) && (lhs.wiperFrontSwitch == rhs.wiperFrontSwitch) && (lhs.wiperRearSwitch == rhs.wiperRearSwitch) && (lhs.wiperFrontStatus == rhs.wiperFrontStatus) && (lhs.wiperRearStatus == rhs.wiperRearStatus) && (lhs.padSwitch == rhs.padSwitch) && (lhs.lightStatus == rhs.lightStatus) && (lhs.doorStatus == rhs.doorStatus) && (lhs.doorSwitch == rhs.doorSwitch) && (lhs.windowStatus == rhs.windowStatus) && (lhs.tyreFlStatus == rhs.tyreFlStatus) && (lhs.tyreFrStatus == rhs.tyreFrStatus) && (lhs.tyreRlStatus == rhs.tyreRlStatus) && (lhs.tyreRrStatus == rhs.tyreRrStatus) && (lhs.safetyStatus == rhs.safetyStatus) && (lhs.commonStatus == rhs.commonStatus) && (lhs.pepsSwitch == rhs.pepsSwitch) && (lhs.header == rhs.header);
    }
};
} // namespace body
} // namespace ara


#endif // ARA_BODY_IMPL_TYPE_BODYREPORTMSG_H
