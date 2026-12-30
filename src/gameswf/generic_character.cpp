#include "gameswf/generic_character.h"
#include "gameswf/character_def.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/character.h"
#include "gameswf/player.h"

gameswf::character_def *gameswf::generic_character::get_character_def()
{
    return m_character_def;
}

void gameswf::generic_character::display()
{
    update_matrices();
    m_character_def->display(this);
    if (m_custom && m_custom->m_unk_60) {
        do_display_callback();
    }
}

gameswf::generic_character::generic_character(gameswf::player *a_player, gameswf::character_def *a_character_def, gameswf::character *a_character, int value)
    : gameswf::character(a_player, a_character, value, 3)
{
    m_character_def = a_character_def;
    if (a_character_def) {
        a_character_def->add_ref();
    }
    m_unk_9D = 0;
}
