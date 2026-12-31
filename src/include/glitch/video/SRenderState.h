#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/SColor.h"

namespace glitch { namespace video {
struct SPolygonOffset {
    SPolygonOffset() {}
    SPolygonOffset(float factor, float units) : m_factor(factor), m_units(units) {}

    float m_factor;
    float m_units;
};

// size about 0x4C (never allocated alone)
struct SRenderState {
    HEADER_INLINE SRenderState(); // 0x37d0aa

    unsigned int m_unk_0; // +0x0
    unsigned int m_unk_4; // +0x4
    unsigned int m_unk_8; // +0x8
    unsigned int m_unk_C; // +0xC
    unsigned int m_unk_10; // +0x10
    glitch::video::SColor m_unk_14; // +0x14
    glitch::video::SColor m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    float m_unk_28; // +0x28
    float m_unk_2C; // +0x2C
    glitch::video::SPolygonOffset m_unk_30; // +0x30
    float m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
};
}}
SIZE_IS(glitch::video::SRenderState, 0x4C); // estimated
AT(glitch::video::SRenderState, m_unk_0, 0x0);
AT(glitch::video::SRenderState, m_unk_48, 0x48);
