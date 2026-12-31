#include "gameswf/bitmap_character.h"
#include "gameswf/bitmap_info.h"
#include "gameswf/rect.h"
#include "functions.h"
#include "globals.h"

gameswf::bitmap_character::bitmap_character(gameswf::player *p, gameswf::bitmap_info *bi, gameswf::rect *r)
    : gameswf::bitmap_character_def(p),
      m_bitmap_info(bi)
{
    if (m_bitmap_info) {
        m_bitmap_info->add_ref();
    }
    m_rect.m_unk_8 = 0.0f;
    m_rect.m_unk_0 = 0.0f;
    m_rect.m_unk_4 = static_cast<float>(m_bitmap_info->get_width()) * 20.0f;
    m_rect.m_unk_C = static_cast<float>(m_bitmap_info->get_height()) * 20.0f;
    if (r) {
        m_rect.m_unk_0 = r->m_unk_0;
        m_rect.m_unk_4 = r->m_unk_4;
        m_rect.m_unk_8 = r->m_unk_8;
        m_rect.m_unk_C = r->m_unk_C;
    }
}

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
