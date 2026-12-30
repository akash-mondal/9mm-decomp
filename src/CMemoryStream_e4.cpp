#include "game/CMemoryStream.h"

void CMemoryStream::Write(bool value)
{
    if (!AssureAddSize(1))
        return;

    int position = m_unk_C;
    m_unk_0[position] = static_cast<char>(value);
    ++position;
    m_unk_C = position;
    if (position > m_unk_8)
        m_unk_8 = position;
}
