#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/index_point.h"

namespace gameswf {
// size about 0x10 (never allocated alone), from gameswf::index_box<float>
template<typename T0> struct index_box {

    T0 m_unk_0; // +0x0
    T0 m_unk_4; // +0x4
    gameswf::index_point<T0> m_unk_8; // +0x8
};
}
