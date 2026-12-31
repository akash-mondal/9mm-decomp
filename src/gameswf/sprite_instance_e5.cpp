#include "gameswf/sprite_instance.h"
#include "gameswf/root.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/movie_definition_sub.h"
#include "gameswf/rgba.h"
#include "gameswf/character.h"

int gameswf::sprite_instance::get_loading_frame() const
{
    return m_movie_definition[1].m_unk_4;
}

const char *gameswf::sprite_instance::_typeof()
{
    return "movieclip";
}

float gameswf::sprite_instance::get_pixel_scale() const
{
    gameswf::root *a_root = m_root;
    return a_root->get_pixel_scale();
}

int gameswf::sprite_instance::get_frame_count() const
{
    gameswf::movie_definition_sub *a_movie_definition_sub = m_movie_definition;
    return a_movie_definition_sub->get_frame_count();
}

void gameswf::sprite_instance::set_background_color(const gameswf::rgba &value)
{
    m_root->set_background_color(value);
}

void gameswf::sprite_instance::get_mouse_state(int *values, int *values2, int *values3)
{
    m_root->get_mouse_state(values, values2, values3);
}

bool gameswf::sprite_instance::get_character(int value)
{
    return 0;
}

float gameswf::sprite_instance::get_background_alpha() const
{
    gameswf::root *a_root = m_root;
    return a_root->get_background_alpha();
}

gameswf::character *gameswf::sprite_instance::get_root_movie()
{
    gameswf::root *a_root = m_root;
    return a_root->get_root_movie();
}

int gameswf::sprite_instance::get_current_frame() const
{
    return static_cast<short>(m_current_frame);
}
