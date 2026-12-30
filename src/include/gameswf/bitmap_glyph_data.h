#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x10 (never allocated alone)
struct bitmap_glyph_data {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    const char *m_unk_C; // +0xC
};
}
SIZE_IS(gameswf::bitmap_glyph_data, 0x10); // estimated
AT(gameswf::bitmap_glyph_data, m_unk_0, 0x0);
AT(gameswf::bitmap_glyph_data, m_unk_C, 0xC);
