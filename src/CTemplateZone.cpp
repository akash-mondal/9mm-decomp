#include "game/CTemplateZone.h"
#include "game/CMemoryStream.h"

CTemplateZone::CTemplateZone()
{
}

void CTemplateZone::Load(CMemoryStream *stream)
{
    CComponentBase::Load(stream);
    stream->ReadString(m_unk_30);
    stream->ReadString(m_unk_34);
    m_unk_38 = stream->ReadFloat();
    m_unk_3C = stream->ReadChar() != '\0';
}

DEFINED_IN_HEADER(CTemplateZone::~CTemplateZone() {})
