#include "gameswf/character.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/render_state.h"
#include "gameswf/smart_ptr_proxy.h"
#include "gameswf/effect.h"

bool gameswf::character::is_enabled() const
{
    return 1;
}

void gameswf::character::set_display_callback(void (*a1)(gameswf::render_state &, void *), void *data)
{
    if (!m_custom) {
        gameswf::character::custom *a_custom = new (swf::MEM_HINT_0) gameswf::character::custom;
        m_custom = a_custom;
    }
    m_custom->m_unk_60 = a1;
    m_custom->m_unk_64 = data;
}

void gameswf::character::get_drag_state(gameswf::character::drag_state *a_drag_state)
{
    if (m_smart_ptr_proxy.m_player && !m_smart_ptr_proxy.m_unk_0->m_unk_4) {
        reinterpret_cast<gameswf::smart_ptr_proxy *>(&m_smart_ptr_proxy)->set_ref(0);
        m_smart_ptr_proxy.m_player = 0;
    }
    gameswf::character *a_character = m_smart_ptr_proxy.m_player;
    a_character->get_drag_state(a_drag_state);
}

gameswf::character *gameswf::character::get_root_movie()
{
    if (m_smart_ptr_proxy.m_player && !m_smart_ptr_proxy.m_unk_0->m_unk_4) {
        reinterpret_cast<gameswf::smart_ptr_proxy *>(&m_smart_ptr_proxy)->set_ref(0);
        m_smart_ptr_proxy.m_player = 0;
    }
    gameswf::character *a_character = m_smart_ptr_proxy.m_player;
    return a_character->get_root_movie();
}

void gameswf::character::set_effect(const gameswf::effect &value)
{
    if (!m_custom) {
        gameswf::character::custom *a_custom = new (swf::MEM_HINT_0) gameswf::character::custom;
        m_custom = a_custom;
    }
    gameswf::character::custom *a_custom2 = m_custom;
    a_custom2->m_unk_38 = value.m_unk_0;
    a_custom2->m_unk_3C = value.m_unk_4;
    m_effect = reinterpret_cast<gameswf::effect *>(&m_custom->m_unk_38);
}

void gameswf::character::get_mouse_state(int *values, int *values2, int *values3)
{
    if (m_smart_ptr_proxy.m_player && !m_smart_ptr_proxy.m_unk_0->m_unk_4) {
        reinterpret_cast<gameswf::smart_ptr_proxy *>(&m_smart_ptr_proxy)->set_ref(0);
        m_smart_ptr_proxy.m_player = 0;
    }
    gameswf::character *a_character = m_smart_ptr_proxy.m_player;
    a_character->get_mouse_state(values, values2, values3);
}
