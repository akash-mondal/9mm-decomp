#include "game/CMemoryStream.h"

void CMemoryStream::Write(bool value)
{
    if (!AssureAddSize(1))
        return;

    m_unk_0[m_unk_C] = static_cast<char>(value);
    ++m_unk_C;
    if (m_unk_C > m_unk_8)
        m_unk_8 = m_unk_C;
}
