#include "game/CComponentZonesOcclusion.h"
#include "game/CMemoryStream.h"

void CComponentZonesOcclusion::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadInt();
    m_unk_8 = stream->ReadInt();
}

DEFINED_IN_HEADER(CComponentZonesOcclusion::~CComponentZonesOcclusion() {})
