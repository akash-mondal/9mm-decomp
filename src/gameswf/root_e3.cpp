#include "gameswf/root.h"
#include "gameswf/character.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/rect.h"
#include "gameswf/movie_def_impl.h"
#include "gameswf/tu_stringi.h"

void gameswf::root::set_root_movie(gameswf::character *value)
{
    m_root_movie.set_ref(value);
}

void gameswf::root::start_drag(gameswf::character *a_character, bool enabled, bool enabled2, gameswf::rect &a_rect)
{
    if (m_drag_state.m_character) {
        m_drag_state.m_character = 0;
    }
    m_drag_state.m_character = a_character;
    m_drag_state.m_unk_5 = enabled;
    m_drag_state.m_unk_6 = enabled2;
    m_drag_state.m_unk_8 = a_rect.m_unk_0;
    m_drag_state.m_unk_C = a_rect.m_unk_8;
    m_drag_state.m_unk_10 = a_rect.m_unk_4;
    m_drag_state.m_unk_14 = a_rect.m_unk_C;
    m_drag_state.m_unk_4 = 0;
    a_character->notify_need_advance();
}

void gameswf::root::set_display_viewport(int value, int value2, int value3, int value4)
{
    if (m_unk_14 != value || m_unk_18 != value2 || m_unk_1C != value3 || m_unk_20 != value4) {
        m_unk_14 = value;
        m_unk_18 = value2;
        m_unk_1C = value3;
        m_unk_20 = value4;
        set_display_bounds(value, value2, value3, value4, static_cast<gameswf::scale_mode>(0));
    }
}

void gameswf::root::display()
{
    if (!m_root_movie.m_traits_info->m_unk_9B) {
        return;
    }
    if (!m_unk_84) {
        advance(1.0f, 0);
    }
    begin_display();
    gameswf::character *a_character = m_root_movie.m_traits_info;
    if (a_character) {
        a_character->display();
    }
    flush_buffered_text();
    end_display();
}

void gameswf::root::flush_buffered_text()
{
    int i;
    if (m_unk_98.m_unk_4 > 0) {
        m_unk_86 = 1;
        for (i = 0; i < m_unk_98.m_unk_4; i = i + 1) {
            gameswf::character *a_character = m_unk_98.m_unk_0[i].m_traits_info;
            a_character->display();
        }
        m_unk_86 = 0;
        m_unk_98.resize(0);
    }
}

int gameswf::root::get_movie_width()
{
    gameswf::movie_def_impl *a_movie_def_impl = m_unk_C.m_traits_info;
    return static_cast<int>(a_movie_def_impl->get_width_pixels());
}

bool gameswf::root::goto_labeled_frame(const gameswf::tu_stringi &a_tu_stringi)
{
    int number = -1;
    gameswf::movie_def_impl *a_movie_def_impl = m_unk_C.m_traits_info;
    if (!a_movie_def_impl->get_labeled_frame(a_tu_stringi, &number)) {
        return 0;
    }
    gameswf::character *a_character = m_root_movie.m_traits_info;
    a_character->goto_frame(number);
    return 1;
}
