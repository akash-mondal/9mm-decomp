#include "game/CContainerTrackCinematicCameraEvent.h"
#include "game/CMemoryStream.h"
#include "functions.h"
#include "globals.h"

void CContainerTrackCinematicCameraEvent::Load(CMemoryStream *memoryStream)
{
    m_unk_0 = memoryStream->ReadInt();
    m_unk_4 = memoryStream->ReadInt();
    m_unk_8.X = memoryStream->ReadFloat();
    m_unk_8.Y = memoryStream->ReadFloat();
    m_unk_8.Z = memoryStream->ReadFloat();
    m_unk_14.X = memoryStream->ReadFloat();
    m_unk_14.Y = memoryStream->ReadFloat();
    m_unk_14.Z = memoryStream->ReadFloat();
}
