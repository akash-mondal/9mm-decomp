#include "game/CNavPath.h"
#include "glitch/core/vector3d.h"

void CNavPath::ClearPath()
{
    m_unk_4.clear();
    m_unk_10 = 0;
    m_unk_14 = 0;
}

void CNavPath::AddPoint(const glitch::core::vector3df &point)
{
    m_unk_4.push_back(point);
}

bool CNavPath::GetNextPoint(glitch::core::vector3df &point)
{
    m_unk_14 = m_unk_10;
    const int nextIndex = m_unk_10 + 1;
    m_unk_10 = nextIndex;

    if (static_cast<size_t>(nextIndex) >= m_unk_4.size()) {
        return false;
    }

    point = m_unk_4[nextIndex];
    return true;
}

CNavPath::~CNavPath()
{
}

CNavPath::CNavPath()
    : m_unk_10(0)
{
}

float CNavPath::GetZonesPath(
    CZone *srcZone,
    const glitch::core::vector3df &srcPos,
    CZone *dstZone,
    const glitch::core::vector3df &dstPos,
    std::vector<CZonePortal *> &visited)
{
    std::vector<CZonePortal *> path;
    return GetZonesPath(srcZone, srcPos, dstZone, dstPos, visited, path);
}
