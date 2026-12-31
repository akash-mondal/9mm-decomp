// CContainerSoundsForSurfaces.cpp
#include "game/CContainerSurfaceSoundList.h"
#include "game/CContainerSoundsForSurfaces.h"
#include "game/CMemoryStream.h"

void CContainerSoundsForSurfaces::Load(CMemoryStream *stream)
{
    m_unk_0 = stream->ReadInt();
    const int count = stream->ReadInt();
    m_unk_4.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_4.push_back(CContainerSurfaceSoundList());
        stream->ReadString(m_unk_4.back().m_unk_0);
    }
}
