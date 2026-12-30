#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0xC (never allocated alone)
struct SImage {

    const char *m_unk_0; // +0x0
    char pad_4[4]; // +0x4
    const char *m_unk_8; // +0x8
};
}}
SIZE_IS(glitch::collada::SImage, 0xC); // estimated
AT(glitch::collada::SImage, m_unk_0, 0x0);
AT(glitch::collada::SImage, m_unk_8, 0x8);
