#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
// size not seen
struct SColorf {
    bool equals(const glitch::video::SColorf &, float) const; // 0x3730be

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
};
}}
AT(glitch::video::SColorf, m_unk_0, 0x0);
AT(glitch::video::SColorf, m_unk_C, 0xC);
