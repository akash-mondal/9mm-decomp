#include "gameswf/root.h"
#include "gameswf/character.h"
#include "functions.h"
#include "globals.h"

void gameswf::root::call_method_args(const char *text, const char *text2, char *text3)
{
    gameswf::character *a_character = m_root_movie.m_traits_info;
    a_character->call_method_args(text, text2, text3);
}

void gameswf::root::set_visible(bool value)
{
    m_root_movie.m_traits_info->m_unk_9B = value;
}

void gameswf::root::set_variable(const char *text, const wchar_t *text2)
{
    gameswf::character *a_character = m_root_movie.m_traits_info;
    a_character->set_variable(text, text2);
}

int gameswf::root::get_movie_definition()
{
    gameswf::character *a_character = m_root_movie.m_traits_info;
    return reinterpret_cast<int>(a_character->get_movie_definition());
}

void gameswf::root::set_variable(const char *text, const char *text2)
{
    gameswf::character *a_character = m_root_movie.m_traits_info;
    a_character->set_variable(text, text2);
}

gameswf::character::play_state gameswf::root::get_play_state() const
{
    gameswf::character *a_character = m_root_movie.m_traits_info;
    return static_cast<gameswf::character::play_state>(a_character->get_play_state());
}

void gameswf::root::get_variable(const char *text) const
{
    gameswf::character *a_character = m_root_movie.m_traits_info;
    a_character->get_variable(text);
}
