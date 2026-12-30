#include "game/CContainerTrackCinematicSoundEvent.h"
#include "game/CMemoryStream.h"

void CContainerTrackCinematicSoundEvent::Load(CMemoryStream* stream)
{
    m_unk_0 = stream->ReadInt();
    m_unk_4 = stream->ReadInt();
    stream->ReadString(m_unk_8);
    m_unk_C = stream->ReadChar() != '\0';
}
