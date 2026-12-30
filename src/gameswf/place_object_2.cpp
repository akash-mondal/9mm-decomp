#include "gameswf/place_object_2.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/character.h"

unsigned short gameswf::place_object_2::get_depth() const
{
    return m_depth;
}

bool gameswf::place_object_2::is_place_tag() const
{
    return 1;
}

void gameswf::place_object_2::execute_state(gameswf::character *a_character)
{
    execute(a_character);
}
