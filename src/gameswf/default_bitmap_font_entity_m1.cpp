// Adapted from Dungeon Hunter 2 reconstruction (vendor-gameswf/default_bitmap_font_entity).
#include "std.h"
#include "fwd.h"
#include "functions.h"
#include "gameswf/default_bitmap_font_entity.h"
#include "gameswf/bitmap_glyph_provider.h"
#include "gameswf/tu_file.h"

namespace gameswf {

static inline unsigned int read_be32(const unsigned char *p)
{
    return (static_cast<unsigned int>(p[0]) << 24)
         | (static_cast<unsigned int>(p[1]) << 16)
         | (static_cast<unsigned int>(p[2]) << 8)
         |  static_cast<unsigned int>(p[3]);
}

default_bitmap_font_entity::default_bitmap_font_entity(bitmap_glyph_provider *provider, const tu_string &name)
    : m_bitmap_glyph_provider(provider),
      m_tu_string(),
      m_unk_24(0),
      m_unk_2C(),
      m_unk_3C(),
      m_unk_4C(),
      m_unk_5C(NULL),
      m_tu_file(NULL)
{
    m_tu_string = name;
    m_unk_28 = 1.0f;

    m_tu_file = new (swf::MEM_HINT_0) tu_file(name.c_str(), "rb");
    if (m_tu_file->m_unk_0 != NULL) {
        m_tu_file->go_to_end();
        const int file_size = m_tu_file->get_position();
        m_tu_file->set_position(0);

        m_unk_4C.resize(40);
        m_tu_file->read_fully(&m_unk_4C, -1);
        const unsigned char *header = reinterpret_cast<const unsigned char *>(m_unk_4C.m_unk_8);
        const float em = static_cast<float>(
            static_cast<unsigned int>(header[31])
            | (static_cast<unsigned int>(header[28]) << 24)
            | (static_cast<unsigned int>(header[29]) << 16)
            | (static_cast<unsigned int>(header[30]) << 8));
        const float scale = 1024.0f / (em * 20.0f);
        m_unk_28 = em * scale;

        const unsigned int count =
            static_cast<unsigned int>(header[15])
            | (static_cast<unsigned int>(header[12]) << 24)
            | (static_cast<unsigned int>(header[13]) << 16)
            | (static_cast<unsigned int>(header[14]) << 8);
        m_unk_4C.resize(4 * (static_cast<int>(count) + 11));
        m_tu_file->set_position(0);
        m_tu_file->read_fully(&m_unk_4C, -1);

        if (m_bitmap_glyph_provider->m_unk_8) {
            m_unk_5C = new (swf::MEM_HINT_0) membuf();
            m_unk_5C->resize(file_size - m_unk_4C.m_unk_0);
            m_tu_file->read_fully(m_unk_5C, -1);
            destruct(m_tu_file);
            m_tu_file = NULL;
        }
    } else {
        destruct(m_tu_file);
        m_tu_file = NULL;
    }
}

} // namespace gameswf
