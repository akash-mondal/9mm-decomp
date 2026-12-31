// Based on public-domain gameswf (r1714): gameswf_impl.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc

#include "gameswf/bitmap_character.h"
#include "gameswf/character.h"
#include "gameswf/cxform.h"
#include "gameswf/image_rgb.h"
#include "gameswf/image_rgba.h"
#include "gameswf/matrix.h"
#include "gameswf/membuf.h"
#include "gameswf/movie_definition_sub.h"
#include "gameswf/place_object_2.h"
#include "gameswf/point.h"
#include "gameswf/scene_node.h"
#include "gameswf/sound_handler.h"
#include "gameswf/stream.h"
#include "gameswf/tu_file.h"
#include "gameswf/render/bogus_bi.h"
#include "functions.h"
#include "globals.h"
#include <cfloat>

void *operator new(unsigned long, swf::MemHint);

namespace gameswf {

void sound_stream_head_loader(stream *in, int, movie_definition_sub *m)
{
    unsigned short sample_count = 0;
    in->read_u8();
    const int format = in->read_uint(4);
    const int sample_rate = in->read_uint(2);
    in->read_uint(1);
    const bool stereo = in->read_uint(1) != 0;
    sample_count = in->read_u16();
    if (format == 2)
        in->read_s16();

    sound_handler *sound = get_sound_handler();
    if (sound) {
        typedef int (*CreateSoundFn)(sound_handler *, void *, int, unsigned short, int, int, bool);
        CreateSoundFn create_sound = (*reinterpret_cast<CreateSoundFn **>(sound))[0];
        const int rate = get_sample_rate(sample_rate);
        m->m_unk_20 = create_sound(sound, 0, 0, sample_count, format, rate, stereo);
        m->m_unk_24 = format;
    }
}

void place_object_2::execute_state_reverse(character *m, int frame)
{
    switch (m_unk_9) {
    case 0: // PLACE
        m->remove_display_object(m_depth, (m_unk_12 == 4) ? m_unk_E : -1);
        break;
    case 1: // MOVE
        {
            const float ratio = m_unk_A ? (static_cast<float>(m_unk_A) / 65535.0f) : 0.0f;
            const unsigned char eff_off = *reinterpret_cast<const unsigned char *>(&m_unk_7);
            const effect *eff = eff_off
                ? reinterpret_cast<const effect *>(reinterpret_cast<const char *>(this) + eff_off)
                : 0;
            m->move_display_object(
                m_depth,
                m_cxform ? m_cxform : &cxform::identity,
                m_matrix ? m_matrix : &matrix::identity,
                eff,
                ratio,
                m_unk_10);
        }
        break;
    case 2: // REPLACE
        {
            execute_tag *last_add = reinterpret_cast<execute_tag *>(m->find_previous_replace_or_add_tag(frame, m_depth, -1));
            if (last_add)
                last_add->execute_state(m);
            else
                log_error("reverse REPLACE can't find previous replace or add tag(%d, %d)\n", frame, m_depth);
        }
        break;
    default:
        break;
    }
}

void define_native_image_loader(stream *in, int, movie_definition_sub *m)
{
    in->read_u16();
    const unsigned short width = in->read_u16();
    const unsigned short height = in->read_u16();
    const unsigned char compressed = in->read_u8();
    const int size = in->read_u32();

    membuf *buf = new (swf::MEM_HINT_0) membuf();
    buf->resize(size);
    if (compressed)
        inflate_wrapper(in->m_tu_file, buf->m_unk_8, size);
    else
        in->m_tu_file->read_fully(buf, -1);

    bitmap_info *bi = reinterpret_cast<bitmap_info *>(render::create_bitmap_info_native(width, height, buf));
    player *pl = reinterpret_cast<weak_ptr<player> *>(&m->m_unk_18)->get_ptr();
    bitmap_character *ch = new (swf::MEM_HINT_0) bitmap_character(pl, bi, 0);
    m->add_bitmap_character(0, ch);
}

void define_bits_lossless_2_loader(stream *in, int tag_type, movie_definition_sub *m)
{
    const unsigned short character_id = in->read_u16();
    const unsigned char bitmap_format = in->read_u8();
    const unsigned short width = in->read_u16();
    const unsigned short height = in->read_u16();

    bitmap_info *bi = 0;
    if (m->get_create_bitmaps() == 0) {
        if (tag_type == 20) {
            image_rgb *image = create_rgb(width, height);
            if (bitmap_format == 3) {
                const int color_table_size = in->read_u8() + 1;
                const int pitch = (width + 3) & ~3;
                const int buffer_bytes = color_table_size * 3 + pitch * height;
                unsigned char *buffer = new unsigned char[buffer_bytes];
                inflate_wrapper(in->m_tu_file, buffer, buffer_bytes);
                in->get_position();
                in->get_tag_end_position();

                unsigned char *color_table = buffer;
                for (int j = 0; j < height; ++j) {
                    unsigned char *in_row = buffer + color_table_size * 3 + j * pitch;
                    unsigned char *out_row = reinterpret_cast<unsigned char *>(scanline(image, j));
                    for (int i = 0; i < width; ++i) {
                        const unsigned char pixel = in_row[i];
                        out_row[i * 3 + 0] = color_table[pixel * 3 + 0];
                        out_row[i * 3 + 1] = color_table[pixel * 3 + 1];
                        out_row[i * 3 + 2] = color_table[pixel * 3 + 2];
                    }
                }
                delete [] buffer;
            } else if (bitmap_format == 4) {
                const int pitch = (width * 2 + 3) & ~3;
                const int buffer_bytes = pitch * height;
                unsigned char *buffer = new unsigned char[buffer_bytes];
                inflate_wrapper(in->m_tu_file, buffer, buffer_bytes);
                in->get_position();
                in->get_tag_end_position();

                for (int j = 0; j < height; ++j) {
                    unsigned char *in_row = buffer + j * pitch;
                    unsigned char *out_row = reinterpret_cast<unsigned char *>(scanline(image, j));
                    for (int i = 0; i < width; ++i) {
                        const unsigned short pixel = in_row[i * 2] | (in_row[i * 2 + 1] << 8);
                        out_row[i * 3 + 0] = (pixel >> 8) & 0xF8;
                        out_row[i * 3 + 1] = (pixel >> 3) & 0xFC;
                        out_row[i * 3 + 2] = (pixel << 3) & 0xF8;
                    }
                }
                delete [] buffer;
            } else if (bitmap_format == 5) {
                const int pitch = width * 4;
                const int buffer_bytes = pitch * height;
                unsigned char *buffer = new unsigned char[buffer_bytes];
                inflate_wrapper(in->m_tu_file, buffer, buffer_bytes);
                in->get_position();
                in->get_tag_end_position();

                for (int j = 0; j < height; ++j) {
                    unsigned char *in_row = buffer + j * pitch;
                    unsigned char *out_row = reinterpret_cast<unsigned char *>(scanline(image, j));
                    for (int i = 0; i < width; ++i) {
                        out_row[i * 3 + 0] = in_row[i * 4 + 1];
                        out_row[i * 3 + 1] = in_row[i * 4 + 2];
                        out_row[i * 3 + 2] = in_row[i * 4 + 3];
                    }
                }
                delete [] buffer;
            }
            bi = reinterpret_cast<bitmap_info *>(render::create_bitmap_info_rgb(image));
            delete image;
        } else {
            image_rgba *image = create_rgba(width, height);
            if (bitmap_format == 3) {
                const int color_table_size = in->read_u8() + 1;
                const int pitch = (width + 3) & ~3;
                const int buffer_bytes = color_table_size * 4 + pitch * height;
                unsigned char *buffer = new unsigned char[buffer_bytes];
                inflate_wrapper(in->m_tu_file, buffer, buffer_bytes);
                in->get_position();
                in->get_tag_end_position();

                unsigned char *color_table = buffer;
                for (int j = 0; j < height; ++j) {
                    unsigned char *in_row = buffer + color_table_size * 4 + j * pitch;
                    unsigned char *out_row = reinterpret_cast<unsigned char *>(scanline(image, j));
                    for (int i = 0; i < width; ++i) {
                        const unsigned char pixel = in_row[i];
                        out_row[i * 4 + 0] = color_table[pixel * 4 + 0];
                        out_row[i * 4 + 1] = color_table[pixel * 4 + 1];
                        out_row[i * 4 + 2] = color_table[pixel * 4 + 2];
                        out_row[i * 4 + 3] = color_table[pixel * 4 + 3];
                    }
                }
                delete [] buffer;
            } else if (bitmap_format == 4) {
                const int pitch = (width * 2 + 3) & ~3;
                const int buffer_bytes = pitch * height;
                unsigned char *buffer = new unsigned char[buffer_bytes];
                inflate_wrapper(in->m_tu_file, buffer, buffer_bytes);
                in->get_position();
                in->get_tag_end_position();

                for (int j = 0; j < height; ++j) {
                    unsigned char *in_row = buffer + j * pitch;
                    unsigned char *out_row = reinterpret_cast<unsigned char *>(scanline(image, j));
                    for (int i = 0; i < width; ++i) {
                        const unsigned short pixel = in_row[i * 2] | (in_row[i * 2 + 1] << 8);
                        out_row[i * 4 + 0] = 255;
                        out_row[i * 4 + 1] = (pixel >> 8) & 0xF8;
                        out_row[i * 4 + 2] = (pixel >> 3) & 0xFC;
                        out_row[i * 4 + 3] = (pixel << 3) & 0xF8;
                    }
                }
                delete [] buffer;
            } else if (bitmap_format == 5) {
                inflate_wrapper(in->m_tu_file, image->m_unk_8, width * height * 4);
                in->get_position();
                in->get_tag_end_position();

                for (int j = 0; j < height; ++j) {
                    unsigned char *row = reinterpret_cast<unsigned char *>(scanline(image, j));
                    for (int i = 0; i < width; ++i) {
                        const unsigned char a = row[i * 4 + 0];
                        const unsigned char r = row[i * 4 + 1];
                        const unsigned char g = row[i * 4 + 2];
                        const unsigned char b = row[i * 4 + 3];
                        row[i * 4 + 0] = r;
                        row[i * 4 + 1] = g;
                        row[i * 4 + 2] = b;
                        row[i * 4 + 3] = a;
                    }
                }
            }
            bi = reinterpret_cast<bitmap_info *>(render::create_bitmap_info_rgba(image));
            delete image;
        }
    } else {
        bi = reinterpret_cast<bitmap_info *>(render::create_bitmap_info_empty());
    }

    player *pl = reinterpret_cast<weak_ptr<player> *>(&m->m_unk_18)->get_ptr();
    bitmap_character *ch = new (swf::MEM_HINT_0) bitmap_character(pl, bi, 0);
    m->add_bitmap_character(character_id, ch);
}

} // namespace gameswf
