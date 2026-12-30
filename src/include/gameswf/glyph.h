#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/bitmap_info.h"
#include "gameswf/rect.h"
#include "gameswf/smart_ptr.h"

namespace gameswf {
// size about 0x24 (never allocated alone)
struct glyph {

    float m_unk_0; // +0x0
    gameswf::smart_ptr<gameswf::bitmap_info> m_unk_4; // +0x4
    gameswf::rect m_rect; // +0x8
    gameswf::bitmap_font_entity *m_bitmap_font_entity; // +0x18
    unsigned short m_unk_1C; // +0x1C
    unsigned short m_unk_1E; // +0x1E
    unsigned short m_unk_20; // +0x20
    bool m_unk_22; // +0x22
    char pad_23[1]; // +0x23
};
}
SIZE_IS(gameswf::glyph, 0x24); // estimated
AT(gameswf::glyph, m_unk_0, 0x0);
AT(gameswf::glyph, m_unk_1C, 0x1C);
AT(gameswf::glyph, m_unk_22, 0x22);
