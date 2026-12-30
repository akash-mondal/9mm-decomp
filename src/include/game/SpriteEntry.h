#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x8
struct SpriteEntry {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
};
SIZE_IS(SpriteEntry, 0x8);
AT(SpriteEntry, m_unk_0, 0x0);
AT(SpriteEntry, m_unk_4, 0x4);
