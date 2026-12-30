#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x10 (never allocated alone)
struct permanent_string {

    unsigned char m_unk_0; // +0x0
    char pad_1[7]; // +0x1
    unsigned long m_unk_8; // +0x8
    int m_unk_C; // +0xC
};
}
SIZE_IS(gameswf::permanent_string, 0x10); // estimated
AT(gameswf::permanent_string, m_unk_0, 0x0);
AT(gameswf::permanent_string, m_unk_C, 0xC);
