#include "game/CContainerItemsToDrop.h"
#include "game/CMemoryStream.h"

void CContainerItemsToDrop::Load(CMemoryStream* stream)
{
    m_unk_0 = stream->ReadInt();
    m_unk_4 = stream->ReadInt();
}
