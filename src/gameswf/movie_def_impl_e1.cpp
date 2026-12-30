#include "gameswf/movie_def_impl.h"
#include "gameswf/jpeg.h"
#include "functions.h"
#include "globals.h"

void gameswf::movie_def_impl::set_jpeg_loader(gameswf::jpeg::input *value)
{
    m_jpeg_loader = value;
}

int gameswf::movie_def_impl::get_loaded_bytes() const
{
    return m_loaded_bytes;
}

int gameswf::movie_def_impl::get_version() const
{
    return m_version;
}

void gameswf::movie_def_impl::set_frame_rate(float value)
{
    m_frame_rate = value;
}

float gameswf::movie_def_impl::get_frame_rate() const
{
    return m_frame_rate;
}

gameswf::jpeg::input *gameswf::movie_def_impl::get_jpeg_loader()
{
    return m_jpeg_loader;
}
