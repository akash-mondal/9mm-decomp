#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x18 (never allocated alone)
struct PriorityQHeap {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    long m_unk_10; // +0x10
    int m_unk_14; // +0x14
};
SIZE_IS(PriorityQHeap, 0x18); // estimated
AT(PriorityQHeap, m_unk_0, 0x0);
AT(PriorityQHeap, m_unk_C, 0xC);
AT(PriorityQHeap, m_unk_14, 0x14);
