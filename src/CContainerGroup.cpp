#include "game/CContainerGroup.h"
#include "game/CContainerMetaZone.h"
#include "game/CMemoryStream.h"

CContainerGroup::CContainerGroup(const CContainerGroup &other)
    : m_unk_0(other.m_unk_0), m_unk_C(other.m_unk_C)
{
}

CContainerGroup &CContainerGroup::operator=(const CContainerGroup &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_C = other.m_unk_C;
    return *this;
}

void CContainerGroup::Load(CMemoryStream *stream)
{
    const int zoneCount = stream->ReadInt();
    m_unk_0.clear();
    for (int i = 0; i < zoneCount; ++i)
    {
        m_unk_0.push_back(CContainerZone_());
        m_unk_0.back().m_unk_0 = stream->ReadInt();
    }

    const int metaZoneCount = stream->ReadInt();
    m_unk_C.clear();
    for (int i = 0; i < metaZoneCount; ++i)
    {
        m_unk_C.push_back(CContainerMetaZone());
        m_unk_C.back().m_unk_0 = stream->ReadInt();
    }
}

DEFINED_IN_HEADER(CContainerGroup::~CContainerGroup()
{
})

CContainerGroup::CContainerGroup()
{
}
