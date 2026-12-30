#include "gameswf/sprite_instance.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/character.h"
#include "gameswf/smart_ptr_proxy.h"

bool gameswf::sprite_instance::hit_test(float value, float value2)
{
    return hit_test(value, value2, 1);
}

bool gameswf::sprite_instance::is_enabled() const
{
    if (!m_unk_EA) {
        return 0;
    }
    gameswf::character *a_character = m_smart_ptr_proxy.m_player;
    if (!a_character) {
        return 1;
    }
    if (!m_smart_ptr_proxy.m_unk_0->m_unk_4) {
        reinterpret_cast<const gameswf::smart_ptr_proxy *>(&m_smart_ptr_proxy)->set_ref(0);
        m_smart_ptr_proxy.m_player = 0;
        return 1;
    }
    return a_character->is_enabled();
}
