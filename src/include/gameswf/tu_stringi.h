#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x14 (never allocated alone)
struct tu_stringi {

    char m_unk_0; // +0x0
    int m_unk_4; // +0x4
    char pad_8[4]; // +0x8
    const char *m_unk_C; // +0xC
    char pad_10[3]; // +0x10
    bool m_unk_13; // +0x13
};
}
SIZE_IS(gameswf::tu_stringi, 0x14); // estimated
AT(gameswf::tu_stringi, m_unk_0, 0x0);
AT(gameswf::tu_stringi, m_unk_13, 0x13);
