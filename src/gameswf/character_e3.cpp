#include "gameswf/character.h"
#include "gameswf/movie_definition.h"
#include "gameswf/cxform.h"
#include "gameswf/effect.h"
#include "gameswf/matrix.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/action_buffer.h"
#include "gameswf/tu_string.h"
#include "gameswf/sprite_instance.h"
#include "gameswf/character_def.h"
#include "gameswf/generic_character.h"

void gameswf::character::execute_frame_tags(int value, bool enabled)
{
}

void gameswf::character::replace_display_object(gameswf::character *a_character, const char *text, int value, const gameswf::cxform *a_cxform, const gameswf::matrix *a_matrix, const gameswf::effect *a_effect, float value2, unsigned short value3)
{
}

gameswf::character *gameswf::character::replace_me(gameswf::movie_definition *a_movie_definition)
{
    return 0;
}

void gameswf::character::remove_display_object(gameswf::character *a_character)
{
}

void gameswf::character::set_drag_state(const gameswf::character::drag_state &value)
{
}

void gameswf::character::remove_display_object(const gameswf::tu_string &a_tu_string)
{
}

gameswf::sprite_instance *gameswf::character::clone_display_object(const gameswf::tu_string &a_tu_string, int value)
{
    return 0;
}

void gameswf::character::add_action_buffer(gameswf::action_buffer *a_action_buffer)
{
}

void gameswf::character::remove_display_object(int value, int value2)
{
}

void gameswf::character::replace_display_object(unsigned short value, const char *text, int value2, const gameswf::cxform *a_cxform, const gameswf::matrix *a_matrix, const gameswf::effect *a_effect, float value3, unsigned short value4)
{
}

void gameswf::character::move_display_object(int value, const gameswf::cxform *a_cxform, const gameswf::matrix *a_matrix, const gameswf::effect *a_effect, float value2, unsigned short value3)
{
}

gameswf::generic_character *gameswf::character::replace_me(gameswf::character_def *a_character_def)
{
    return 0;
}

void gameswf::character::clear_display_objects()
{
}

int gameswf::character::find_previous_replace_or_add_tag(int value, int value2, int value3)
{
    return 0;
}
