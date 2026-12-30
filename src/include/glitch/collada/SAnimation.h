#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x20 (never allocated alone)
struct SAnimation {

    char pad_0[8]; // +0x0
    int m_unk_8; // +0x8
    char pad_C[4]; // +0xC
    int m_unk_10; // +0x10
    char pad_14[4]; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
};
}}
SIZE_IS(glitch::collada::SAnimation, 0x20); // estimated
AT(glitch::collada::SAnimation, m_unk_8, 0x8);
AT(glitch::collada::SAnimation, m_unk_1C, 0x1C);
