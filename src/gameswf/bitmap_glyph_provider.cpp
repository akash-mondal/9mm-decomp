#include "gameswf/bitmap_glyph_provider.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/bitmap_glyph_texture_cache.h"

void gameswf::bitmap_glyph_provider::clear()
{
    m_unk_4.clear();
    if (m_bitmap_glyph_texture_cache) {
        m_bitmap_glyph_texture_cache->reset();
    }
}

gameswf::bitmap_glyph_provider::bitmap_glyph_provider(int value, int value2, bool enabled)
{
    m_unk_4.m_unk_0 = 0;
    m_unk_8 = enabled;
    m_bitmap_glyph_texture_cache = 0;
    if (1 <= value && 1 <= value2) {
        gameswf::bitmap_glyph_texture_cache *a_bitmap_glyph_texture_cache = new (swf::MEM_HINT_0) gameswf::bitmap_glyph_texture_cache(value, value2);
        m_bitmap_glyph_texture_cache = a_bitmap_glyph_texture_cache;
    }
}
