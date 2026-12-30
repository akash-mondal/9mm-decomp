#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace ps {
// size about 0x4 (never allocated alone)
struct PSRandom {
    explicit PSRandom(int seed) : m_unk_0(seed) {}
    HEADER_INLINE double Rand(); // 0x2d3e76
    HEADER_INLINE glitch::core::vector3df RandVec(); // 0x3c94b0

    int m_unk_0; // +0x0
};
}}
SIZE_IS(glitch::ps::PSRandom, 0x4); // estimated
AT(glitch::ps::PSRandom, m_unk_0, 0x0);
