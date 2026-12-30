#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0xC (never allocated alone)
struct SAnimationClip {

    const char *pad_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
};
}}
SIZE_IS(glitch::collada::SAnimationClip, 0xC); // estimated
AT(glitch::collada::SAnimationClip, m_unk_4, 0x4);
AT(glitch::collada::SAnimationClip, m_unk_8, 0x8);
