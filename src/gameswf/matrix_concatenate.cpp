// gameswf/matrix_concatenate.cpp
// After gameswf_types.cpp of the public domain library gameswf.
#include "gameswf/matrix.h"
#include <float.h>

namespace gameswf {

static inline float infinite_to_fzero(float x)
{
    return x >= -FLT_MAX && x <= FLT_MAX ? x : 0.0f;
}

void matrix::concatenate(const matrix &m)
{
    matrix t;
    t.m_unk_0 = infinite_to_fzero(m_unk_0 * m.m_unk_0 + m.m_unk_C * m_unk_4);
    t.m_unk_C = infinite_to_fzero(m_unk_C * m.m_unk_0 + m.m_unk_C * m_unk_10);
    t.m_unk_4 = infinite_to_fzero(m.m_unk_10 * m_unk_4 + m_unk_0 * m.m_unk_4);
    t.m_unk_10 = infinite_to_fzero(m_unk_10 * m.m_unk_10 + m_unk_C * m.m_unk_4);
    t.m_unk_8 = infinite_to_fzero(m.m_unk_8 * m_unk_0 + m.m_unk_14 * m_unk_4 + m_unk_8);
    t.m_unk_14 = infinite_to_fzero(m_unk_C * m.m_unk_8 + m.m_unk_14 * m_unk_10 + m_unk_14);
    *this = t;
}

}
