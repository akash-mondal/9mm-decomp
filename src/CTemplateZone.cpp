#include "game/CTemplateZone.h"
#include "game/CMemoryStream.h"

__attribute__((optnone))
CTemplateZone::CTemplateZone()
{
    m_unk_8.X = 0.0f;
    m_unk_8.Y = 0.0f;
    m_unk_8.Z = 0.0f;
    m_unk_14.X = 0.0f;
    m_unk_14.Y = 0.0f;
    m_unk_14.Z = 0.0f;
    m_unk_20.X = 0.0f;
    m_unk_20.Y = 0.0f;
    m_unk_20.Z = 0.0f;
}

void CTemplateZone::Load(CMemoryStream *stream)
{
    CComponentBase::Load(stream);
    stream->ReadString(m_unk_30);
    stream->ReadString(m_unk_34);
    m_unk_38 = stream->ReadFloat();
    m_unk_3C = stream->ReadChar() != '\0';
}

CTemplateZone::~CTemplateZone()
{
}
