#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size 0x8
struct point {
    point() : m_unk_0(0.0f), m_unk_4(0.0f) {}
    point(float x, float y) : m_unk_0(x), m_unk_4(y) {}
    float get_length() const; // 0x42d9ee
    bool bitwise_equal(const gameswf::point &) const; // 0x42da1a

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
};
}
SIZE_IS(gameswf::point, 0x8);
AT(gameswf::point, m_unk_0, 0x0);
AT(gameswf::point, m_unk_4, 0x4);
