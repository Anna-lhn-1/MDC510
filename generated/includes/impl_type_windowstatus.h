/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef IMPL_TYPE_WINDOWSTATUS_H
#define IMPL_TYPE_WINDOWSTATUS_H

#include "impl_type_uint8.h"

struct WindowStatus {
    ::UInt8 windowFlStatus{ 0U };
    ::UInt8 windowFrStatus{ 0U };
    ::UInt8 windowRlStatus{ 0U };
    ::UInt8 windowRrStatus{ 0U };
    ::UInt8 windowTopStatus{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(windowFlStatus);
        fun(windowFrStatus);
        fun(windowRlStatus);
        fun(windowRrStatus);
        fun(windowTopStatus);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(windowFlStatus);
        fun(windowFrStatus);
        fun(windowRlStatus);
        fun(windowRrStatus);
        fun(windowTopStatus);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("windowFlStatus", windowFlStatus);
        fun("windowFrStatus", windowFrStatus);
        fun("windowRlStatus", windowRlStatus);
        fun("windowRrStatus", windowRrStatus);
        fun("windowTopStatus", windowTopStatus);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("windowFlStatus", windowFlStatus);
        fun("windowFrStatus", windowFrStatus);
        fun("windowRlStatus", windowRlStatus);
        fun("windowRrStatus", windowRrStatus);
        fun("windowTopStatus", windowTopStatus);
    }

    friend bool operator==(const ::WindowStatus& lhs, const ::WindowStatus& rhs) noexcept
    {
        return (lhs.windowFlStatus == rhs.windowFlStatus) && (lhs.windowFrStatus == rhs.windowFrStatus) && (lhs.windowRlStatus == rhs.windowRlStatus) && (lhs.windowRrStatus == rhs.windowRrStatus) && (lhs.windowTopStatus == rhs.windowTopStatus);
    }
};


#endif // IMPL_TYPE_WINDOWSTATUS_H
