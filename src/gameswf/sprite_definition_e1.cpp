#include "gameswf/sprite_definition.h"
#include "gameswf/tu_string.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/abc_def.h"
#include "gameswf/character.h"
#include "gameswf/player.h"
#include "gameswf/root.h"

void gameswf::sprite_definition::add_symbol_class(int value, const gameswf::tu_string &a_tu_string)
{
}

float gameswf::sprite_definition::get_width_pixels() const
{
    return 1.0f;
}

void gameswf::sprite_definition::add_frame_label(int value, const gameswf::tu_string &a_tu_string)
{
}

void gameswf::sprite_definition::add_scene(int value, const gameswf::tu_string &a_tu_string)
{
}

void gameswf::sprite_definition::add_abc(gameswf::tu_string &a_tu_string, gameswf::abc_def *a_abc_def)
{
}

float gameswf::sprite_definition::get_height_pixels() const
{
    return 1.0f;
}

gameswf::character *gameswf::sprite_definition::create_character_instance(gameswf::character *a_character, int value)
{
    gameswf::root *a_root = a_character->get_root();
    if (m_unk_18.m_player && !m_unk_18.m_weak_proxy->m_unk_4) {
        m_unk_18.set_ref(0);
        m_unk_18.m_player = 0;
    }
    gameswf::player *a_player = reinterpret_cast<gameswf::player *>(m_unk_18.m_player);
    return a_player->create_sprite_instance(this, a_root, a_character, value);
}

int gameswf::sprite_definition::get_version() const
{
    if (m_movie_definition_sub) {
        return m_movie_definition_sub->get_version();
    }
    return 0;
}
