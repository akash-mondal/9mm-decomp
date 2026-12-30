#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/bitmap_font_entity.h"
#include "gameswf/hash.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/stringi_hash_functor.h"
#include "gameswf/tu_stringi.h"

namespace gameswf {
// size about 0x10 (never allocated alone)
struct bitmap_glyph_provider {
    virtual ~bitmap_glyph_provider(); // slot +0x00 0x4373d8
    virtual gameswf::default_bitmap_font_entity *get_font_entity_impl(const gameswf::tu_string &) = 0; // slot +0x08

    HEADER_INLINE bitmap_glyph_provider(int, int, bool); // 0x434fa6
    HEADER_INLINE void clear(); // 0x43553c
    gameswf::bitmap_font_entity *get_font_entity(const gameswf::tu_string &, bool, bool); // 0x437710

    gameswf::hash<gameswf::tu_stringi, gameswf::smart_ptr<gameswf::bitmap_font_entity>, gameswf::stringi_hash_functor<gameswf::tu_stringi> > m_unk_4; // +0x4
    bool m_unk_8; // +0x8
    gameswf::bitmap_glyph_texture_cache *m_bitmap_glyph_texture_cache; // +0xC
};
}
SIZE_IS(gameswf::bitmap_glyph_provider, 0x10); // estimated
AT(gameswf::bitmap_glyph_provider, m_unk_4, 0x4);
AT(gameswf::bitmap_glyph_provider, m_bitmap_glyph_texture_cache, 0xC);
