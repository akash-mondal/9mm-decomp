#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/bitmap_glyph_provider.h"

namespace gameswf {
// size 0x10
struct default_bitmap_glyph_provider : gameswf::bitmap_glyph_provider {
    FORCE_INLINE default_bitmap_glyph_provider(int width, int height, bool option)
        : gameswf::bitmap_glyph_provider(width, height, option) {}
    HEADER_INLINE virtual ~default_bitmap_glyph_provider(); // slot +0x00 0x434f86
    HEADER_INLINE virtual gameswf::default_bitmap_font_entity *get_font_entity_impl(const gameswf::tu_string &); // slot +0x08 0x434f24
};
}
SIZE_IS(gameswf::default_bitmap_glyph_provider, 0x10);
