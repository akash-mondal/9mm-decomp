#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size 0x10
struct membuf {
    membuf(); // 0x43041e
    ~membuf(); // 0x4304ea
    static int capacity(int); // 0x430402
    void reserve(int); // 0x43045e
    void resize(int); // 0x435bfe

    int m_unk_0; // +0x0
    unsigned long m_unk_4; // +0x4
    const char *m_unk_8; // +0x8
    bool m_unk_C; // +0xC
    char pad_D[3]; // +0xD
};
}
SIZE_IS(gameswf::membuf, 0x10);
AT(gameswf::membuf, m_unk_0, 0x0);
AT(gameswf::membuf, m_unk_C, 0xC);
