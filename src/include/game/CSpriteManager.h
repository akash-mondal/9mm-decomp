#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0xC
struct CSpriteManager {
    CSpriteManager(); // 0x8df6

    static CSpriteManager *Singleton; // 0x5165d0

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
};
SIZE_IS(CSpriteManager, 0xC);
AT(CSpriteManager, m_unk_0, 0x0);
AT(CSpriteManager, m_unk_8, 0x8);
