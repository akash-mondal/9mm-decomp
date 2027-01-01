#include "glitch/ps/PSConstants.h"
#include "game/CCoverPoint.h"
#include "game/CContainerCoverPoint.h"
#include "game/CNavMesh.h"
#include "game/CZone.h"
#include "glitch/core/CMatrix4.h"
#include <cmath>

void CCoverPoint::InitFrom(const CContainerCoverPoint *point, const glitch::core::matrix4 &coverMatrix, const glitch::core::matrix4 &directionMatrix)
{
    m_unk_C.X = point->m_unk_0.X;
    m_unk_C.Y = point->m_unk_0.Y;
    m_unk_C.Z = point->m_unk_0.Z;
    coverMatrix.transformVect(m_unk_C);

    m_unk_18 = glitch::core::vector3df(0.0f, 1.0f, 0.0f);
    m_unk_18.rotateXYBy(point->m_unk_C);
    directionMatrix.rotateVect(m_unk_18);

    m_unk_28 = std::cos(point->m_unk_1C);
    m_unk_24 = 0;
    if (point->m_unk_18)
        m_unk_24 = 1;
    if (point->m_unk_1A)
        m_unk_24 |= 4;
    if (point->m_unk_19)
        m_unk_24 |= 2;
}

bool CCoverPoint::Init(CZone *zone)
{
    m_unk_0 = 0;

    glitch::core::vector3df position = zone->GetNavMesh() ? zone->GetNavMesh()->GetClosestPointOnMesh(m_unk_C) : m_unk_C;
    if ((position.X - m_unk_C.X) * (position.X - m_unk_C.X) + (position.Y - m_unk_C.Y) * (position.Y - m_unk_C.Y) <= 6400.0f) {
        m_unk_C = position;
        return true;
    }

    m_unk_8 = false;
    return false;
}

CCoverPoint::~CCoverPoint()
{
}

CCoverPoint::CCoverPoint(CGameObject *gameObject)
    : m_unk_0(0), m_gameObject(gameObject), m_unk_8(true), m_unk_C(0.0f), m_unk_18(0.0f)
{
}
