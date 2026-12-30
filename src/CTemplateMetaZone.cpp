#include "glitch/ps/PSConstants.h"
#include "game/CContainerZone.h"
#include "game/CTemplateMetaZone.h"
#include "game/CMemoryStream.h"

DEFINED_IN_HEADER(CTemplateMetaZone::~CTemplateMetaZone() {})

void CTemplateMetaZone::Load(CMemoryStream *stream)
{
    CComponentBase::Load(stream);
    CComponentMetaZone::Load(stream);
    stream->ReadString(m_unk_40);
}

CTemplateMetaZone::CTemplateMetaZone()
{
}
