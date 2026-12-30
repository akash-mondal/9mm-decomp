#include "gameswf/character.h"
#include "gameswf/as_environment.h"
#include "gameswf/as_object.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/character_def.h"
#include "gameswf/rect.h"
#include "gameswf/matrix.h"
#include "gameswf/smart_ptr_proxy.h"
#include "gameswf/cxform.h"

void gameswf::character::enumerate(gameswf::as_environment *a_as_environment) throw()
{
    gameswf::as_object::enumerate(a_as_environment);
}

void gameswf::character::get_bound(gameswf::rect *a_rect)
{
    gameswf::character_def *a_character_def = get_character_def();
    a_character_def->get_bound(a_rect);
    m_matrix->transform(a_rect);
}

gameswf::matrix *gameswf::character::get_world_matrix()
{
    gameswf::character *a_character;
    gameswf::character *a_character2 = 0;
    for (a_character = this; a_character; a_character = a_character->m_smart_ptr_proxy.m_player) {
        if (a_character->m_unk_99) {
            a_character2 = a_character;
        }
        if (a_character->m_smart_ptr_proxy.m_player && !a_character->m_smart_ptr_proxy.m_unk_0->m_unk_4) {
            reinterpret_cast<gameswf::smart_ptr_proxy *>(&a_character->m_smart_ptr_proxy)->set_ref(0);
            a_character->m_smart_ptr_proxy.m_player = 0;
        }
    }
    if (a_character2) {
        a_character2->update_world_matrix();
    }
    return &m_unk_78;
}

float *gameswf::character::get_world_cxform()
{
    gameswf::character *a_character;
    gameswf::character *a_character2 = 0;
    for (a_character = this; a_character; a_character = a_character->m_smart_ptr_proxy.m_player) {
        if (a_character->m_unk_9A) {
            a_character2 = a_character;
        }
        if (a_character->m_smart_ptr_proxy.m_player && !a_character->m_smart_ptr_proxy.m_unk_0->m_unk_4) {
            reinterpret_cast<gameswf::smart_ptr_proxy *>(&a_character->m_smart_ptr_proxy)->set_ref(0);
            a_character->m_smart_ptr_proxy.m_player = 0;
        }
    }
    if (a_character2) {
        a_character2->update_world_cxform();
    }
    return &m_unk_58.m_unk_0;
}

void gameswf::character::set_matrix(const gameswf::matrix &value)
{
    if (!m_custom) {
        gameswf::character::custom *a_custom = new (swf::MEM_HINT_0) gameswf::character::custom;
        m_custom = a_custom;
    }
    gameswf::character::custom *a_custom2 = m_custom;
    a_custom2->m_matrix.m_unk_0 = value.m_unk_0;
    a_custom2->m_matrix.m_unk_4 = value.m_unk_4;
    a_custom2->m_matrix.m_unk_8 = value.m_unk_8;
    a_custom2->m_matrix.m_unk_C = value.m_unk_C;
    a_custom2->m_matrix.m_unk_10 = value.m_unk_10;
    a_custom2->m_matrix.m_unk_14 = value.m_unk_14;
    m_matrix = &m_custom->m_matrix;
    m_unk_99 = 1;
}

void gameswf::character::set_cxform(const gameswf::cxform &value)
{
    if (!m_custom) {
        gameswf::character::custom *a_custom = new (swf::MEM_HINT_0) gameswf::character::custom;
        m_custom = a_custom;
    }
    gameswf::character::custom *a_custom2 = m_custom;
    a_custom2->m_unk_0 = value.m_unk_0;
    a_custom2->m_unk_4 = value.m_unk_4;
    a_custom2->m_unk_8 = value.m_unk_8;
    a_custom2->m_unk_C = value.m_unk_C;
    a_custom2->m_unk_10 = value.m_unk_10;
    a_custom2->m_unk_14 = value.m_unk_14;
    a_custom2->m_unk_18 = value.m_unk_18;
    a_custom2->m_unk_1C = value.m_unk_1C;
    m_unk_48 = m_custom;
    m_unk_9A = 1;
}
