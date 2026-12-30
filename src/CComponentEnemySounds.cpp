#include "game/CComponentEnemySounds.h"
#include "game/CMemoryStream.h"

void CComponentEnemySounds::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadInt();
    m_unk_8 = stream->ReadChar() != '\0';
}

DEFINED_IN_HEADER(CComponentEnemySounds::~CComponentEnemySounds() {})
