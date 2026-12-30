#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x10 (never allocated alone)
struct DroppableItemsManager {
    DroppableItemsManager(); // 0x1a8b80
    void Init(int); // 0x1a6640
    int GetRandomDroppableObjectID(); // 0x1a8b24

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
};
SIZE_IS(DroppableItemsManager, 0x10); // estimated
AT(DroppableItemsManager, m_unk_0, 0x0);
AT(DroppableItemsManager, m_unk_C, 0xC);
