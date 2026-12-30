#include "gameswf/bitmap_info.h"
#include "functions.h"
#include "globals.h"

int gameswf::bitmap_info::get_internal_height() const
{
    return get_height();
}

int gameswf::bitmap_info::get_internal_width() const
{
    return get_width();
}

void gameswf::bitmap_info::set_min_filter(gameswf::bitmap_info::filter_mode value)
{
}

int gameswf::bitmap_info::get_width() const
{
    return 0;
}

int gameswf::bitmap_info::lock()
{
    return 0;
}

bool gameswf::bitmap_info::is_layout() const
{
    return 0;
}

void gameswf::bitmap_info::set_mag_filter(gameswf::bitmap_info::filter_mode value)
{
}
