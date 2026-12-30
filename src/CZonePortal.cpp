#include "game/CZonePortal.h"
#include "game/CMemoryStream.h"
#include "game/CTemplatePortal.h"

CZonePortal::~CZonePortal()
{
    delete m_templatePortal;
    m_templatePortal = NULL;
}

void CZonePortal::Create(CMemoryStream *stream)
{
    m_templatePortal = new CTemplatePortal();
    m_templatePortal->Load(stream);
}

void CZonePortal::SaveSave(CMemoryStream *stream)
{
    stream->Write(m_unk_C);
}

void CZonePortal::SaveLoad(CMemoryStream *stream)
{
    stream->Read(m_unk_C);
}

int CZonePortal::GetAmbianceCrossfadeDistance()
{
    return m_templatePortal->m_unk_10;
}

CZonePortal::CZonePortal()
{
    m_unk_C = true;
    m_unk_10 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    m_unk_1C = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    m_unk_28 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    m_unk_34 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    m_unk_40 = 0.0f;
    m_unk_44 = 0.0f;
    m_unk_48 = 0.0f;
    m_unk_4C = NULL;
    m_unk_50 = NULL;
    m_unk_5C.Normal = glitch::core::vector3df(0.0f, 1.0f, 0.0f);
    m_unk_5C.D = -0.0f;
}

bool CZonePortal::NotOccluded(const CZonePortal *portal)
{
    return m_unk_6C.find(portal) == m_unk_6C.end();
}
