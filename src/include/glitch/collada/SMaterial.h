#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/SNewParam.h"

namespace glitch { namespace collada {
// size about 0x1C (never allocated alone)
struct SMaterial {

    const char *m_unk_0; // +0x0
    char pad_4[4]; // +0x4
    const char *m_unk_8; // +0x8
    const char *m_unk_C; // +0xC
    int m_parameterCount; // +0x10
    glitch::collada::SSetParam *m_parameters; // +0x14
    union { glitch::collada::SEffect *m_effect; int m_effectIndex; }; // +0x18
    char pad_1C[8]; // +0x1C
};
}}
SIZE_IS(glitch::collada::SMaterial, 0x24);
AT(glitch::collada::SMaterial, m_unk_0, 0x0);
AT(glitch::collada::SMaterial, m_effect, 0x18);
