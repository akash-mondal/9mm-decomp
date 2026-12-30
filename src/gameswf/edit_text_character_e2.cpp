#include "gameswf/edit_text_character.h"
#include "gameswf/character_def.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/character.h"

gameswf::character_def *gameswf::edit_text_character::get_character_def()
{
    return m_character_def;
}

void gameswf::edit_text_character::update_world_matrix()
{
    gameswf::character::update_world_matrix();
    m_render_cache.m_unk_61 = 1;
}

void gameswf::edit_text_character::update_world_cxform()
{
    gameswf::character::update_world_cxform();
    m_render_cache.m_unk_62 = 1;
}
