#include "game/CContainerPool.h"
#include "game/CMemoryStream.h"
#include "functions.h"
#include "globals.h"

void CContainerPool::Load(CMemoryStream *memoryStream)
{
    m_unk_0 = memoryStream->ReadInt();
    m_unk_4 = memoryStream->ReadInt();
    m_unk_8 = memoryStream->ReadInt();
}
