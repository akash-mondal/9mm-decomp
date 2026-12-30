#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x10 (never allocated alone)
struct rect {
    HEADER_INLINE void expand_to_rect(const gameswf::rect &); // 0x3f1582
    void read(gameswf::stream *); // 0x42d8ce
    void set_lerp(const gameswf::rect &, const gameswf::rect &, float); // 0x42e2a4
    HEADER_INLINE void expand_to_point(float, float); // 0x42eb58

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
};
}
SIZE_IS(gameswf::rect, 0x10); // estimated
AT(gameswf::rect, m_unk_0, 0x0);
AT(gameswf::rect, m_unk_C, 0xC);
