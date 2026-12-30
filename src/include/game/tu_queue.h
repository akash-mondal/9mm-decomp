#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0xC (never allocated alone), from tu_queue<gameswf::array<gameswf::as_value> >
template<typename T0> struct tu_queue {
    struct elem;
    HEADER_INLINE void push(const T0 &); // 0x3d6244

    gameswf::as_object *m_unk_0; // +0x0
    gameswf::as_object *m_unk_4; // +0x4
    int m_unk_8; // +0x8
};
