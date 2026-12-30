#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/cxform.h"

namespace gameswf {
// size about 0x3C (never allocated alone)
struct render_state {
    HEADER_INLINE render_state(); // 0x3f42dc

    char pad_0[4]; // +0x0
    float m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    float m_unk_14; // +0x14
    int m_unk_18; // +0x18
    gameswf::cxform m_cxform; // +0x1C
};
}
SIZE_IS(gameswf::render_state, 0x3C); // estimated
AT(gameswf::render_state, m_unk_4, 0x4);
AT(gameswf::render_state, m_unk_10, 0x10);
AT(gameswf::render_state, m_cxform, 0x1C);
