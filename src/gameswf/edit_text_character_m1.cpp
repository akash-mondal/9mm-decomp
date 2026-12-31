// Adapted from public-domain gameswf/gameswf_text.cpp (src/libs/gameswf/port/gameswf/gameswf_text.cpp).
#include "gameswf/edit_text_character.h"
#include "gameswf/as_environment.h"
#include "gameswf/as_object.h"
#include "gameswf/as_value.h"
#include "gameswf/edit_text_character_def.h"
#include "gameswf/matrix.h"
#include "gameswf/point.h"
#include "gameswf/render_handler.h"
#include "gameswf/rgba.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"

namespace gameswf {

extern render_handler *s_render_handler;

void edit_text_character::show_cursor()
{
    float x = m_unk_174;
    float y = m_unk_178;
    float h = m_unk_194;

    float box[4];
    box[0] = x;
    box[1] = y;
    box[2] = x;
    box[3] = y + h;

    matrix mat = *get_world_matrix();
    if (s_render_handler)
        s_render_handler->set_matrix(mat);
    if (s_render_handler)
        s_render_handler->line_style_color(rgba(255, 0, 0, 255));
    if (s_render_handler)
        s_render_handler->line_style_width(40.0f);
    if (s_render_handler)
        s_render_handler->draw_line_strip(box, 2);
}

character *edit_text_character::get_topmost_mouse_entity(float x, float y)
{
    if (!m_unk_9B)
        return NULL;

    const matrix &m = *m_matrix;
    point p;
    m.transform_by_inverse(&p, point(x, y));

    const rect &r = m_character_def->m_rect;
    if (!(p.m_unk_0 < r.m_unk_0) && !(r.m_unk_4 < p.m_unk_0) &&
        !(p.m_unk_4 < r.m_unk_8) && !(r.m_unk_C < p.m_unk_4))
        return this;

    return NULL;
}

void edit_text_character::set_text(const tu_string &new_text, bool html)
{
    if (m_tu_string == new_text)
        return;

    m_tu_string = new_text;
    if (m_character_def->m_unk_64 > 0 && m_tu_string.length() > m_character_def->m_unk_64)
        m_tu_string.resize(m_character_def->m_unk_64);

    format_text(html);
}

int edit_text_character::set_text_value(const tu_string &new_text, bool html)
{
    set_text(new_text, html);

    if (m_character_def->m_unk_34.size() > 0) {
        as_object *ch = m_smart_ptr_proxy.get_ptr();
        tu_string path;
        tu_string var = m_character_def->m_unk_34;
        if (as_environment::parse_path(m_character_def->m_unk_34, &path, &var))
            ch = ch->find_target(path.c_str());

        if (ch)
            ch->set_member(tu_stringi(var), as_value(new_text.c_str()));
    }

    return 0;
}

const char *edit_text_character::to_string()
{
    if (m_character_def->m_unk_34.size() > 0) {
        as_object *ch = m_smart_ptr_proxy.get_ptr();
        tu_string path;
        tu_string var = m_character_def->m_unk_34;
        if (as_environment::parse_path(m_character_def->m_unk_34, &path, &var))
            ch = ch->find_target(path.c_str());

        if (ch) {
            as_value val;
            if (ch->get_member(tu_stringi(var), &val) && val.to_object() != this) {
                if (*val.to_tu_string() != m_tu_string)
                    set_text(val.to_tu_string()->c_str(), false);
            }
        }
    }

    return m_tu_string.c_str();
}

}
