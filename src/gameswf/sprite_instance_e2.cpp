#include "gameswf/sprite_instance.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/action_buffer.h"
#include "gameswf/array.h"
#include "gameswf/as_environment.h"
#include "gameswf/tu_string.h"

void gameswf::sprite_instance::set_fps(float value)
{
    m_root->set_frame_rate(value);
}

void gameswf::sprite_instance::do_actions(const gameswf::array<gameswf::action_buffer *> &a_array)
{
    int i;
    for (i = 0; i < a_array.m_unk_4; i = i + 1) {
        gameswf::as_environment *a_as_environment = get_environment();
        a_array.m_unk_0[i]->execute(a_as_environment);
    }
}

void gameswf::sprite_instance::construct()
{
    if (!m_unk_EB) {
        m_movie_definition->instanciate_registered_class(this);
        m_display_list.construct();
        m_unk_EB = 1;
    }
}

void gameswf::sprite_instance::remove_display_object(const gameswf::tu_string &a_tu_string)
{
    int number = m_display_list.get_character_by_name(a_tu_string);
    if (number) {
        remove_display_object(static_cast<unsigned int>(*reinterpret_cast<unsigned short *>(number + 0x94)), *reinterpret_cast<int *>(number + 0x38));
    }
}
