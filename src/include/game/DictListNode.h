#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0xC (never allocated alone)
struct DictListNode {

    char pad_0[4]; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
};
SIZE_IS(DictListNode, 0xC); // estimated
AT(DictListNode, m_unk_4, 0x4);
AT(DictListNode, m_unk_8, 0x8);
