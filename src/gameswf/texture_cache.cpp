#include "gameswf/texture_cache.h"
#include "gameswf/bitmap_info.h"
#include "functions.h"
#include "globals.h"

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
