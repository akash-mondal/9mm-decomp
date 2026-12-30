#include "game/CMemoryStream.h"

CMemoryStream::CMemoryStream(const void *data, unsigned int size, bool filled)
{
    m_unk_4 = filled ? size : 0;
    m_unk_8 = size;
    m_unk_C = 0;
    m_unk_0 = static_cast<char *>(const_cast<void *>(data));
}
