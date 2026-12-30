#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf { namespace ear_clip_triangulate {
// size about 0x10 (never allocated alone), from gameswf::ear_clip_triangulate::ear_clip_array_io<float>
template<typename T0> struct ear_clip_array_io {
    HEADER_INLINE void accept_triangle(T0, T0, T0, T0, T0, T0); // 0x3e312a

    gameswf::array<T0> *m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
};
}}
