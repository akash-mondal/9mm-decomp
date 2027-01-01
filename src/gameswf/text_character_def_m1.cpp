#include "gameswf/text_character_def.h"
#include "gameswf/stream.h"
#include "gameswf/text_style.h"

namespace gameswf {

void text_character_def::read(stream *in, int tag_type, movie_definition_sub *m)
{
    m_rect.read(in);
    m_matrix.read(in);

    int glyph_bits = in->read_u8();
    int advance_bits = in->read_u8();

    bool last_record_was_style_change = false;
    text_style style;
    for (;;) {
        int first_byte = in->read_u8();
        if (first_byte == 0)
            break;

        if (last_record_was_style_change == false) {
            last_record_was_style_change = true;

            bool has_font = (first_byte >> 3) & 1;
            bool has_color = (first_byte >> 2) & 1;
            bool has_y_offset = (first_byte >> 1) & 1;
            bool has_x_offset = (first_byte >> 0) & 1;

            if (has_font) {
                unsigned short font_id = in->read_u16();
                style.m_unk_0 = font_id;
            }
            if (has_color) {
                if (tag_type == 11)
                    style.m_unk_8.read_rgb(in);
                else
                    style.m_unk_8.read_rgba(in);
            }
            if (has_x_offset) {
                style.m_unk_1C = true;
                style.m_unk_10 = in->read_s16();
            } else {
                style.m_unk_1C = false;
                style.m_unk_10 = 0.0f;
            }
            if (has_y_offset) {
                style.m_unk_1D = true;
                style.m_unk_14 = in->read_s16();
            } else {
                style.m_unk_1D = false;
                style.m_unk_14 = 0.0f;
            }
            if (has_font)
                style.m_unk_18 = in->read_u16();
        } else {
            int glyph_count = first_byte;
            m_unk_4C.resize(m_unk_4C.size() + 1);
            text_glyph_record &record = m_unk_4C.back();
            record.m_unk_0 = style.m_unk_0;
            record.m_ref_counted = style.m_unk_4;
            record.m_unk_8 = style.m_unk_8;
            record.m_unk_C = style.m_unk_C;
            record.m_unk_10 = style.m_unk_10;
            record.m_unk_14 = style.m_unk_14;
            record.m_unk_18 = style.m_unk_18;
            record.m_unk_1C = style.m_unk_1C;
            record.m_unk_1D = style.m_unk_1D;
            record.m_unk_1E = style.m_unk_1E;
            record.read(in, glyph_count, glyph_bits, advance_bits);
            last_record_was_style_change = false;
        }
    }
}

}
