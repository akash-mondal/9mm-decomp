// CContainerFlare.cpp
#include "game/CContainerFlare.h"
#include "game/CMemoryStream.h"

DEFINED_IN_HEADER(void CContainerFlare::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_0);
    m_unk_4 = stream->ReadChar() != 0;
    m_unk_8 = stream->ReadFloat();
    m_unk_C = stream->ReadFloat();
})
