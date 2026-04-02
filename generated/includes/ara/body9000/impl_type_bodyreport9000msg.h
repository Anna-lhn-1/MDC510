/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_BODY9000_IMPL_TYPE_BODYREPORT9000MSG_H
#define ARA_BODY9000_IMPL_TYPE_BODYREPORT9000MSG_H

#include "ara/body9000/impl_type_lightswitch.h"
#include "ara/body9000/impl_type_modeswitch.h"
#include "ara/body9000/impl_type_mirrorswitch.h"
#include "ara/body9000/impl_type_wiper.h"
#include "ara/body9000/impl_type_padswitch.h"
#include "ara/body9000/impl_type_lightstatus.h"
#include "ara/body9000/impl_type_doorstatus.h"
#include "ara/body9000/impl_type_doorswitch.h"
#include "ara/body9000/impl_type_windowstatus.h"
#include "ara/body9000/impl_type_tyrestatus.h"
#include "ara/body9000/impl_type_safetystatus.h"
#include "ara/body9000/impl_type_commonstatus.h"
#include "ara/body9000/impl_type_pepsswitch.h"
#include "ara/body9000/impl_type_bodyreportheader.h"

namespace ara {
namespace body9000 {
struct BodyReport9000Msg {
    ::ara::body9000::LightSwitch lightSwitch;
    ::ara::body9000::ModeSwitch modeSwitch;
    ::ara::body9000::MirrorSwitch mirrorSwitch;
    ::ara::body9000::Wiper wiperFrontSwitch;
    ::ara::body9000::Wiper wiperRearSwitch;
    ::ara::body9000::Wiper wiperFrontStatus;
    ::ara::body9000::Wiper wiperRearStatus;
    ::ara::body9000::PadSwitch padSwitch;
    ::ara::body9000::LightStatus lightStatus;
    ::ara::body9000::DoorStatus doorStatus;
    ::ara::body9000::DoorSwitch doorSwitch;
    ::ara::body9000::WindowStatus windowStatus;
    ::ara::body9000::TyreStatus tyreFlStatus;
    ::ara::body9000::TyreStatus tyreFrStatus;
    ::ara::body9000::TyreStatus tyreRlStatus;
    ::ara::body9000::TyreStatus tyreRrStatus;
    ::ara::body9000::SafetyStatus safetyStatus;
    ::ara::body9000::CommonStatus commonStatus;
    ::ara::body9000::PepsSwitch pepsSwitch;
    ::ara::body9000::BodyReportHeader header;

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

    friend bool operator==(const ::ara::body9000::BodyReport9000Msg& lhs, const ::ara::body9000::BodyReport9000Msg& rhs) noexcept
    {
        return (lhs.lightSwitch == rhs.lightSwitch) && (lhs.modeSwitch == rhs.modeSwitch) && (lhs.mirrorSwitch == rhs.mirrorSwitch) && (lhs.wiperFrontSwitch == rhs.wiperFrontSwitch) && (lhs.wiperRearSwitch == rhs.wiperRearSwitch) && (lhs.wiperFrontStatus == rhs.wiperFrontStatus) && (lhs.wiperRearStatus == rhs.wiperRearStatus) && (lhs.padSwitch == rhs.padSwitch) && (lhs.lightStatus == rhs.lightStatus) && (lhs.doorStatus == rhs.doorStatus) && (lhs.doorSwitch == rhs.doorSwitch) && (lhs.windowStatus == rhs.windowStatus) && (lhs.tyreFlStatus == rhs.tyreFlStatus) && (lhs.tyreFrStatus == rhs.tyreFrStatus) && (lhs.tyreRlStatus == rhs.tyreRlStatus) && (lhs.tyreRrStatus == rhs.tyreRrStatus) && (lhs.safetyStatus == rhs.safetyStatus) && (lhs.commonStatus == rhs.commonStatus) && (lhs.pepsSwitch == rhs.pepsSwitch) && (lhs.header == rhs.header);
    }
};
} // namespace body9000
} // namespace ara


#endif // ARA_BODY9000_IMPL_TYPE_BODYREPORT9000MSG_H
