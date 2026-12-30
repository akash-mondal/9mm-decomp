#include "game/CContainerTrackPosEvent.h"
#include "game/CMemoryStream.h"

void CContainerTrackPosEvent::Load(CMemoryStream *stream)
{
    m_unk_0.X = stream->ReadFloat();
    m_unk_0.Y = stream->ReadFloat();
    m_unk_0.Z = stream->ReadFloat();
    m_unk_C = stream->ReadInt();
    m_unk_10 = stream->ReadInt();
}
