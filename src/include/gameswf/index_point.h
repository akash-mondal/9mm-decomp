#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x8 (never allocated alone), from gameswf::index_point<float>
template<typename T0> struct index_point {

    T0 m_unk_0; // +0x0
    T0 m_unk_4; // +0x4
};
}
