#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x14 (never allocated alone)
struct SInstanceController {

    char pad_0[4]; // +0x0
    const char *m_unk_4; // +0x4
    char pad_8[4]; // +0x8
    int m_unk_C; // +0xC
    glitch::collada::SInstanceMaterial *m_unk_10; // +0x10
};
}}
SIZE_IS(glitch::collada::SInstanceController, 0x14); // estimated
AT(glitch::collada::SInstanceController, m_unk_4, 0x4);
AT(glitch::collada::SInstanceController, m_unk_10, 0x10);
