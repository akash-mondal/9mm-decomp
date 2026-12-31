#include "gameswf/default_bitmap_glyph_provider.h"
#include "gameswf/default_bitmap_font_entity.h"
#include "functions.h"
#include "globals.h"

gameswf::default_bitmap_glyph_provider::~default_bitmap_glyph_provider()
{
}

gameswf::default_bitmap_font_entity *gameswf::default_bitmap_glyph_provider::get_font_entity_impl(const gameswf::tu_string &name)
{
    return new (swf::MEM_HINT_0) gameswf::default_bitmap_font_entity(this, name);
}
