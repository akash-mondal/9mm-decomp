#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x18 (never allocated alone)
struct SLight {

    const char *m_unk_0; // +0x0
    char pad_4[4]; // +0x4
    int m_unk_8; // +0x8
    unsigned char m_unk_C; // +0xC
    unsigned char m_unk_D; // +0xD
    unsigned char m_unk_E; // +0xE
    unsigned char m_unk_F; // +0xF
    float m_unk_10; // +0x10
    const float *m_unk_14; // +0x14, attenuation (3), cone angle, falloff
};
}}
SIZE_IS(glitch::collada::SLight, 0x18); // estimated
AT(glitch::collada::SLight, m_unk_0, 0x0);
AT(glitch::collada::SLight, m_unk_E, 0xE);
AT(glitch::collada::SLight, m_unk_14, 0x14);
