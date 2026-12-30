#include "gameswf/sprite_definition.h"
#include "gameswf/bitmap_info.h"
#include "gameswf/jpeg.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/movie_definition.h"
#include "gameswf/tu_string.h"

void gameswf::sprite_definition::add_bitmap_info(gameswf::bitmap_info *a_bitmap_info)
{
}

char gameswf::sprite_definition::get_bitmap_info(int value) const
{
    return '\0';
}

void gameswf::sprite_definition::set_jpeg_loader(gameswf::jpeg::input *value)
{
}

gameswf::create_bitmaps_flag gameswf::sprite_definition::get_create_bitmaps() const
{
    return static_cast<gameswf::create_bitmaps_flag>(0);
}

int gameswf::sprite_definition::get_bitmap_info_count() const
{
    return 0;
}

void gameswf::sprite_definition::visit_imported_movies(gameswf::movie_definition::import_visitor *a_import_visitor)
{
}

void gameswf::sprite_definition::add_import(const gameswf::tu_string &a_tu_string, int value, const gameswf::tu_string &a_tu_string2)
{
}

gameswf::create_font_shapes_flag gameswf::sprite_definition::get_create_font_shapes() const
{
    return static_cast<gameswf::create_font_shapes_flag>(0);
}

gameswf::jpeg::input *gameswf::sprite_definition::get_jpeg_loader()
{
    return 0;
}
