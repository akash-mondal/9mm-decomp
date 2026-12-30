#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x20 (never allocated alone)
struct point {
    float get_length() const; // 0x42d9ee
    bool bitwise_equal(const gameswf::point &) const; // 0x42da1a

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
};
}
SIZE_IS(gameswf::point, 0x20); // estimated
AT(gameswf::point, m_unk_0, 0x0);
AT(gameswf::point, m_unk_10, 0x10);
AT(gameswf::point, m_unk_1C, 0x1C);
