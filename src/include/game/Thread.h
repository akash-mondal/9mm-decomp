#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x20 (never allocated alone)
struct Thread {
    virtual ~Thread(); // slot +0x00 0x2174dc
    virtual void vf_08() = 0; // slot +0x08
    virtual void vf_0C() = 0; // slot +0x0C
    virtual void vf_10() = 0; // slot +0x10

    void Run(); // 0x216cc0
    int Start(); // 0x216d00
    int Stop(); // 0x216d7a

    int m_unk_4; // +0x4
    bool m_unk_8; // +0x8
    char pad_9[19]; // +0x9
    int m_unk_1C; // +0x1C
};
SIZE_IS(Thread, 0x20); // estimated
AT(Thread, m_unk_4, 0x4);
AT(Thread, m_unk_1C, 0x1C);
