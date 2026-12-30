#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/quaternion.h"

namespace glitch { namespace core {
// size about 0x20 (never allocated alone)
struct dual_quaternion {
    HEADER_INLINE void fromQuatAndTrans(const glitch::core::quaternion &, const glitch::core::vector3df &); // 0x3a31a6
    HEADER_INLINE void operator=(const glitch::core::matrix4 &); // 0x3a36de

    glitch::core::quaternion m_quaternion; // +0x0
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
};
}}
SIZE_IS(glitch::core::dual_quaternion, 0x20); // estimated
AT(glitch::core::dual_quaternion, m_quaternion, 0x0);
AT(glitch::core::dual_quaternion, m_unk_14, 0x14);
AT(glitch::core::dual_quaternion, m_unk_1C, 0x1C);
