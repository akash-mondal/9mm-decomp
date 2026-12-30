#include "game/CContainerTrackCinematicScriptEvent.h"
#include "game/CMemoryStream.h"
#include "functions.h"
#include "globals.h"

void CContainerTrackCinematicScriptEvent::Load(CMemoryStream *memoryStream)
{
    m_unk_0 = memoryStream->ReadInt();
    m_unk_4 = memoryStream->ReadInt();
    memoryStream->ReadString(m_unk_8);
}
