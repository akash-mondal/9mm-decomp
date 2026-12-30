#include "gameswf/character.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/as_value.h"
#include "gameswf/rgba.h"

bool gameswf::character::get_userdata()
{
    return 0;
}

void gameswf::character::stop_drag()
{
}

void gameswf::character::set_userdata(void *value)
{
}

void gameswf::character::attach_display_callback(const char *text, void (*a2)(void *), void *data)
{
}

const char *gameswf::character::get_variable(const char *text) const
{
    return "";
}

void gameswf::character::set_variable(const char *text, const wchar_t *text2)
{
}

void gameswf::character::set_variable(const char *text, const char *text2)
{
}

void gameswf::character::set_display_bounds(int value, int value2, int value3, int value4)
{
}

void gameswf::character::set_display_viewport(int value, int value2, int value3, int value4)
{
}

float gameswf::character::get_background_alpha() const
{
    return 1.0f;
}

void gameswf::character::set_background_alpha(float value)
{
}

void gameswf::character::set_background_color(const gameswf::rgba &value)
{
}

void gameswf::character::call_frame_actions(const gameswf::as_value &a_as_value)
{
}

void gameswf::character::update_matrices()
{
    if (m_unk_99) {
        update_world_matrix();
    }
    if (m_unk_9A) {
        update_world_cxform();
    }
}
