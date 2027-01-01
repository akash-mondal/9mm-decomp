#include "gameswf/edit_text_character.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/character.h"
#include "gameswf/root.h"
#include "gameswf/smart_ptr_proxy.h"

void gameswf::edit_text_character::advance(float value)
{
    to_string();
}

bool gameswf::edit_text_character::can_handle_mouse_event()
{
    return static_cast<bool>(m_character_def->m_unk_4B ^ 1);
}

void gameswf::edit_text_character::recycle(gameswf::character *a_character, int value)
{
    gameswf::character::recycle(a_character, value);
    init(a_character, 0);
}

void gameswf::edit_text_character::Resize(const float &value)
{
    if (!m_unk_1B8) {
        m_unk_194 = m_unk_194 * value;
        m_unk_1B8 = 1;
    }
}

gameswf::root *gameswf::edit_text_character::get_root()
{
    if (m_smart_ptr_proxy.m_player && !m_smart_ptr_proxy.m_unk_0->m_unk_4) {
        reinterpret_cast<gameswf::smart_ptr_proxy *>(&m_smart_ptr_proxy)->set_ref(0);
        m_smart_ptr_proxy.m_player = 0;
    }
    gameswf::character *a_character = m_smart_ptr_proxy.m_player;
    return a_character->get_root();
}

void gameswf::edit_text_character::preload_glyphs()
{
    int i = 0;
    while (m_effect->m_unk_4.m_unk_4 > i) {
        preload_glyphs(&m_effect->m_unk_4.m_unk_0[i]);
        i += 1;
    }
    preload_glyphs(0);
}

bool gameswf::edit_text_character::hit_test(float value, float value2)
{
    return get_topmost_mouse_entity(value, value2) != 0;
}

gameswf::tu_string *gameswf::as_value::to_tu_string() const
{
	const int type = m_unk_1;
	if (type == 3)
	{
		return m_tu_string;
	}
	if (type == 4)
	{
		return m_tu_string;
	}
	static gameswf::tu_string s_dummy;
	return &s_dummy;
}

namespace gameswf {
static void display_glyph_records(character *inst, array<text_glyph_record> &records, movie_definition_sub *root_def, const point &offset, rgba *color, unsigned char gblur, unsigned char a, unsigned char b, render_cache *cache)
{
    if (s_render_handler == NULL) return;
    fill_style fs;
    line_style ls;
    array<fill_style> fills;
    fills.resize(1);
    for (int i = 0; i < records.size(); i++) {
        text_style *style = reinterpret_cast<text_style *>(&records[i]);
        style->resolve_font(root_def);
    }
}
}
