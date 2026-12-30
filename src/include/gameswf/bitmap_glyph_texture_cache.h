#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/texture_cache.h"

namespace gameswf {
// size 0x40
struct bitmap_glyph_texture_cache : gameswf::texture_cache {
    bitmap_glyph_texture_cache(int, int); // 0x4376de
    bool add_glyph_region(unsigned short, void *, int); // 0x43685c
    void get_glyph_region(unsigned short, void *, int, gameswf::rect &); // 0x4372d8
};
}
SIZE_IS(gameswf::bitmap_glyph_texture_cache, 0x40);
