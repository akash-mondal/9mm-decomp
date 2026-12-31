#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/SColor.h"

namespace glitch { namespace scene {
// size about 0x44 (never allocated alone)
struct SParticle {

    glitch::core::vector3df m_unk_0; // +0x0
    glitch::core::vector3df m_unk_C; // +0xC
    unsigned int m_unk_18; // +0x18
    unsigned int m_unk_1C; // +0x1C
    glitch::video::SColor m_unk_20; // +0x20
    glitch::video::SColor m_unk_24; // +0x24
    glitch::core::vector3df m_unk_28; // +0x28
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
    float m_unk_40; // +0x40
};
}}
SIZE_IS(glitch::scene::SParticle, 0x44); // estimated
AT(glitch::scene::SParticle, m_unk_0, 0x0);
AT(glitch::scene::SParticle, m_unk_20, 0x20);
AT(glitch::scene::SParticle, m_unk_40, 0x40);
