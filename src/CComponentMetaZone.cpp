#include "game/CComponentMetaZone.h"
#include "game/CMemoryStream.h"
#include "game/CContainerZone.h"

DEFINED_IN_HEADER(CComponentMetaZone::~CComponentMetaZone() {})

void CComponentMetaZone::Load(CMemoryStream *stream)
{
    const int zoneCount = stream->ReadInt();
    m_unk_4.clear();

    for (int i = 0; i < zoneCount; ++i) {
        CContainerZone zone = {};
        m_unk_4.push_back(zone);
        m_unk_4.back().m_unk_0 = stream->ReadInt();
    }
}
