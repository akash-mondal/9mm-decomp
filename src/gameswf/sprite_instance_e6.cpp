#include "gameswf/sprite_instance.h"
#include "gameswf/movie_definition_sub.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/character_def.h"

gameswf::movie_definition_sub *gameswf::sprite_instance::get_movie_definition()
{
    return m_movie_definition;
}

gameswf::character_def *gameswf::sprite_instance::get_character_def()
{
    return m_movie_definition;
}
