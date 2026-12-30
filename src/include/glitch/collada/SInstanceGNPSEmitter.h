#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/res/String.h"
#include "glitch/res/vector.h"

namespace glitch { namespace collada {
// size about 0x20 (never allocated alone)
struct SInstanceGNPSEmitter {

    char pad_0[4]; // +0x0
    const char *m_unk_4; // +0x4
    char pad_8[4]; // +0x8
    int m_unk_C; // +0xC
    glitch::collada::SInstanceMaterial *m_unk_10; // +0x10
    char pad_14[4]; // +0x14
    glitch::res::vector<glitch::res::String> m_unk_18; // +0x18
};
}}
SIZE_IS(glitch::collada::SInstanceGNPSEmitter, 0x20); // estimated
AT(glitch::collada::SInstanceGNPSEmitter, m_unk_4, 0x4);
AT(glitch::collada::SInstanceGNPSEmitter, m_unk_18, 0x18);
