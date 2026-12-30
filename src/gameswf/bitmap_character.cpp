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

bool gameswf::bitmap_character::is(int value) const
{
    if (value == 0x21) {
        return true;
    }
    return value == 10;
}

gameswf::bitmap_character::~bitmap_character()
{
    if (m_bitmap_info) {
        m_bitmap_info->drop_ref();
    }
}

bool gameswf::bitmap_character::point_test_local(float value, float value2)
{
    if (!(m_rect.m_unk_0 > value) && !(m_rect.m_unk_4 < value) && !(m_rect.m_unk_8 > value2)) {
        return !(m_rect.m_unk_C < value2);
    }
    return 0;
}
