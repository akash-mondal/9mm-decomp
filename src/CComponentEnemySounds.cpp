#include "game/CComponentEnemySounds.h"
#include "game/CMemoryStream.h"

void CComponentEnemySounds::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadInt();
    m_unk_8 = static_cast<char>(reinterpret_cast<unsigned long>(stream->ReadChar())) != 0;
}

CComponentEnemySounds::~CComponentEnemySounds()
{
}
