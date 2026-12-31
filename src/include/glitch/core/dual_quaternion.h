#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/quaternion.h"

namespace glitch { namespace core {
// size about 0x20 (never allocated alone)
struct dual_quaternion {
    dual_quaternion() : m_quaternion(1.0f, 0.0f, 0.0f, 0.0f), m_dual(0.0f, 0.0f, 0.0f, 0.0f) {} // only inlined in the original
    HEADER_INLINE glitch::core::dual_quaternion &fromQuatAndTrans(const glitch::core::quaternion &, const glitch::core::vector3df &); // 0x3a31a6
    HEADER_INLINE glitch::core::dual_quaternion &operator=(const glitch::core::matrix4 &); // 0x3a36de

    const glitch::core::vector4d<float> &getReal() const { return reinterpret_cast<const glitch::core::vector4d<float> &>(m_quaternion); }
    const glitch::core::vector4d<float> &getDual() const { return reinterpret_cast<const glitch::core::vector4d<float> &>(m_dual); }
    glitch::core::quaternion m_quaternion; // +0x0
    glitch::core::quaternion m_dual; // +0x10, half the translation times the rotation
};
}}
SIZE_IS(glitch::core::dual_quaternion, 0x20); // estimated
AT(glitch::core::dual_quaternion, m_quaternion, 0x0);
AT(glitch::core::dual_quaternion, m_dual, 0x10);
