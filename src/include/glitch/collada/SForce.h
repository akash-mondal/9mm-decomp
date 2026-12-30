#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x10 (never allocated alone)
struct SForce {

    char pad_0[8]; // +0x0
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
};
}}
SIZE_IS(glitch::collada::SForce, 0x10); // estimated
AT(glitch::collada::SForce, m_unk_8, 0x8);
AT(glitch::collada::SForce, m_unk_C, 0xC);
