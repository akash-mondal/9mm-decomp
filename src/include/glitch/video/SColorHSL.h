#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
// size about 0xC (never allocated alone)
struct SColorHSL {
    HEADER_INLINE unsigned int toRGB1(float, float, float) const; // 0x2f6f94
    HEADER_INLINE void toRGB(glitch::video::SColor &) const; // 0x2f706a

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
};
}}
SIZE_IS(glitch::video::SColorHSL, 0xC); // estimated
AT(glitch::video::SColorHSL, m_unk_0, 0x0);
AT(glitch::video::SColorHSL, m_unk_8, 0x8);
