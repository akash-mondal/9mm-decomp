#include "gameswf/movie_def_impl.h"
#include "gameswf/array.h"
#include "gameswf/execute_tag.h"
#include "functions.h"
#include "globals.h"

gameswf::array<gameswf::execute_tag *> *gameswf::movie_def_impl::get_init_actions(int value)
{
    return reinterpret_cast<void *>(value * 0x10 + reinterpret_cast<int>(m_unk_64.m_unk_0));
}
