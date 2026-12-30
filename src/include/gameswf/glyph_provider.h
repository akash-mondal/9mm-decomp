#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/face_entity.h"
#include "gameswf/hash.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/string_hash_functor.h"
#include "gameswf/tu_string.h"

namespace gameswf {
// size 0x2C
struct glyph_provider {
    glyph_provider(int, int, bool, float); // 0x3fa96a
    ~glyph_provider(); // 0x3fb59c
    gameswf::image_alpha *draw_bitmap(const FT_Bitmap_ &); // 0x3fa8ce
    gameswf::bitmap_font_entity *get_face_entity(const gameswf::tu_string &, bool, bool); // 0x3fad2e
    gameswf::bitmap_info *get_char_image(unsigned short, const gameswf::tu_string &, bool, bool, int, gameswf::rect *, float *); // 0x3fb210
    HEADER_INLINE void clear(); // 0x435614

    int m_unk_0; // +0x0
    float m_unk_4; // +0x4
    bool m_unk_8; // +0x8
    gameswf::tu_string m_tu_string; // +0xC
    gameswf::ref_counted *m_ref_counted; // +0x20
    gameswf::hash<gameswf::tu_string, gameswf::smart_ptr<gameswf::face_entity>, gameswf::string_hash_functor<gameswf::tu_string> > m_unk_24; // +0x24
    gameswf::texture_cache *m_texture_cache; // +0x28
};
}
SIZE_IS(gameswf::glyph_provider, 0x2C);
AT(gameswf::glyph_provider, m_unk_0, 0x0);
AT(gameswf::glyph_provider, m_tu_string, 0xC);
AT(gameswf::glyph_provider, m_texture_cache, 0x28);
