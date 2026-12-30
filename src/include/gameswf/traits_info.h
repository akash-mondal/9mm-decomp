#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/ref_counted.h"

namespace gameswf {
// size 0x34
struct traits_info : gameswf::ref_counted {
    HEADER_INLINE virtual ~traits_info(); // slot +0x00 0x3e6e1c

    void read(gameswf::stream *, gameswf::abc_def *); // 0x3e4f8e

    int m_unk_C; // +0xC
    bool m_unk_10; // +0x10
    bool m_unk_11; // +0x11
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    bool m_unk_20; // +0x20
    gameswf::array<int> m_unk_24; // +0x24
};
}
SIZE_IS(gameswf::traits_info, 0x34);
AT(gameswf::traits_info, m_unk_C, 0xC);
AT(gameswf::traits_info, m_unk_18, 0x18);
AT(gameswf::traits_info, m_unk_24, 0x24);
