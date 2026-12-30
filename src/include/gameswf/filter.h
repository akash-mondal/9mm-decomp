#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x2C (never allocated alone)
struct filter {

    unsigned int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    int m_unk_28; // +0x28
};
}
SIZE_IS(gameswf::filter, 0x2C); // estimated
AT(gameswf::filter, m_unk_0, 0x0);
AT(gameswf::filter, m_unk_14, 0x14);
AT(gameswf::filter, m_unk_28, 0x28);
