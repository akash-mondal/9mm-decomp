#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/ref_counted.h"

namespace gameswf {
// size 0x20
struct except_info : gameswf::ref_counted {
    HEADER_INLINE virtual ~except_info(); // slot +0x00 0x3f0d74

    void read(gameswf::stream *, gameswf::abc_def *); // 0x3e54ce

    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
};
}
SIZE_IS(gameswf::except_info, 0x20);
AT(gameswf::except_info, m_unk_C, 0xC);
AT(gameswf::except_info, m_unk_14, 0x14);
AT(gameswf::except_info, m_unk_1C, 0x1C);
