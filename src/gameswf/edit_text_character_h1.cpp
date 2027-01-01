// Based on public-domain gameswf (r1714): gameswf_text.cpp

#include "gameswf/edit_text_character.h"
#include "gameswf/edit_text_character_def.h"
#include "gameswf/as_value.h"
#include "gameswf/character.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include "functions.h"

namespace gameswf {

enum {
    M_TEXT = 22,
    M_HTMLTEXT = 23,
    M_TEXTWIDTH = 24,
    M_TEXTHEIGHT = 25,
    M_TEXTCOLOR = 26,
    M_BORDER = 27,
    M_MULTILINE = 28,
    M_WORDWRAP = 29,
    M_TYPE = 30,
    M_BACKGROUNDCOLOR = 31,
    M_PASSWORD = 40
};

unsigned int get_standard_member(const tu_stringi &name);

bool edit_text_character::get_member(const tu_stringi &name, as_value *val)
{
    const char *type_name = m_character_def->m_unk_4B ? "dynamic" : "input";
    int std_member = get_standard_member(name);
    switch (std_member) {
    default:
        break;
    case M_TEXT:
        val->set_tu_string(m_tu_string);
        break;
    case M_HTMLTEXT:
        val->set_tu_string(m_tu_string);
        break;
    case M_TEXTCOLOR:
        val->set_double(static_cast<double>((m_unk_190 << 16) + (m_unk_191 << 8) + m_unk_192));
        break;
    case M_TEXTWIDTH:
        val->set_double((m_rect.m_unk_4 - m_rect.m_unk_0) / 20.0f);
        break;
    case M_TEXTHEIGHT:
        val->set_double((m_rect.m_unk_C - m_rect.m_unk_8) / 20.0f);
        break;
    case M_BORDER:
        val->set_bool(m_character_def->m_unk_4E);
        break;
    case M_MULTILINE:
        val->set_bool(m_character_def->m_unk_49);
        break;
    case M_WORDWRAP:
        val->set_bool(m_character_def->m_unk_48);
        break;
    case M_TYPE:
        val->set_tu_string(tu_string(!m_character_def->m_unk_4B ? "input" : "dynamic"));
        break;
    case M_BACKGROUNDCOLOR:
        val->set_double(static_cast<double>((m_unk_1B4 << 16) | (m_unk_1B5 << 8) | m_unk_1B6));
        break;
    }
    if (get_builtin(static_cast<builtin_object>(6), name, val))
        return true;
    return character::get_member(name, val);
}

} // namespace gameswf
