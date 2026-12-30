#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x10 (never allocated alone)
struct SChannel {
    enum Type { TYPE_25 = 25, TYPE_86 = 86, TYPE_256 = 256 }; // values seen in the code, names unknown

    char pad_0[4]; // +0x0
    const char *m_unk_4; // +0x4
    unsigned long m_unk_8; // +0x8
    bool m_unk_C; // +0xC
    char pad_D[3]; // +0xD
};
}}
SIZE_IS(glitch::collada::SChannel, 0x10); // estimated
AT(glitch::collada::SChannel, m_unk_4, 0x4);
AT(glitch::collada::SChannel, m_unk_C, 0xC);
