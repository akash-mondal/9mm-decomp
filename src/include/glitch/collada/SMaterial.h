#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x1C (never allocated alone)
struct SMaterial {

    const char *m_unk_0; // +0x0
    char pad_4[4]; // +0x4
    const char *m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    glitch::collada::SEffect *m_effect; // +0x18
};
}}
SIZE_IS(glitch::collada::SMaterial, 0x1C); // estimated
AT(glitch::collada::SMaterial, m_unk_0, 0x0);
AT(glitch::collada::SMaterial, m_unk_10, 0x10);
AT(glitch::collada::SMaterial, m_effect, 0x18);
