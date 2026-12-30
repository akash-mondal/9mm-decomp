#include "game/CComponentFireTrailAI.h"
#include "game/CMemoryStream.h"

void CComponentFireTrailAI::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadFloat();
    m_unk_8 = stream->ReadInt();
    m_unk_C = stream->ReadInt();
}

DEFINED_IN_HEADER(CComponentFireTrailAI::~CComponentFireTrailAI() {})
