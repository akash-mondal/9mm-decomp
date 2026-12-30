#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace ps {
// size about 0x9C (never allocated alone)
struct GNPSParticle {
    HEADER_INLINE GNPSParticle(); // 0x3c9438
    HEADER_INLINE GNPSParticle(const glitch::ps::GNPSParticle &); // 0x3c950c
    HEADER_INLINE void operator=(const glitch::ps::GNPSParticle &); // 0x3c976e

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    float m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    int m_unk_34; // +0x34
    float m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    int m_unk_44; // +0x44
    float m_unk_48; // +0x48
    float m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    int m_unk_54; // +0x54
    float m_unk_58; // +0x58
    float m_unk_5C; // +0x5C
    int m_unk_60; // +0x60
    int m_unk_64; // +0x64
    int m_unk_68; // +0x68
    int m_unk_6C; // +0x6C
    int m_unk_70; // +0x70
    int m_unk_74; // +0x74
    int m_unk_78; // +0x78
    int m_unk_7C; // +0x7C
    int m_unk_80; // +0x80
    int m_unk_84; // +0x84
    int m_unk_88; // +0x88
    int m_unk_8C; // +0x8C
    int m_unk_90; // +0x90
    int m_unk_94; // +0x94
    float m_unk_98; // +0x98
};
}}
SIZE_IS(glitch::ps::GNPSParticle, 0x9C); // estimated
AT(glitch::ps::GNPSParticle, m_unk_0, 0x0);
AT(glitch::ps::GNPSParticle, m_unk_4C, 0x4C);
AT(glitch::ps::GNPSParticle, m_unk_98, 0x98);
