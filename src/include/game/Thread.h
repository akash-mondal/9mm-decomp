#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0xC (never allocated alone)
struct Thread {
    virtual ~Thread() HEADER_EMPTY_BODY // slot +0x00 0x2174dc
    virtual int Prepare() = 0; // slot +0x08
    virtual bool Kernel() = 0; // slot +0x0C
    virtual bool Finish() = 0; // slot +0x10

    Thread() : m_unk_8(true) {} // always inlined
    void Run(); // 0x216cc0
    int Start(); // 0x216d00
    int Stop(); // 0x216d7a

    pthread_t m_unk_4; // +0x4
    bool m_unk_8; // +0x8
};
SIZE_IS(Thread, 0xC); // estimated
AT(Thread, m_unk_4, 0x4);
AT(Thread, m_unk_8, 0x8);
