#include "game/CZonePortal.h"
#include "game/CMemoryStream.h"
#include "game/CTemplatePortal.h"

extern "C" void fn_0044465c(void *, void *);
extern void *vt_00522c98;

namespace std {
template <>
_Rb_tree<const CZonePortal *, const CZonePortal *, _Identity<const CZonePortal *>, less<const CZonePortal *>, allocator<const CZonePortal *> >::~_Rb_tree()
{
    fn_0044465c(this, _M_begin());
}
}

CZonePortal::~CZonePortal()
{
    *reinterpret_cast<void **>(this) = &vt_00522c98;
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
    *reinterpret_cast<void **>(this) = &vt_00522c98;
    m_unk_C = true;
    glitch::core::vector3df *point = &m_unk_10;
    for (int i = 0; i < 4; ++i, ++point)
    {
        point->X = 0.0f;
        point->Y = 0.0f;
        point->Z = 0.0f;
    }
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
