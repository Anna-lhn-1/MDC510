/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef MDC_CONFIG_SERVER_IMPL_TYPE_SERVERNOTIFYDATA_H
#define MDC_CONFIG_SERVER_IMPL_TYPE_SERVERNOTIFYDATA_H

#include "impl_type_int32_t.h"
#include "impl_type_string.h"

namespace mdc {
namespace config {
namespace server {
struct ServerNotifyData {
    ::int32_t notifyType{ 0 };
    ::String clientName;
    ::String extraData;

    static bool IsPlane()
    {
        return false;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(notifyType);
        fun(clientName);
        fun(extraData);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(notifyType);
        fun(clientName);
        fun(extraData);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("notifyType", notifyType);
        fun("clientName", clientName);
        fun("extraData", extraData);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("notifyType", notifyType);
        fun("clientName", clientName);
        fun("extraData", extraData);
    }

    friend bool operator==(const ::mdc::config::server::ServerNotifyData& lhs, const ::mdc::config::server::ServerNotifyData& rhs) noexcept
    {
        return (lhs.notifyType == rhs.notifyType) && (lhs.clientName == rhs.clientName) && (lhs.extraData == rhs.extraData);
    }
};
} // namespace server
} // namespace config
} // namespace mdc


#endif // MDC_CONFIG_SERVER_IMPL_TYPE_SERVERNOTIFYDATA_H
