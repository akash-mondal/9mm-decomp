#include "gameswf/execute_tag.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/character.h"

bool gameswf::execute_tag::is_place_tag() const
{
    return 0;
}

bool gameswf::execute_tag::is_remove_tag() const
{
    return 0;
}

void gameswf::execute_tag::execute_state_reverse(gameswf::character *a_character, int value)
{
    execute_state(a_character);
}

void gameswf::execute_tag::execute_state(gameswf::character *a_character)
{
}

void gameswf::execute_tag::execute(gameswf::character *a_character)
{
}

int gameswf::execute_tag::get_action_offset() const
{
    return -1;
}
