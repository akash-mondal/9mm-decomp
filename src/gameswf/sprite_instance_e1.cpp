#include "gameswf/sprite_instance.h"
#include "gameswf/character.h"
#include "functions.h"
#include "globals.h"

void gameswf::sprite_instance::remove_display_object(int value, int value2)
{
    m_display_list.remove_display_object(value, value2);
}

gameswf::character::play_state gameswf::sprite_instance::get_play_state() const
{
    return static_cast<gameswf::character::play_state>(m_play_state);
}
