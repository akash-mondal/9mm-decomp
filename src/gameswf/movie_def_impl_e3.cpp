#include "gameswf/movie_def_impl.h"
#include "gameswf/tu_string.h"
#include "functions.h"
#include "globals.h"

void gameswf::movie_def_impl::add_symbol_class(int value, const gameswf::tu_string &a_tu_string)
{
    m_unk_11C.add(value, a_tu_string);
}

void gameswf::movie_def_impl::add_scene(int value, const gameswf::tu_string &a_tu_string)
{
    m_unk_120.add(value, a_tu_string);
}

void gameswf::movie_def_impl::add_frame_label(int value, const gameswf::tu_string &a_tu_string)
{
    m_unk_124.add(value, a_tu_string);
}
