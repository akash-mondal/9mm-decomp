#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x14 (never allocated alone)
struct bitmap_glyph_metrics {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
};
}
SIZE_IS(gameswf::bitmap_glyph_metrics, 0x14); // estimated
AT(gameswf::bitmap_glyph_metrics, m_unk_0, 0x0);
AT(gameswf::bitmap_glyph_metrics, m_unk_8, 0x8);
AT(gameswf::bitmap_glyph_metrics, m_unk_10, 0x10);
