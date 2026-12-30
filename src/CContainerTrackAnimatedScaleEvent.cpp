#include "game/CContainerTrackAnimatedScaleEvent.h"
#include "game/CMemoryStream.h"
#include "functions.h"
#include "globals.h"

void CContainerTrackAnimatedScaleEvent::Load(CMemoryStream *memoryStream)
{
    m_unk_0.X = memoryStream->ReadFloat();
    m_unk_0.Y = memoryStream->ReadFloat();
    m_unk_0.Z = memoryStream->ReadFloat();
    m_unk_C = memoryStream->ReadInt();
    m_unk_10 = memoryStream->ReadInt();
}
