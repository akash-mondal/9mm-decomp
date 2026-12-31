#include "game/CTemplateZonesOcclusion.h"
#include "functions.h"
#include "globals.h"
#include "game/CComponentZonesOcclusion.h"
#include "game/CMemoryStream.h"


void CTemplateZonesOcclusion::Load(CMemoryStream *memoryStream)
{
    CComponentZonesOcclusion::Load(memoryStream);
    m_unk_C = memoryStream->ReadInt();
}
