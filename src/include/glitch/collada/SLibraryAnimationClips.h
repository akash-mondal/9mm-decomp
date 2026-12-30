#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x8 (never allocated alone)
struct SLibraryAnimationClips {

    int m_unk_0; // +0x0
    const glitch::collada::SAnimationClip *m_unk_4; // +0x4
};
}}
SIZE_IS(glitch::collada::SLibraryAnimationClips, 0x8); // estimated
AT(glitch::collada::SLibraryAnimationClips, m_unk_0, 0x0);
AT(glitch::collada::SLibraryAnimationClips, m_unk_4, 0x4);
