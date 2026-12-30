#include "gameswf/font.h"
#include "gameswf/tu_file.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/shape_character_def.h"

void gameswf::font::input_cached_data(gameswf::tu_file *a_tu_file)
{
}

void gameswf::font::output_cached_data(gameswf::tu_file *a_tu_file, const gameswf::cache_options &cache_options2)
{
}

gameswf::shape_character_def *gameswf::font::get_glyph_by_index(int value) const
{
    if (m_unk_20.m_unk_4 > value) {
        return reinterpret_cast<gameswf::shape_character_def **>(m_unk_20.m_unk_0)[value];
    }
    return 0;
}

void gameswf::font::copy_from(gameswf::font *a_font)
{
    m_tu_string.operator=(a_font->m_tu_string);
    m_unk_49 = a_font->m_unk_49;
    m_unk_4A = a_font->m_unk_4A;
    m_unk_4B = a_font->m_unk_4B;
    m_unk_4C = a_font->m_unk_4C;
    m_unk_4D = a_font->m_unk_4D;
    m_unk_4E = a_font->m_unk_4E;
    m_unk_54 = a_font->m_unk_54;
    m_unk_58 = a_font->m_unk_58;
    m_unk_5C = a_font->m_unk_5C;
    m_unk_74 = a_font->m_unk_74;
}
