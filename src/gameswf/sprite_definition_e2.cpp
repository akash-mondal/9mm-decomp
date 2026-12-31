#include "gameswf/sprite_definition.h"
#include "gameswf/bitmap_info.h"
#include "gameswf/jpeg.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/movie_definition.h"
#include "gameswf/tu_string.h"
#include "gameswf/sound_sample.h"
#include "gameswf/font.h"
#include "gameswf/button_character_definition.h"
#include "gameswf/bitmap_character_def.h"

void gameswf::sprite_definition::add_bitmap_info(gameswf::bitmap_info *a_bitmap_info)
{
}

gameswf::bitmap_info *gameswf::sprite_definition::get_bitmap_info(int) const
{
    return 0;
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

gameswf::button_character_definition *gameswf::sprite_definition::get_character_def(int value)
{
    return m_movie_definition_sub->get_character_def(value);
}

gameswf::font *gameswf::sprite_definition::get_exported_resource(const gameswf::tu_string &a_tu_string)
{
    return m_movie_definition_sub->get_exported_resource(a_tu_string);
}

const gameswf::sound_sample *gameswf::sprite_definition::get_sound_sample(int value)
{
    return m_movie_definition_sub->get_sound_sample(value);
}

gameswf::bitmap_character_def *gameswf::sprite_definition::get_bitmap_character(int value)
{
    return m_movie_definition_sub->get_bitmap_character(value);
}

gameswf::font *gameswf::sprite_definition::get_font(int value)
{
    return m_movie_definition_sub->get_font(value);
}
