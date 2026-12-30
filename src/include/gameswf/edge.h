#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x10 (never allocated alone)
struct edge {
    edge(); // 0x417590
    edge(float, float, float, float); // 0x4175a6

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
};
}
SIZE_IS(gameswf::edge, 0x10); // estimated
AT(gameswf::edge, m_unk_0, 0x0);
AT(gameswf::edge, m_unk_C, 0xC);
