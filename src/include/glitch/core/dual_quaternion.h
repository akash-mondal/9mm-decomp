#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/quaternion.h"

namespace glitch { namespace core {
// size about 0x20 (never allocated alone)
struct dual_quaternion {
    // only inlined in the original
    dual_quaternion()
    {
        m_parts[0].X = 1.0f;
        m_parts[0].Y = 0.0f;
        m_parts[0].Z = 0.0f;
        m_parts[0].W = 0.0f;
        m_parts[1].X = 0.0f;
        m_parts[1].Y = 0.0f;
        m_parts[1].Z = 0.0f;
        m_parts[1].W = 0.0f;
    }
    dual_quaternion &operator=(const dual_quaternion &other)
    {
        for (int i = 0; i < 2; ++i)
            m_parts[i] = other.m_parts[i];
        return *this;
    }
    HEADER_INLINE glitch::core::dual_quaternion &fromQuatAndTrans(const glitch::core::quaternion &, const glitch::core::vector3df &); // 0x3a31a6
    HEADER_INLINE glitch::core::dual_quaternion &operator=(const glitch::core::matrix4 &); // 0x3a36de

    const glitch::core::vector4d<float> &getReal() const { return reinterpret_cast<const glitch::core::vector4d<float> &>(m_parts[0]); }
    const glitch::core::vector4d<float> &getDual() const { return reinterpret_cast<const glitch::core::vector4d<float> &>(m_parts[1]); }
    glitch::core::quaternion m_parts[2]; // +0x0, the rotation; +0x10, half the translation times the rotation
};
}}
SIZE_IS(glitch::core::dual_quaternion, 0x20); // estimated
AT(glitch::core::dual_quaternion, m_parts, 0x0);
