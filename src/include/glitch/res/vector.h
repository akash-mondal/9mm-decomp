#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace res {
// size about 0x8 (never allocated alone), from glitch::res::vector<int>
template<typename T0> struct vector {

    T0 m_unk_0; // +0x0
    int m_unk_4; // +0x4
};
}}
