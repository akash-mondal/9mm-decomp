// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc

#include "gameswf/default_bitmap_font_entity.h"
#include "gameswf/bitmap_glyph_data.h"
#include "gameswf/bitmap_glyph_metrics.h"
#include "gameswf/bitmap_glyph_provider.h"
#include "gameswf/membuf.h"
#include "gameswf/tu_file.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include "functions.h"
#include <cstring>

extern bool get_fontfile(const char *, bool, bool, char *, int);

namespace gameswf {

namespace {

inline unsigned int be32(const unsigned char *p)
{
    return (static_cast<unsigned int>(p[0]) << 24) | (static_cast<unsigned int>(p[1]) << 16) |
           (static_cast<unsigned int>(p[2]) << 8) | static_cast<unsigned int>(p[3]);
}

inline unsigned short be16(const unsigned char *p)
{
    return static_cast<unsigned short>((static_cast<unsigned int>(p[0]) << 8) | static_cast<unsigned int>(p[1]));
}

inline unsigned int pixel_word(unsigned int be_value)
{
    return (be_value << 24) | (be_value >> 24) | ((be_value & 0xff00u) << 8) | ((be_value & 0xff0000u) >> 8);
}

inline int decode_pixels(const unsigned char *record, int count, unsigned int *out)
{
    int pos = 4;
    int index = 0;
    while (count > index) {
        unsigned char control = record[pos++];
        int run = control & 0x7f;
        bool repeat = (control & 0x80) != 0;
        unsigned int word = 0;
        int k = 0;
        do {
            if (!repeat || k == 0) {
                word = pixel_word(be32(record + pos));
                pos += 4;
            }
            ++k;
            out[index++] = word;
        } while (run >= k);
    }
    return pos;
}

inline int scaled_advance(unsigned int header_word32, unsigned short glyph_origin, unsigned short glyph_extent, int font_size)
{
    int units = static_cast<int>(header_word32 + 1u + static_cast<unsigned int>(glyph_extent) - static_cast<unsigned int>(glyph_origin));
    float scale = 1024.0f / (static_cast<float>(font_size) * 20.0f);
    return static_cast<int>(static_cast<float>(units) * scale);
}

} // namespace

bool default_bitmap_font_entity::get_char_image(bitmap_glyph_data *data, unsigned short code, int font_size, bitmap_glyph_metrics *metrics)
{
    const unsigned char *header = static_cast<const unsigned char *>(m_unk_4C.m_unk_8);
    int glyph_count = static_cast<int>(be32(header + 12));
    int index = static_cast<int>(static_cast<unsigned int>(code) - be32(header + 36));
    if (index >= glyph_count || index < 0)
        return false;

    unsigned int start = be32(header + 4 * (index + 10));
    unsigned int end = be32(header + 4 * (index + 11));
    int size = static_cast<int>(end - start);
    if (end == start)
        return false;

    const unsigned char *glyph = NULL;
    if (m_unk_5C) {
        glyph = static_cast<const unsigned char *>(m_unk_5C->m_unk_8) + (static_cast<int>(start) - m_unk_4C.m_unk_0);
    } else {
        if (size > m_unk_3C.m_unk_0)
            m_unk_3C.resize(size);
        m_tu_file->m_unk_10(static_cast<int>(start), m_tu_file->m_unk_0);
        m_tu_file->read_fully(&m_unk_3C, size);
        glyph = static_cast<const unsigned char *>(m_unk_3C.m_unk_8);
    }

    int width = static_cast<int>(be32(header + 16));
    int height = static_cast<int>(be32(header + 20));
    int count = width * height;

    if (data) {
        if (count > m_unk_2C.size())
            m_unk_2C.resize(count);
        if (count > 0)
        {
            unsigned int *out = &m_unk_2C[0];
            int pos = 0;
            int i = 0;
            unsigned int value = 0;
            while (i < count) {
                const int control = glyph[pos++];
                const int run = (control & 0x7f) + 1;
                const int repeat = control & 0x80;
                for (int j = 0; j < run; ++j) {
                    if (repeat == 0 || j == 0) {
                        value = be32(glyph + pos);
                        pos += 4;
                    }
                    out[i++] = value;
                }
            }
        }
        data->m_unk_0 = 4 * width;
        data->m_unk_C = m_unk_2C.size() > 0 ? reinterpret_cast<const char *>(&m_unk_2C[0]) : NULL;
        data->m_unk_4 = width;
        data->m_unk_8 = height;
    }

    if (metrics) {
        metrics->m_unk_0 = static_cast<int>(be16(glyph));
        metrics->m_unk_4 = static_cast<int>(be32(header + 24));
        metrics->m_unk_8 = width;
        metrics->m_unk_C = height;
        metrics->m_unk_10 = scaled_advance(be32(header + 32), be16(glyph), be16(glyph + 2), font_size);
    }
    return true;
}

static inline tu_stringi make_stringi(const tu_string &s)
{
    tu_string copy(s);
    return *reinterpret_cast<const tu_stringi *>(&copy);
}

static inline tu_stringi mk_key(const tu_string &s)
{
    return s;
}
bitmap_font_entity *bitmap_glyph_provider::get_font_entity(const tu_string &name, bool is_bold, bool is_italic)
{
    tu_string key(name);
    if (is_bold)
        key += "B";
    if (is_italic)
        key += "I";

    smart_ptr<bitmap_font_entity> entity;
    if (!m_unk_4.get(key, &entity)) {
        char fontfile[256];
        std::memset(fontfile, 0, sizeof(fontfile));
        const char *name_str = name.c_str();
        if (::get_fontfile(name_str, is_bold, is_italic, fontfile, sizeof(fontfile))
            && (std::strstr(fontfile, ".fnt") || std::strstr(fontfile, ".FNT"))) {
            typedef hash<tu_stringi, smart_ptr<bitmap_font_entity>, stringi_hash_functor<tu_stringi> > FontHash;
            for (FontHash::iterator it = m_unk_4.begin(); it != m_unk_4.end(); ++it) {
                bitmap_font_entity *loaded = it->second.get_ptr();
                if (loaded) {
                    default_bitmap_font_entity *def_loaded = static_cast<default_bitmap_font_entity *>(loaded);
                    if (std::strcmp(def_loaded->m_tu_string.c_str(), fontfile) == 0) {
                        smart_ptr<bitmap_font_entity> shared(loaded);
                        m_unk_4.add(key, shared);
                        return loaded;
                    }
                }
            }
            entity = get_font_entity_impl(fontfile);
        }
        m_unk_4[key] = entity;
    }
    return entity.get_ptr();
}

} // namespace gameswf
