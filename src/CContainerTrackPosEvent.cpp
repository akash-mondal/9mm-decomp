#include "game/CContainerTrackPosEvent.h"
#include "game/CMemoryStream.h"

void CContainerTrackPosEvent::Load(CMemoryStream *stream)
{
    m_unk_0 = stream->ReadFloat();
    m_unk_4 = stream->ReadFloat();
    m_unk_8 = stream->ReadFloat();
    m_unk_C = stream->ReadInt();
    m_unk_10 = stream->ReadInt();
}
