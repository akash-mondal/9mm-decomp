#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x4
struct SkyboxNodeEntry {
    HEADER_INLINE bool operator<(const SkyboxNodeEntry &) const; // 0x2bb50

    glitch::scene::ISceneNode *m_unk_0; // +0x0
};
SIZE_IS(SkyboxNodeEntry, 0x4);
AT(SkyboxNodeEntry, m_unk_0, 0x0);
