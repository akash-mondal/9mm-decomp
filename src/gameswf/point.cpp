#include "gameswf/point.h"
#include "functions.h"
#include "globals.h"

float gameswf::point::get_length() const
{
    return sqrtf(m_unk_0 * m_unk_0 + m_unk_4 * m_unk_4);
}
