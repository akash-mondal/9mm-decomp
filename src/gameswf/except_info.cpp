#include "gameswf/except_info.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/abc_def.h"
#include "gameswf/stream.h"

gameswf::except_info::~except_info()
{
}

void gameswf::except_info::read(gameswf::stream *a_stream, gameswf::abc_def *a_abc_def)
{
    m_unk_C = a_stream->read_vu32();
    m_unk_10 = a_stream->read_vu32();
    m_unk_14 = a_stream->read_vu32();
    m_unk_18 = a_stream->read_vu32();
    m_unk_1C = a_stream->read_vu32();
}
