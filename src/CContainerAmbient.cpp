#include "game/CContainerAmbient.h"
#include "game/CMemoryStream.h"

void CContainerAmbient::Load(CMemoryStream* stream)
{
    stream->ReadString(m_unk_0);
    m_unk_4 = stream->ReadInt();
    m_unk_8 = stream->ReadInt();
}
