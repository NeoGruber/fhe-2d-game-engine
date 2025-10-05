
#pragma once

#include "core/core_vector2.h"
#include "core/core_vector3.h"
#include "core/core_vector4.h"

namespace core {
    //  using Vector2ss = core::CVector2<signed short>;
    // using Vector2us = core::CVector2<unsigned short>;
    using Vector2i = core::CVector2<signed int>;
    using Vector2u = core::CVector2<unsigned int>;
    using Vector2f = core::CVector2<float>;
}  // namespace core

namespace core {
    // using SShort3 = core::CVector3<signed short>;
    // using UShort3 = core::CVector3<unsigned short>;
    using Vector3i = core::CVector3<signed int>;
    using Vector3u = core::CVector3<unsigned int>;
    using Vector3f = core::CVector3<float>;
}  // namespace core

namespace core {
    // using SShort4 = core::CVector4<signed short>;
    // using UShort4 = core::CVector4<unsigned short>;
    using Vector4i = core::CVector4<signed int>;
    using Vector4u = core::CVector4<unsigned int>;
    using Vector4f = core::CVector4<float>;
}  // namespace core
