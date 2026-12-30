#include "game/CContainerSegment.h"
#include "game/CMemoryStream.h"

void CContainerSegment::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_0);
    m_unk_4 = stream->ReadInt();
}
