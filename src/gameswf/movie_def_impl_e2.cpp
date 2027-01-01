#include "gameswf/movie_def_impl.h"
#include "gameswf/array.h"
#include "gameswf/execute_tag.h"
#include "functions.h"
#include "globals.h"

gameswf::array<gameswf::execute_tag *> *gameswf::movie_def_impl::get_init_actions(int value)
{
    return &m_unk_64[value];
}

gameswf::array<gameswf::execute_tag *> *gameswf::movie_def_impl::get_playlist(int value)
{
    return &m_unk_54[value];
}

float gameswf::movie_def_impl::get_width_pixels() const
{
    float amount = (m_rect.m_unk_4 - m_rect.m_unk_0) / 2e+01f;
    return ceilf(amount);
}

float gameswf::movie_def_impl::get_height_pixels() const
{
    float amount = (m_rect.m_unk_C - m_rect.m_unk_8) / 2e+01f;
    return ceilf(amount);
}
