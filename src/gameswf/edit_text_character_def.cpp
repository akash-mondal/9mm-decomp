#include "gameswf/edit_text_character_def.h"
#include "gameswf/rect.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/stream.h"

void gameswf::edit_text_character_def::get_bound(gameswf::rect *a_rect)
{
    a_rect->m_unk_0 = m_rect.m_unk_0;
    a_rect->m_unk_4 = m_rect.m_unk_4;
    a_rect->m_unk_8 = m_rect.m_unk_8;
    a_rect->m_unk_C = m_rect.m_unk_C;
}

gameswf::edit_text_character_def::~edit_text_character_def()
{
}

void gameswf::edit_text_character_def::csm_textsetting(gameswf::stream *a_stream, int value)
{
    m_unk_90 = a_stream->read_uint(2) != 0;
    m_unk_94 = a_stream->read_uint(3);
    a_stream->read_uint(3);
    m_unk_98 = a_stream->read_fixed();
    m_unk_9C = a_stream->read_fixed();
    a_stream->read_u8();
}
