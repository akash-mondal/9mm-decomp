#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/bitmap_font_entity.h"
#include "gameswf/membuf.h"
#include "gameswf/tu_string.h"

namespace gameswf {
// size 0x64
struct default_bitmap_font_entity : gameswf::bitmap_font_entity {
    virtual ~default_bitmap_font_entity(); // slot +0x00 0x437590
    virtual bool get_char_image(gameswf::bitmap_glyph_data *, unsigned short, int, gameswf::bitmap_glyph_metrics *); // slot +0x08 0x436e64

    default_bitmap_font_entity(gameswf::bitmap_glyph_provider *, const gameswf::tu_string &); // 0x436a32

    gameswf::bitmap_glyph_provider *m_bitmap_glyph_provider; // +0xC
    gameswf::tu_string m_tu_string; // +0x10
    int m_unk_24; // +0x24
    float m_unk_28; // +0x28
    gameswf::array<unsigned int> m_unk_2C; // +0x2C
    gameswf::membuf m_unk_3C; // +0x3C
    gameswf::membuf m_unk_4C; // +0x4C
    gameswf::membuf *m_unk_5C; // +0x5C
    gameswf::tu_file *m_tu_file; // +0x60
};
}
SIZE_IS(gameswf::default_bitmap_font_entity, 0x64);
AT(gameswf::default_bitmap_font_entity, m_bitmap_glyph_provider, 0xC);
AT(gameswf::default_bitmap_font_entity, m_unk_2C, 0x2C);
AT(gameswf::default_bitmap_font_entity, m_tu_file, 0x60);
