#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"

namespace gameswf {
// size about 0x30 (never allocated alone)
struct mesh {
    HEADER_INLINE ~mesh(); // 0x41a160
    void display(const gameswf::base_fill_style &, float) const; // 0x417632
    void set_tri_strip(const gameswf::point *, int); // 0x4178ea
    void output_cached_data(gameswf::tu_file *); // 0x4181fa
    void input_cached_data(gameswf::tu_file *); // 0x4184cc

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    char pad_8[8]; // +0x8
    gameswf::array<float> m_unk_10; // +0x10
    gameswf::array<unsigned short> m_unk_20; // +0x20
};
}
SIZE_IS(gameswf::mesh, 0x30); // estimated
AT(gameswf::mesh, m_unk_0, 0x0);
AT(gameswf::mesh, m_unk_20, 0x20);
