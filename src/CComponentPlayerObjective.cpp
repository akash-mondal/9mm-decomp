#include "game/CComponentPlayerObjective.h"
#include "game/CMemoryStream.h"

DEFINED_IN_HEADER(CComponentPlayerObjective::~CComponentPlayerObjective() {})

void CComponentPlayerObjective::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadChar() != '\0';
    m_unk_8 = stream->ReadInt();
    m_unk_C = stream->ReadFloat();
}
