#include "gameswf/set_background_color.h"
#include "gameswf/character.h"
#include "functions.h"
#include "globals.h"

gameswf::set_background_color::~set_background_color()
{
}

void gameswf::set_background_color::execute_state(gameswf::character *a_character)
{
    execute(a_character);
}
