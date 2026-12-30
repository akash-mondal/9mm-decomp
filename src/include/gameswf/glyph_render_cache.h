#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0x74 (never allocated alone)
struct glyph_render_cache {
    HEADER_INLINE glyph_render_cache(); // 0x42a9f4
    bool is_valid(gameswf::character *); // 0x41545a

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    bool m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    bool m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    bool m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    int m_unk_34; // +0x34
    int m_unk_38; // +0x38
    bool m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
    bool m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    int m_unk_54; // +0x54
    int m_unk_58; // +0x58
    bool m_unk_5C; // +0x5C
    char pad_5D[3]; // +0x5D
    bool m_unk_60; // +0x60
    bool m_unk_61; // +0x61
    bool m_unk_62; // +0x62
    int m_unk_64; // +0x64
    int m_unk_68; // +0x68
    int m_unk_6C; // +0x6C
    int m_unk_70; // +0x70
};
}
SIZE_IS(gameswf::glyph_render_cache, 0x74); // estimated
AT(gameswf::glyph_render_cache, m_unk_0, 0x0);
AT(gameswf::glyph_render_cache, m_unk_3C, 0x3C);
AT(gameswf::glyph_render_cache, m_unk_70, 0x70);
