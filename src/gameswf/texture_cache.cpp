#include "gameswf/texture_cache.h"
#include "gameswf/bitmap_info.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/bitmap_glyph_texture_cache.h"
#include "gameswf/player_context.h"

int gameswf::texture_cache::lock()
{
    if (!m_unk_3C) {
        gameswf::bitmap_info *a_bitmap_info = m_unk_34.m_traits_info;
        m_unk_3C = a_bitmap_info->lock();
        int *items = reinterpret_cast<int *>(m_unk_30.m_unk_0);
        if (items == 0 || !*items) {
            a_bitmap_info = m_unk_34.m_traits_info;
            int number = a_bitmap_info->get_width();
            a_bitmap_info = m_unk_34.m_traits_info;
            memset(reinterpret_cast<void *>(m_unk_3C), 0, number * a_bitmap_info->get_height() * m_unk_38);
        }
    }
    return m_unk_3C;
}

void gameswf::texture_cache::unlock_all(gameswf::player_context *a_player_context)
{
    gameswf::bitmap_info *a_bitmap_info;
    gameswf::texture_cache *a_texture_cache = a_player_context->m_glyph_provider->m_texture_cache;
    if (a_texture_cache != 0 && a_texture_cache->m_unk_3C) {
        a_bitmap_info = a_texture_cache->m_unk_34.m_traits_info;
        a_bitmap_info->unlock();
        a_texture_cache->m_unk_3C = 0;
    }
    gameswf::bitmap_glyph_texture_cache *a_bitmap_glyph_texture_cache = a_player_context->m_default_bitmap_glyph_provider->m_bitmap_glyph_texture_cache;
    if (a_bitmap_glyph_texture_cache != 0 && a_bitmap_glyph_texture_cache->m_unk_3C) {
        a_bitmap_info = a_bitmap_glyph_texture_cache->m_unk_34.m_traits_info;
        a_bitmap_info->unlock();
        a_bitmap_glyph_texture_cache->m_unk_3C = 0;
    }
}
