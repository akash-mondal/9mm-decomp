#include "gameswf/generic_character.h"
#include "gameswf/character_def.h"
#include "functions.h"
#include "globals.h"

gameswf::character_def *gameswf::generic_character::get_character_def()
{
    return m_character_def;
}
