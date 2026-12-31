#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x24 (never allocated alone)
struct SCoronas {

    const char *m_unk_0; // +0x0
    const char *m_unk_4; // +0x4
    float m_unk_8; // +0x8, width
    float m_unk_C; // +0xC, height
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
    unsigned char m_unk_20; // +0x20
    char pad_21[3]; // +0x21
};
}}
SIZE_IS(glitch::collada::SCoronas, 0x24); // estimated
AT(glitch::collada::SCoronas, m_unk_4, 0x4);
AT(glitch::collada::SCoronas, m_unk_14, 0x14);
AT(glitch::collada::SCoronas, m_unk_20, 0x20);
