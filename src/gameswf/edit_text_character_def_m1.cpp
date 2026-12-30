#include "gameswf/edit_text_character_def.h"
#include "gameswf/movie_definition_sub.h"
#include "gameswf/stream.h"
#include "functions.h"
#include "globals.h"

void gameswf::edit_text_character_def::read(gameswf::stream *a_stream, int value, gameswf::movie_definition_sub *a_movie_definition_sub)
{
    m_rect.read(a_stream);
    a_stream->align();
    int number = a_stream->read_uint(1);
    m_unk_48 = a_stream->read_uint(1) != 0;
    m_unk_49 = a_stream->read_uint(1) != 0;
    m_unk_4A = a_stream->read_uint(1) != 0;
    m_unk_4B = a_stream->read_uint(1) != 0;
    int number2 = a_stream->read_uint(1);
    int number3 = a_stream->read_uint(1);
    int number4 = a_stream->read_uint(1);
    a_stream->read_uint(1);
    m_unk_4C = a_stream->read_uint(1) != 0;
    int number5 = a_stream->read_uint(1);
    m_unk_4D = a_stream->read_uint(1) != 0;
    m_unk_4E = a_stream->read_uint(1) != 0;
    a_stream->read_uint(1);
    m_unk_4F = a_stream->read_uint(1) != 0;
    m_unk_50 = a_stream->read_uint(1) != 0;
    if (number4) {
        m_unk_54 = static_cast<unsigned int>(a_stream->read_u16());
        m_unk_5C = static_cast<float>(a_stream->read_u16());
    }
    if (number2) {
        m_rgba.read_rgba(a_stream);
    }
    if (number3) {
        m_unk_64 = static_cast<unsigned int>(a_stream->read_u16());
    }
    if (number5) {
        m_unk_68 = static_cast<unsigned int>(a_stream->read_u8());
        m_unk_6C = static_cast<float>(a_stream->read_u16());
        m_unk_70 = static_cast<float>(a_stream->read_u16());
        m_unk_74 = static_cast<float>(a_stream->read_s16());
        m_unk_78 = static_cast<float>(a_stream->read_s16());
    }
    a_stream->read_string(&m_unk_34);
    if (number) {
        a_stream->read_string(&m_unk_7C);
        gameswf::removeHTML(m_unk_7C);
    }
}
