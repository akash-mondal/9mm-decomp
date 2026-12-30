#include "gameswf/bitmap_character.h"
#include "gameswf/bitmap_info.h"
#include "gameswf/rect.h"
#include "functions.h"
#include "globals.h"

gameswf::bitmap_info *gameswf::bitmap_character::get_bitmap_info()
{
    return m_bitmap_info;
}

void gameswf::bitmap_character::get_bound(gameswf::rect *a_rect)
{
    a_rect->m_unk_0 = m_rect.m_unk_0;
    a_rect->m_unk_4 = m_rect.m_unk_4;
    a_rect->m_unk_8 = m_rect.m_unk_8;
    a_rect->m_unk_C = m_rect.m_unk_C;
}
