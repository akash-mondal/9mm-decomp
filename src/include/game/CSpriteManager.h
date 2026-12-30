#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/SpriteEntry.h"

// size 0xC
struct CSpriteManager {
    CSpriteManager(); // 0x8df6

    static CSpriteManager *Singleton; // 0x5165d0

    std::vector<SpriteEntry> m_unk_0; // +0x0
};
SIZE_IS(CSpriteManager, 0xC);
AT(CSpriteManager, m_unk_0, 0x0);
