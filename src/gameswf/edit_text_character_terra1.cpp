// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
// Based on public-domain gameswf (r1714): gameswf_text.cpp

#include "gameswf/edit_text_character.h"
#include "gameswf/edit_text_character_def.h"
#include "gameswf/font.h"
#include "gameswf/glyph.h"
#include "gameswf/glyph_provider.h"
#include "gameswf/html_reader.h"
#include "gameswf/player.h"
#include "gameswf/player_context.h"
#include "gameswf/rect.h"
#include "gameswf/rgba.h"
#include "gameswf/root.h"
#include "gameswf/text_glyph_record.h"
#include "gameswf/text_style.h"
#include "gameswf/tu_string.h"
#include "functions.h"
#include <cstring>

namespace gameswf {

static void align_line_helper(
    array<text_glyph_record> &records,
    int align,
    int line_start,
    float box_width,
    float right_margin,
    float x,
    float &xcursor)
{
    if (align == 0)
        return;

    float extra = box_width - right_margin - x - 80.0f;
    if (align == 2)
        extra *= 0.5f;
    else if (align != 1)
        extra = 0.0f;

    for (int i = line_start; i < records.size(); ++i) {
        if (records[i].m_unk_1C)
            records[i].m_unk_10 += extra;
    }
    xcursor += extra;
}

void edit_text_character::format_text(bool html)
{
    m_render_cache.m_unk_60 = true;
    m_unk_A4.resize(0);
    m_unk_17C = 0.0f;
    m_unk_180 = 0.0f;
    m_unk_184 = 0;
    m_unk_188 = 0;
    m_unk_18C = -1;
    m_rect.m_unk_0 = 0.0f;
    m_rect.m_unk_4 = 0.0f;
    m_rect.m_unk_8 = 0.0f;
    m_rect.m_unk_C = 0.0f;

    if (!m_unk_198.get_ptr())
        return;

    if (html) {
        array<text_attributes> reader;
        reinterpret_cast<html_reader *>(&reader)->parse(this);
        reader.release_buffer();
    } else {
        text_attributes attrs;
        std::memcpy(&attrs.m_unk_8, &m_unk_190, 4);
        attrs.m_font = m_unk_198.get_ptr();
        attrs.m_unk_4 = static_cast<int>(m_unk_194);
        append_text(m_tu_string, attrs, false);
    }

    align_line_helper(m_unk_A4, m_unk_19C, m_unk_184, m_character_def->m_rect.m_unk_4 - m_character_def->m_rect.m_unk_0, m_unk_1A4, m_unk_17C, m_unk_174);

    if (!m_character_def->m_unk_49) {
        int count = m_unk_A4.size();
        if (count > 1) {
        float max_y = 0.0f;
        for (int i = 0; i < count; ++i) {
            if (m_unk_A4[i].m_unk_1D && m_unk_A4[i].m_unk_14 > max_y)
                max_y = m_unk_A4[i].m_unk_14;
        }
        const float shift = max_y * -0.5f + (m_unk_A4[0].m_unk_18 * -0.5f + m_unk_A4[0].m_unk_14);
        for (int i = 0; i < m_unk_A4.size(); ++i) {
            if (m_unk_A4[i].m_unk_1D)
                m_unk_A4[i].m_unk_14 += shift;
        }
        }
    }

    root *r = get_root();
    if (*reinterpret_cast<const bool *>(reinterpret_cast<const char *>(r) + 0x87))
        preload_glyphs();
}

static void push_record_helper(
    array<text_glyph_record> &records,
    const text_style &style,
    const array<glyph> &glyphs)
{
    text_glyph_record rec(*reinterpret_cast<const text_glyph_record *>(&style));
    rec.m_unk_20.resize(0);
    records.push_back(rec);
    text_glyph_record &pushed = records[records.size() - 1];
    for (int k = 0; k < glyphs.size(); ++k)
        pushed.m_unk_20.push_back(glyphs[k]);
}

void edit_text_character::append_text(const tu_string &text, text_attributes &attributes, bool html)
{
    static int s_log_count = 0;

    const int raw_height = attributes.m_unk_4;
    player *pl = reinterpret_cast<weak_ptr<player> *>(&static_cast<as_object *>(this)->m_smart_ptr_proxy)->get_ptr();
    const float height = static_cast<float>(raw_height);
    float scale = height / (pl->m_context->m_glyph_provider->m_unk_4 * 1024.0f);
    if (*reinterpret_cast<const int *>(reinterpret_cast<const char *>(attributes.m_font.get_ptr()) + 0x7C) != 0)
        scale /= 20.0f;

    const float units_per_em = attributes.m_font->get_units_per_em();
    float line_height = static_cast<float>(attributes.m_unk_4);
    line_height = (attributes.m_font->get_height() / units_per_em) * line_height;
    if (line_height == 0.0f)
        line_height = static_cast<float>(attributes.m_unk_4);

    array<glyph> glyphs;
    font *fnt = attributes.m_font.get_ptr();
    text_style style;
    float baseline = height + m_unk_180 + (fnt->m_unk_5C - fnt->m_unk_58) * scale;
    if (m_unk_A4.size() > 0) {
        const text_glyph_record &prev = m_unk_A4[m_unk_A4.size() - 1];
        style.m_unk_0 = prev.m_unk_0;
        style.m_unk_4 = prev.m_ref_counted;
        style.m_unk_8 = prev.m_unk_8;
        style.m_unk_C = prev.m_unk_C;
        style.m_unk_10 = prev.m_unk_10;
        style.m_unk_14 = prev.m_unk_14;
        style.m_unk_18 = prev.m_unk_18;
        style.m_unk_1C = prev.m_unk_1C;
        style.m_unk_1D = prev.m_unk_1D;
        style.m_unk_1E = prev.m_unk_1E;
        if (baseline > style.m_unk_14) {
            int i = m_unk_A4.size() - 1;
            while (i >= 0 && m_unk_A4[i].m_unk_14 == style.m_unk_14) {
                m_unk_A4[i].m_unk_14 = baseline;
                --i;
            }
            style.m_unk_14 = baseline;
        }
        fnt = attributes.m_font.get_ptr();
    } else {
        style.m_unk_14 = baseline;
        fnt = attributes.m_font.get_ptr();
    }

    float indent_x = static_cast<float>(fmax(0.0, m_unk_1A0 + m_unk_1A8));

    style.m_unk_4 = attributes.m_font.get_ptr();
    std::memcpy(&style.m_unk_8, &attributes.m_unk_8, 4);
    style.m_unk_C = attributes.m_unk_C;
    style.m_unk_18 = height;
    style.m_unk_1C = true;
    style.m_unk_1D = true;
    style.m_unk_1E = true;

    const float start_x = indent_x + m_unk_17C;
    style.m_unk_10 = start_x;
    const float start_y = style.m_unk_14;
    const float line_advance = scale * fnt->m_unk_5C + m_unk_1AC;
    m_unk_174 = start_x;
    m_unk_178 = start_y;

    float cur_x = start_x;
    float cur_y = start_y;
    int last_code = -1;
    int char_index = 0;
    const char *text_ptr = text.c_str();

    while (unsigned int c = decode_next_unicode_character(&text_ptr)) {
            cur_x += attributes.m_font->get_kerning_adjustment(last_code, static_cast<int>(c)) * scale;
        int current = static_cast<int>(c);

        const bool is_lf = (c == 10);
        if (is_lf || c == 13) {
            if (last_code != 13 || c != 10) {
                push_record_helper(m_unk_A4, style, glyphs);
                align_line_helper(m_unk_A4, m_unk_19C, m_unk_184, m_character_def->m_rect.m_unk_4 - m_character_def->m_rect.m_unk_0, m_unk_1A4, cur_x, m_unk_174);
                cur_x = static_cast<float>(fmax(0.0, m_unk_1A0 + m_unk_1A8));
                cur_y += line_height + line_advance;
                glyphs.resize(0);
                style.m_unk_4 = attributes.m_font.get_ptr();
                std::memcpy(&style.m_unk_8, &attributes.m_unk_8, 4);
                style.m_unk_C = attributes.m_unk_C;
                style.m_unk_10 = cur_x;
                style.m_unk_14 = cur_y;
                style.m_unk_18 = height;
                style.m_unk_1C = true;
                style.m_unk_1D = true;
                style.m_unk_1E = true;
                m_unk_18C = -1;
                m_unk_184 = m_unk_A4.size();
                m_unk_188 = m_unk_A4.size();
                last_code = current;
                continue;
            }
            last_code = current;
            continue;
        }

        if (c == 8) {
            if (glyphs.size() > 0) {
                const int last = glyphs.size() - 1;
                cur_x -= glyphs[last].m_unk_0;
                glyphs[last].m_unk_0 = 0.0f;
            }
            last_code = current;
            continue;
        }

        unsigned short code;
        float width_scale = 1.0f;
        bool word_break = false;
        if (c == 17) {
            width_scale = 0.0f;
            word_break = true;
            code = 32;
        } else if (c == 32) {
            word_break = true;
            code = 32;
        } else if (c == 0xA0) {
            current = 32;
            code = 32;
            c = 32;
        } else if (c == 38 && html && std::strncmp(text_ptr, "nbsp;", 5) == 0) {
            text_ptr += 5;
            current = 32;
            code = 32;
            c = 32;
        } else {
            code = static_cast<unsigned short>(c);
        }

        if (word_break) {
            m_unk_188 = m_unk_A4.size();
            m_unk_18C = glyphs.size();
            current = 32;
            code = 32;
            c = 32;
        }

        const int fontsize = static_cast<int>(static_cast<float>(attributes.m_unk_4) / 20.0f);
        glyph g;
        g.m_unk_0 = 0.0f;
        g.m_bitmap_font_entity = 0;
        g.m_unk_1C = 0;
        g.m_unk_1E = 0xffff;
        g.m_unk_20 = 0;
        g.m_unk_22 = false;
        if (!attributes.m_font->get_glyph(&g, code, fontsize) && s_log_count <= 9) {
            ++s_log_count;
            const tu_string &font_str = attributes.m_font->m_tu_string;
            log_error(
                "edit_text_character::display() -- missing glyph for char %d -- make sure character shapes for font %s are being exported into your SWF file!\n",
                static_cast<int>(c),
                font_str.c_str());
        }

        g.m_unk_0 = (g.m_unk_0 + m_unk_1B0) * (scale * width_scale);

        g.m_unk_1C = static_cast<unsigned short>(static_cast<int>(static_cast<float>(attributes.m_unk_4) / 20.0f));
        g.m_unk_20 = code;
        glyphs.push_back(g);

        const float next_x = cur_x + g.m_unk_0;
        if (m_character_def->m_rect.m_unk_4 - m_character_def->m_rect.m_unk_0 - m_unk_1A4 - 80.0f <= next_x) {
            push_record_helper(m_unk_A4, style, glyphs);
            cur_y += line_height + line_advance;
            cur_x = m_unk_1A0;
            glyphs.resize(0);
            style.m_unk_4 = attributes.m_font.get_ptr();
            std::memcpy(&style.m_unk_8, &attributes.m_unk_8, 4);
            style.m_unk_C = attributes.m_unk_C;
            style.m_unk_10 = cur_x;
            style.m_unk_14 = cur_y;
            style.m_unk_18 = height;
            style.m_unk_1C = true;
            style.m_unk_1D = true;

            const int last_index = m_unk_A4.size() - 1;
            text_glyph_record &last_line = m_unk_A4[last_index];
            float prev_x;
            if (m_unk_18C == -1) {
                if (last_line.m_unk_20.size() > 0) {
                    const int last = last_line.m_unk_20.size() - 1;
                    glyphs.push_back(last_line.m_unk_20[last]);
                    const float adv = last_line.m_unk_20[last].m_unk_0;
                    cur_x += adv;
                    
                    prev_x = next_x - adv;
                    last_line.m_unk_20.resize(last);
                } else {
                    prev_x = next_x;
                }
            } else {
                prev_x = next_x - m_unk_A4[m_unk_188].m_unk_20[m_unk_18C].m_unk_0;
                const int first = (m_unk_188 == last_index) ? (m_unk_18C + 1) : 0;
                for (int i = first; i < last_line.m_unk_20.size(); ++i) {
                    glyphs.push_back(last_line.m_unk_20[i]);
                    const float adv = last_line.m_unk_20[i].m_unk_0;
                    cur_x += adv;
                    prev_x -= adv;
                }
                const int keep = (m_unk_188 == static_cast<int>(m_unk_A4.size()) - 1) ? m_unk_18C : 0;
                last_line.m_unk_20.resize(keep);
            }

            align_line_helper(m_unk_A4, m_unk_19C, m_unk_184, m_character_def->m_rect.m_unk_4 - m_character_def->m_rect.m_unk_0, m_unk_1A4, prev_x, m_unk_174);
            m_unk_18C = -1;
            m_unk_184 = m_unk_A4.size();
            m_unk_188 = m_unk_A4.size();
        } else {
            cur_x = next_x;
        }

        if (char_index < m_unk_170) {
            m_unk_174 = cur_x;
            m_unk_178 = cur_y;
        }
        ++char_index;

        m_rect.expand_to_point(cur_x, scale * attributes.m_font->m_unk_58 + cur_y);
        last_code = current;
    }

    m_unk_174 += scale * attributes.m_font->m_unk_5C;
    m_unk_178 -= static_cast<float>(attributes.m_unk_4) + (attributes.m_font->m_unk_5C - attributes.m_font->m_unk_58) * scale;

    push_record_helper(m_unk_A4, style, glyphs);

    m_unk_17C += cur_x - start_x;
    m_unk_180 += cur_y - start_y;
}

} // namespace gameswf
