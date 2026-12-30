#include "gameswf/movie_definition_sub.h"
#include "gameswf/stream.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/character.h"
#include "gameswf/fn_call.h"

void gameswf::null_loader(gameswf::stream *a_stream, int value, gameswf::movie_definition_sub *a_movie_definition_sub)
{
}

void gameswf::sprite_stop_drag(const gameswf::fn_call &a_fn_call)
{
    gameswf::character *a_character = static_cast<gameswf::character *>(gameswf::sprite_getptr(a_fn_call));
    if (a_fn_call.get_root()->m_drag_state.m_character == a_character) {
        a_fn_call.get_root()->stop_drag();
    }
}
