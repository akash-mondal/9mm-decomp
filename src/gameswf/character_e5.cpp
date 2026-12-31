#include "gameswf/character.h"
#include "functions.h"
#include "globals.h"

void gameswf::character::construct()
{
}

float gameswf::character::get_movie_fps()
{
    return 0.0f;
}

bool gameswf::character::get_movie_height()
{
    return 0;
}

bool gameswf::character::get_movie_width()
{
    return 0;
}

bool gameswf::character::get_movie_version()
{
    return 0;
}

void gameswf::character::advance(float value)
{
    m_unk_9D = 0;
}

int gameswf::character::get_loading_frame() const
{
    return -1;
}

bool gameswf::character::has_keypress_event()
{
    return 0;
}

bool gameswf::character::can_handle_mouse_event()
{
    return 0;
}

bool gameswf::character::get_accept_anim_moves() const
{
    return 1;
}

bool gameswf::character::goto_frame(int value)
{
    return 0;
}

bool gameswf::character::has_looped() const
{
    return 0;
}

int gameswf::character::get_frame_count() const
{
    return -1;
}

int gameswf::character::get_current_frame() const
{
    return -1;
}
