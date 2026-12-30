#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x1C (never allocated alone), from glitch::collada::SPass<glitch::collada::SRenderStatesProgrammable>
template<typename T0> struct SPass {

    char pad_0[4]; // +0x0
    const char *m_unk_4; // +0x4
    char pad_8[4]; // +0x8
    const char *m_unk_C; // +0xC
    const char *m_unk_10; // +0x10
    char pad_14[4]; // +0x14
    const char *m_unk_18; // +0x18
};
}}
