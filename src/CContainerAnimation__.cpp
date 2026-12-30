#include "game/CContainerAnimation__.h"
#include "game/CMemoryStream.h"

void CContainerAnimation__::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_0);
    m_unk_4 = stream->ReadFloat();
}
