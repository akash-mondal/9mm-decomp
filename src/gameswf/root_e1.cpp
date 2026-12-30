#include "gameswf/root.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/movie_def_impl.h"
#include "gameswf/character.h"

void gameswf::root::set_userdata(void *value)
{
    m_userdata = value;
}

void *gameswf::root::get_userdata()
{
    return m_userdata;
}

void gameswf::root::get_movie_version()
{
    gameswf::movie_def_impl *a_movie_def_impl = m_unk_C.m_traits_info;
    a_movie_def_impl->get_version();
}

float gameswf::root::get_pixel_scale() const
{
    return m_pixel_scale;
}

void gameswf::root::get_mouse_state(int *values, int *values2, int *values3)
{
    *values = m_unk_3C;
    *values2 = m_unk_40;
    *values3 = m_unk_44;
}

void gameswf::root::notify_mouse_state(int value, int value2, int value3)
{
    m_unk_3C = value;
    m_unk_40 = value2;
    m_unk_44 = value3;
}

void gameswf::root::attach_display_callback(const char *text, void (*a2)(void *), void *data)
{
    gameswf::character *a_character = m_root_movie.m_traits_info;
    a_character->attach_display_callback(text, a2, data);
}

void gameswf::root::stop_drag()
{
    m_drag_state.m_character = 0;
}

gameswf::character *gameswf::root::get_root_movie()
{
    return m_root_movie.m_traits_info;
}
