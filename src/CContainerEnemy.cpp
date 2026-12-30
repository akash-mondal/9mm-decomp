#include "game/CContainerEnemy.h"
#include "game/CMemoryStream.h"

void CContainerEnemy::Load(CMemoryStream *stream)
{
    m_unk_0 = stream->ReadInt();
    m_unk_4 = stream->ReadInt();
    m_unk_8 = stream->ReadInt();
}
