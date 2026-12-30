#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace scene {
// size about 0x44 (never allocated alone)
struct SParticle {

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    unsigned int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    CGameObject *m_unk_20; // +0x20
    CGameObject *m_unk_24; // +0x24
    float m_unk_28; // +0x28
    float m_unk_2C; // +0x2C
    float m_unk_30; // +0x30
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
