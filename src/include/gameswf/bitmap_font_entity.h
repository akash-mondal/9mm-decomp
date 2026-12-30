#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/ref_counted.h"

namespace gameswf {
// size about 0xC (never allocated alone)
struct bitmap_font_entity : gameswf::ref_counted {
    virtual ~bitmap_font_entity(); // slot +0x00 0x43745a
    virtual bool get_char_image(gameswf::bitmap_glyph_data *, unsigned short, int, gameswf::bitmap_glyph_metrics *) = 0; // slot +0x08

    gameswf::bitmap_info *get_char_image(unsigned short, int, gameswf::rect *, float *); // 0x436c98
};
}
SIZE_IS(gameswf::bitmap_font_entity, 0xC); // estimated
