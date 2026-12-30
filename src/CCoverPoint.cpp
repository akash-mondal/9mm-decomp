#include "game/CCoverPoint.h"
#include "game/CNavMesh.h"
#include "game/CZone.h"

CCoverPoint::CCoverPoint(CGameObject *gameObject)
{
    m_unk_0 = 0;
    m_gameObject = gameObject;
    m_unk_8 = true;
    m_unk_C.X = 0.0f;
    m_unk_C.Y = 0.0f;
    m_unk_C.Z = 0.0f;
    m_unk_18.X = 0.0f;
    m_unk_18.Y = 0.0f;
    m_unk_18.Z = 0.0f;
}

bool CCoverPoint::Init(CZone *zone)
{
    m_unk_0 = 0;

    glitch::core::vector3df closestPoint;
    if (zone->GetNavMesh() != 0) {
        closestPoint = zone->GetNavMesh()->GetClosestPointOnMesh(m_unk_C);
    } else {
        closestPoint.X = m_unk_C.X;
        closestPoint.Y = m_unk_C.Y;
        closestPoint.Z = m_unk_C.Z;
    }

    const float deltaX = closestPoint.X - m_unk_C.X;
    const float deltaY = closestPoint.Y - m_unk_C.Y;
    if (deltaX * deltaX + deltaY * deltaY <= 6400.0f) {
        m_unk_C.X = closestPoint.X;
        m_unk_C.Y = closestPoint.Y;
        m_unk_C.Z = closestPoint.Z;
        return true;
    }

    m_unk_8 = false;
    return false;
}

CCoverPoint::~CCoverPoint()
{
}
