#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0xC (never allocated alone)
struct SController {
    struct SMorph {
        char pad_0[0x1C]; // +0x0
        float *m_weights; // +0x1C
    };

    int m_unk_0; // +0x0
    const char *m_unk_4; // +0x4
    union { int m_unk_8; const SMorph *m_morph; }; // +0x8
};
}}
SIZE_IS(glitch::collada::SController, 0xC); // estimated
AT(glitch::collada::SController, m_unk_0, 0x0);
AT(glitch::collada::SController, m_unk_8, 0x8);
