#include "gameswf/rect.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/stream.h"

void gameswf::rect::expand_to_rect(const gameswf::rect &a_rect)
{
    expand_to_point(a_rect.m_unk_0, a_rect.m_unk_8);
    expand_to_point(a_rect.m_unk_4, a_rect.m_unk_C);
}

void gameswf::rect::read(gameswf::stream *a_stream)
{
    a_stream->align();
    int number = a_stream->read_uint(5);
    m_unk_0 = static_cast<float>(a_stream->read_sint(number));
    m_unk_4 = static_cast<float>(a_stream->read_sint(number));
    m_unk_8 = static_cast<float>(a_stream->read_sint(number));
    m_unk_C = static_cast<float>(a_stream->read_sint(number));
}

void gameswf::rect::expand_to_point(float value, float value2)
{
    float amount = m_unk_0;
    m_unk_0 = static_cast<float>(fmin(static_cast<double>(amount), static_cast<double>(value)));
    float amount2 = m_unk_8;
    m_unk_8 = static_cast<float>(fmin(static_cast<double>(amount2), static_cast<double>(value2)));
    float amount3 = m_unk_4;
    m_unk_4 = static_cast<float>(fmax(static_cast<double>(amount3), static_cast<double>(value)));
    float amount4 = m_unk_C;
    m_unk_C = static_cast<float>(fmax(static_cast<double>(amount4), static_cast<double>(value2)));
}

void gameswf::rect::set_lerp(const gameswf::rect &a_rect, const gameswf::rect &a_rect2, float value)
{
    m_unk_0 = a_rect.m_unk_0 + (a_rect2.m_unk_0 - a_rect.m_unk_0) * value;
    m_unk_8 = a_rect.m_unk_8 + (a_rect2.m_unk_8 - a_rect.m_unk_8) * value;
    m_unk_4 = a_rect.m_unk_4 + (a_rect2.m_unk_4 - a_rect.m_unk_4) * value;
    float tmp1 = (float)value;
    m_unk_C = a_rect.m_unk_C + tmp1 * (a_rect2.m_unk_C - a_rect.m_unk_C);
}
