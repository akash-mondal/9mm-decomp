#include "gameswf/button_character_instance.h"
#include "gameswf/character_def.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/character.h"
#include "gameswf/smart_ptr_proxy.h"

gameswf::character_def *gameswf::button_character_instance::get_character_def()
{
    return m_character_def;
}

bool gameswf::button_character_instance::can_handle_mouse_event()
{
    return 1;
}

gameswf::character *gameswf::button_character_instance::get_root_movie()
{
    if (m_smart_ptr_proxy.m_player && !m_smart_ptr_proxy.m_unk_0->m_unk_4) {
        reinterpret_cast<gameswf::smart_ptr_proxy *>(&m_smart_ptr_proxy)->set_ref(0);
        m_smart_ptr_proxy.m_player = 0;
    }
    gameswf::character *a_character = m_smart_ptr_proxy.m_player;
    return a_character->get_root_movie();
}

void gameswf::button_character_instance::get_mouse_state(int *values, int *values2, int *values3)
{
    if (m_smart_ptr_proxy.m_player && !m_smart_ptr_proxy.m_unk_0->m_unk_4) {
        reinterpret_cast<gameswf::smart_ptr_proxy *>(&m_smart_ptr_proxy)->set_ref(0);
        m_smart_ptr_proxy.m_player = 0;
    }
    gameswf::character *a_character = m_smart_ptr_proxy.m_player;
    a_character->get_mouse_state(values, values2, values3);
}

bool gameswf::button_character_instance::hit_test(float value, float value2)
{
    return get_topmost_mouse_entity(value, value2) != 0;
}
