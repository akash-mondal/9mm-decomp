#include "gameswf/sprite_instance.h"
#include "gameswf/movie_def_impl.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/action_buffer.h"
#include "gameswf/array.h"

int gameswf::sprite_instance::get_file_bytes() const
{
    gameswf::movie_def_impl *a_movie_def_impl = static_cast<gameswf::movie_def_impl *>(m_movie_definition);
    if (a_movie_def_impl) {
        if (a_movie_def_impl->is(8)) {
            return a_movie_def_impl->get_file_bytes();
        }
    }
    return 0;
}

int gameswf::sprite_instance::get_loaded_bytes() const
{
    gameswf::movie_def_impl *a_movie_def_impl = static_cast<gameswf::movie_def_impl *>(m_movie_definition);
    if (a_movie_def_impl) {
        if (a_movie_def_impl->is(8)) {
            return a_movie_def_impl->get_loaded_bytes();
        }
    }
    return 0;
}

void gameswf::sprite_instance::do_init_actions()
{
    if (!m_unk_DC) {
        return;
    }
    add_ref();
    gameswf::array<gameswf::action_buffer *> *a_array = reinterpret_cast<gameswf::array<gameswf::action_buffer *> *>(m_unk_DC);
    gameswf::execute_actions(get_environment(), *a_array);
    reinterpret_cast<gameswf::array<gameswf::action_buffer *> *>(m_unk_DC)->resize(0);
    drop_ref();
}

int gameswf::sprite_instance::call_method_args(const char *text, const char *text2, char *text3)
{
    if (this) {
        add_ref();
    }
    int number = gameswf::call_method_parsed(get_environment(), this, text, text2, text3);
    drop_ref();
    return number;
}
