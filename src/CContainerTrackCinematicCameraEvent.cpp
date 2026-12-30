#include "game/CContainerTrackCinematicCameraEvent.h"
#include "game/CMemoryStream.h"
#include "functions.h"
#include "globals.h"

void CContainerTrackCinematicCameraEvent::Load(CMemoryStream *memoryStream)
{
    m_unk_0 = memoryStream->ReadInt();
    m_unk_4 = memoryStream->ReadInt();
    m_unk_8 = memoryStream->ReadFloat();
    m_unk_C = memoryStream->ReadFloat();
    m_unk_10 = memoryStream->ReadFloat();
    m_unk_14 = memoryStream->ReadFloat();
    m_unk_18 = memoryStream->ReadFloat();
    m_unk_1C = memoryStream->ReadFloat();
}
