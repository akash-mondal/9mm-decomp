#include "gameswf/text_glyph_record.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/glyph.h"
#include "gameswf/stream.h"

gameswf::text_glyph_record::~text_glyph_record()
{
}

void gameswf::text_glyph_record::read(gameswf::stream *a_stream, int value, int value2, int value3)
{
    int i;
    m_unk_20.resize(value);
    for (i = 0; i < value; i = i + 1) {
        gameswf::glyph *a_glyph = m_unk_20.m_unk_0;
        a_glyph[i].m_unk_1E = static_cast<unsigned short>(a_stream->read_uint(value2));
        a_glyph = m_unk_20.m_unk_0;
        a_glyph[i].m_unk_0 = static_cast<float>(a_stream->read_sint(value3));
    }
}
