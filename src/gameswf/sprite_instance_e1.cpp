#include "gameswf/sprite_instance.h"
#include "gameswf/character.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/action_buffer.h"
#include "gameswf/cxform.h"
#include "gameswf/effect.h"
#include "gameswf/matrix.h"
#include "gameswf/as_value.h"
#include "gameswf/tu_string.h"
#include "gameswf/movie_definition_sub.h"
#include "gameswf/tu_stringi.h"

void gameswf::sprite_instance::remove_display_object(int value, int value2)
{
    m_display_list.remove_display_object(value, value2);
}

gameswf::character::play_state gameswf::sprite_instance::get_play_state() const
{
    return static_cast<gameswf::character::play_state>(m_play_state);
}

void gameswf::sprite_instance::clear_display_objects()
{
    m_display_list.clear();
}

int gameswf::sprite_instance::get_highest_depth()
{
    return m_display_list.get_highest_depth();
}

void gameswf::sprite_instance::remove_display_object(gameswf::character *a_character)
{
    m_display_list.remove_display_object(a_character);
}

void gameswf::sprite_instance::move_display_object(int value, const gameswf::cxform *a_cxform, const gameswf::matrix *a_matrix, const gameswf::effect *a_effect, float value2, unsigned short value3)
{
    m_display_list.move_display_object(value, a_cxform, a_matrix, a_effect, value2, value3);
}

void gameswf::sprite_instance::stop_drag()
{
    m_root->stop_drag();
}

void gameswf::sprite_instance::add_action_buffer(gameswf::action_buffer *a_action_buffer)
{
    m_unk_BC.push_back(a_action_buffer);
}

bool gameswf::sprite_instance::can_handle_mouse_event()
{
    if (!is_enabled()) {
        return 0;
    }
    if (!m_unk_9C) {
        return sprite_can_handle_mouse_event_callback(this);
    }
    return 1;
}

bool gameswf::sprite_instance::goto_labeled_frame(const gameswf::tu_stringi &a_tu_stringi)
{
    int number = -1;
    gameswf::movie_definition_sub *a_movie_definition_sub = m_movie_definition;
    if (!a_movie_definition_sub->get_labeled_frame(a_tu_stringi, &number)) {
        return 0;
    }
    goto_frame(number);
    return 1;
}

gameswf::tu_string gameswf::sprite_instance::call_method(const char *text, gameswf::as_value *a_as_value, int value)
{
    return gameswf::call_method(get_environment(), this, text, a_as_value, value);
}
