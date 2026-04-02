/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2025. All rights reserved.
 */

#ifndef ARA_BODY9000_IMPL_TYPE_MIRRORSWITCH_H
#define ARA_BODY9000_IMPL_TYPE_MIRRORSWITCH_H

#include "impl_type_uint8.h"

namespace ara {
namespace body9000 {
struct MirrorSwitch {
    ::UInt8 rearFlViewMirrorSwitch{ 0U };
    ::UInt8 rearFrViewMirrorSwitch{ 0U };

    static bool IsPlane()
    {
        return true;
    }


    using IsEnumerableTag = void;
    template<typename F>
    void enumerate(F& fun)
    {
        fun(rearFlViewMirrorSwitch);
        fun(rearFrViewMirrorSwitch);
    }

    template<typename F>
    void enumerate(F& fun) const
    {
        fun(rearFlViewMirrorSwitch);
        fun(rearFrViewMirrorSwitch);
    }

    template<typename F>
    void enumerate_internal(F& fun)
    {
        fun("rearFlViewMirrorSwitch", rearFlViewMirrorSwitch);
        fun("rearFrViewMirrorSwitch", rearFrViewMirrorSwitch);
    }

    template<typename F>
    void enumerate_internal(F& fun) const
    {
        fun("rearFlViewMirrorSwitch", rearFlViewMirrorSwitch);
        fun("rearFrViewMirrorSwitch", rearFrViewMirrorSwitch);
    }

    friend bool operator==(const ::ara::body9000::MirrorSwitch& lhs, const ::ara::body9000::MirrorSwitch& rhs) noexcept
    {
        return (lhs.rearFlViewMirrorSwitch == rhs.rearFlViewMirrorSwitch) && (lhs.rearFrViewMirrorSwitch == rhs.rearFrViewMirrorSwitch);
    }
};
} // namespace body9000
} // namespace ara


#endif // ARA_BODY9000_IMPL_TYPE_MIRRORSWITCH_H
