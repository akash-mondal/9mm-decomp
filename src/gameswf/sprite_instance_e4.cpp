#include "gameswf/sprite_instance.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/character.h"
#include "gameswf/smart_ptr_proxy.h"
#include "gameswf/character_def.h"
#include "gameswf/movie_definition_sub.h"
#include "gameswf/tu_string.h"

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

gameswf::character_def *gameswf::sprite_instance::find_exported_resource(const gameswf::tu_string &a_tu_string)
{
    gameswf::character_def *a_character_def;
    gameswf::movie_definition_sub *a_movie_definition_sub = get_movie_definition();
    if (a_movie_definition_sub && a_movie_definition_sub->is(8)) {
        if ((a_character_def = a_movie_definition_sub->get_exported_resource(a_tu_string))) return a_character_def;
    }
    gameswf::character *a_character = m_smart_ptr_proxy.m_player;
    if (!((gameswf::character*)m_smart_ptr_proxy.m_player)) return 0;
    if (!m_smart_ptr_proxy.m_unk_0->m_unk_4) {
        reinterpret_cast<gameswf::smart_ptr_proxy *>(&m_smart_ptr_proxy)->set_ref(0);
        m_smart_ptr_proxy.m_player = 0;
        return 0;
    }
    return a_character->find_exported_resource(a_tu_string);
}
