#include "game/CComponentPlayerObjective.h"
#include "game/CMemoryStream.h"

inline CComponentPlayerObjective::~CComponentPlayerObjective()
{
}

void CComponentPlayerObjective::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadChar() != '\0';
    m_unk_8 = stream->ReadInt();
    m_unk_C = stream->ReadFloat();
}
