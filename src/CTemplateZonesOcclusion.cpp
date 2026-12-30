#include "game/CTemplateZonesOcclusion.h"
#include "functions.h"
#include "globals.h"
#include "game/CComponentZonesOcclusion.h"
#include "game/CMemoryStream.h"

DEFINED_IN_HEADER(CTemplateZonesOcclusion::~CTemplateZonesOcclusion() {})

void CTemplateZonesOcclusion::Load(CMemoryStream *memoryStream)
{
    reinterpret_cast<CComponentZonesOcclusion *>(this)->Load(memoryStream);
    m_unk_C = memoryStream->ReadInt();
}
