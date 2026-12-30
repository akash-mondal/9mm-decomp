#include "game/CContainerAnimation_.h"
#include "game/CMemoryStream.h"

void CContainerAnimation_::Load(CMemoryStream* stream)
{
    stream->ReadString(m_unk_0);
    m_unk_4 = stream->ReadFloat();
}
