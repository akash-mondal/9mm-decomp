#include "gameswf/movie_def_impl.h"
#include "functions.h"
#include "globals.h"

bool gameswf::movie_def_impl::has_init_actions()
{
    return m_has_init_actions;
}

bool gameswf::movie_def_impl::is_multithread() const
{
    return m_unk_E4 != 0;
}
