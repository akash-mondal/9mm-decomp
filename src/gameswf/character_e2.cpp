#include "gameswf/character.h"
#include "gameswf/character_def.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/tu_stringi.h"

void gameswf::character::set_play_state(gameswf::character::play_state value)
{
}

int gameswf::character::call_method_args(const char *text, const char *text2, char *text3)
{
    return 0;
}

gameswf::character_def *gameswf::character::get_character_def()
{
    return 0;
}

gameswf::character *gameswf::character::get_topmost_mouse_entity(float value, float value2)
{
    return 0;
}

bool gameswf::character::get_character(int value)
{
    return 0;
}

bool gameswf::character::goto_labeled_frame(const gameswf::tu_stringi &a_tu_stringi)
{
    return 0;
}

gameswf::character::play_state gameswf::character::get_play_state() const
{
    return static_cast<gameswf::character::play_state>(1);
}

float gameswf::character::get_pixel_scale() const
{
    return 1.0f;
}

bool gameswf::character::get_track_as_menu() const
{
    return 0;
}

void gameswf::character::display()
{
}

bool gameswf::character::hit_test(float value, float value2)
{
    return 0;
}
