#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/texture_cache.h"

namespace gameswf {
// size about 0x54 (never allocated alone)
struct glyph_texture_cache : gameswf::texture_cache {
    struct filter_info;
    // size about 0x3 (never allocated alone)
    struct filter_info {

        unsigned char m_unk_0; // +0x0
        unsigned char m_unk_1; // +0x1
        unsigned char m_unk_2; // +0x2
    };
    ~glyph_texture_cache(); // 0x3fbe7e
    bool add_glyph_region(unsigned short, void *, int, gameswf::glyph_texture_cache::filter_info &, bool); // 0x3f9fd0
    void get_glyph_region(unsigned short, void *, int, gameswf::glyph_texture_cache::filter_info &, gameswf::rect &); // 0x3fabc0

    char pad_40[20]; // +0x40
};
}
SIZE_IS(gameswf::glyph_texture_cache, 0x54); // estimated
SIZE_IS(gameswf::glyph_texture_cache::filter_info, 0x3); // estimated
AT(gameswf::glyph_texture_cache::filter_info, m_unk_0, 0x0);
AT(gameswf::glyph_texture_cache::filter_info, m_unk_2, 0x2);
