#include "gameswf/sprite_definition.h"
#include "gameswf/tu_file.h"
#include "gameswf/character_def.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/font.h"
#include "gameswf/tu_string.h"
#include "gameswf/array.h"
#include "gameswf/execute_tag.h"

void gameswf::sprite_definition::add_character(int value, gameswf::character_def *a_character_def)
{
    gameswf::log_error("add_character tag appears in sprite tags!\n");
}

void gameswf::sprite_definition::output_cached_data(gameswf::tu_file *a_tu_file, const gameswf::cache_options &cache_options2)
{
}

void gameswf::sprite_definition::add_font(int value, gameswf::font *a_font)
{
    gameswf::log_error("add_font tag appears in sprite tags!\n");
}

void gameswf::sprite_definition::export_resource(const gameswf::tu_string &a_tu_string, gameswf::character_def *a_character_def)
{
    gameswf::log_error("can\'t export from sprite\n");
}

gameswf::array<gameswf::execute_tag *> *gameswf::sprite_definition::get_playlist(int value)
{
    return reinterpret_cast<void *>(value * 0x10 + reinterpret_cast<int>(m_unk_48.m_unk_0));
}
