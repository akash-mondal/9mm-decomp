#include "game/CComponentSpotTrigger.h"
#include "game/CMemoryStream.h"

CComponentSpotTrigger::~CComponentSpotTrigger()
{
}

void CComponentSpotTrigger::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadInt();
    m_unk_8 = stream->ReadInt();
    stream->ReadString(m_unk_C);
}
