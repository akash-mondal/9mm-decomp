#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
// size about 0x4C (never allocated alone)
struct SRenderState {
    HEADER_INLINE SRenderState(); // 0x37d0aa

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    bool m_unk_14; // +0x14
    bool m_unk_15; // +0x15
    bool m_unk_16; // +0x16
    bool m_unk_17; // +0x17
    bool m_unk_18; // +0x18
    bool m_unk_19; // +0x19
    bool m_unk_1A; // +0x1A
    bool m_unk_1B; // +0x1B
    float m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    float m_unk_24; // +0x24
    float m_unk_28; // +0x28
    float m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
};
}}
SIZE_IS(glitch::video::SRenderState, 0x4C); // estimated
AT(glitch::video::SRenderState, m_unk_0, 0x0);
AT(glitch::video::SRenderState, m_unk_1B, 0x1B);
AT(glitch::video::SRenderState, m_unk_48, 0x48);
