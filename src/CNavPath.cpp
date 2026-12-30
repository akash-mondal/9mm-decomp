#include "game/CNavPath.h"
#include "game/CNavMesh.h"
#include "game/CZone.h"
#include "game/CZonePortal.h"
#include <algorithm>
#include <cfloat>
#include "glitch/core/vector3d.h"



bool CNavPath::Set(
    CZone *srcZone,
    const glitch::core::vector3df &srcPos,
    CZone *dstZone,
    const glitch::core::vector3df &dstPos,
    bool smooth)
{
    m_unk_4.clear();
    m_unk_10 = 0;
    m_unk_14 = 0;

    std::vector<CZonePortal *> portals;
    if (GetZonesPath(srcZone, srcPos, dstZone, dstPos, portals) == FLT_MAX) {
        return false;
    }

    glitch::core::vector3df curPos = srcPos;
    CZone *curZone = srcZone;
    CZonePortal *prevPortal = 0;

    for (std::vector<CZonePortal *>::iterator it = portals.begin();
         it != portals.end();
         ++it) {
        CZonePortal *portal = *it;
        if (prevPortal != portal) {
            glitch::core::vector3df mid(
                (portal->m_unk_28.X + portal->m_unk_34.X) * 0.5f,
                (portal->m_unk_28.Y + portal->m_unk_34.Y) * 0.5f,
                (portal->m_unk_28.Z + portal->m_unk_34.Z) * 0.5f);

            if (!curZone->GetNavMesh() ||
                !curZone->GetNavMesh()->GetMovePath(curPos, mid, m_unk_4, true)) {
                m_unk_4.clear();
                return false;
            }

            curZone = (curZone == portal->m_unk_4C) ? portal->m_unk_50 : portal->m_unk_4C;
            curPos = mid;
        }
        prevPortal = portal;
    }

    if (!curZone->GetNavMesh() ||
        !curZone->GetNavMesh()->GetMovePath(curPos, dstPos, m_unk_4, smooth)) {
        m_unk_4.clear();
        return false;
    }

    return true;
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

float CNavPath::GetZonesPath(
    CZone *srcZone,
    const glitch::core::vector3df &srcPos,
    CZone *dstZone,
    const glitch::core::vector3df &dstPos,
    std::vector<CZonePortal *> &visited,
    std::vector<CZonePortal *> &outPortals)
{
    if (srcZone == dstZone) {
        outPortals.clear();
        float diffX = srcPos.X - dstPos.X;
        float diffY = srcPos.Y - dstPos.Y;
        float diffZ = srcPos.Z - dstPos.Z;
        return diffX * diffX + diffY * diffY + diffZ * diffZ;
    }

    float bestDist = FLT_MAX;
    std::vector<CZonePortal *> subPath;

    for (std::vector<CZonePortal *>::iterator it = srcZone->m_unk_98.begin();
         it != srcZone->m_unk_98.end();
         ++it) {
        CZonePortal *portal = *it;
        if (!portal->m_unk_C || !portal->m_unk_D) {
            continue;
        }

        CZone *otherZone = (srcZone == portal->m_unk_4C) ? portal->m_unk_50 : portal->m_unk_4C;
        if (!otherZone->GetNavMesh()) {
            continue;
        }

        if (std::find(visited.begin(), visited.end(), portal) != visited.end()) {
            continue;
        }

        visited.push_back(portal);
        CZone *nextZone = (srcZone == portal->m_unk_4C) ? portal->m_unk_50 : portal->m_unk_4C;
        const glitch::core::vector3df &portalCenter =
            *reinterpret_cast<const glitch::core::vector3df *>(&portal->m_unk_40);
        float subDist = GetZonesPath(nextZone, portalCenter, dstZone, dstPos, visited, subPath);
        float diffX = srcPos.X - portal->m_unk_40;
        float diffY = srcPos.Y - portal->m_unk_44;
        float diffZ = srcPos.Z - portal->m_unk_48;
        float totalDist = diffX * diffX + diffY * diffY + diffZ * diffZ + subDist;
        if (totalDist < bestDist) {
            outPortals = visited;
            for (std::vector<CZonePortal *>::iterator sit = subPath.begin();
                 sit != subPath.end();
                 ++sit) {
                outPortals.push_back(*sit);
            }
            bestDist = totalDist;
        }
        visited.pop_back();
    }

    return bestDist;
}

CNavPath::CNavPath()
    : m_unk_10(0)
{
}

CNavPath::~CNavPath()
{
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

void CNavPath::AddPoint(const glitch::core::vector3df &point)
{
    m_unk_4.push_back(point);
}

void CNavPath::ClearPath()
{
    m_unk_4.clear();
    m_unk_10 = 0;
    m_unk_14 = 0;
}
