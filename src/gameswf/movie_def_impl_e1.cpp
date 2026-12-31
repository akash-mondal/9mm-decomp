#include "gameswf/movie_def_impl.h"
#include "gameswf/jpeg.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/bitmap_info.h"
#include "gameswf/character.h"
#include "gameswf/root.h"
#include "gameswf/abc_def.h"
#include "gameswf/tu_string.h"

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

int gameswf::movie_def_impl::get_bitmap_info_count() const
{
    return m_unk_9C.m_unk_4;
}

int gameswf::movie_def_impl::get_file_bytes() const
{
    return m_file_bytes;
}

void gameswf::movie_def_impl::add_bitmap_info(gameswf::bitmap_info *a_bitmap_info)
{
    m_unk_9C.push_back(a_bitmap_info);
}

void gameswf::movie_def_impl::add_abc(gameswf::tu_string &a_tu_string, gameswf::abc_def *a_abc_def)
{
    m_unk_118.set_ref(a_abc_def);
    m_tu_string.operator=(a_tu_string);
}

gameswf::root *gameswf::movie_def_impl::create_instance()
{
    gameswf::root *a_root = create_root();
    gameswf::character *a_character = a_root->get_root_movie();
    a_character->execute_frame_tags(0, 0);
    return a_root;
}

gameswf::bitmap_info *gameswf::movie_def_impl::get_bitmap_info(int value) const
{
    return reinterpret_cast<gameswf::bitmap_info **>(m_unk_9C.m_unk_0)[value];
}
