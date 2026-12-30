#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"

namespace gameswf {
// size 0x14
struct line_strip {
    line_strip(int, const gameswf::point *, int); // 0x41787c
    void display(const gameswf::base_line_style &, float) const; // 0x4176ea
    void output_cached_data(gameswf::tu_file *); // 0x41822e
    void input_cached_data(gameswf::tu_file *); // 0x418486

    int m_unk_0; // +0x0
    gameswf::array<float> m_unk_4; // +0x4
};
}
SIZE_IS(gameswf::line_strip, 0x14);
AT(gameswf::line_strip, m_unk_0, 0x0);
AT(gameswf::line_strip, m_unk_4, 0x4);
