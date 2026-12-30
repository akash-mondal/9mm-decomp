#include "game/CCoverPoint.h"
#include "game/CNavMesh.h"
#include "game/CZone.h"
#include "game/CContainerCoverPoint.h"
#include "glitch/core/CMatrix4.h"
#include "game/CGameObject.h"
#include "functions.h"
#include "globals.h"

static bool IsFlagSet(const bool &flag)
{
    return reinterpret_cast<const unsigned char &>(flag) != 0;
}

void CCoverPoint::InitFrom(const CContainerCoverPoint *point,
                           const glitch::core::matrix4 &coverMatrix,
                           const glitch::core::matrix4 &directionMatrix)
{
    const glitch::core::vector3df position = {
        point->m_unk_0.X, point->m_unk_0.Y, point->m_unk_0.Z
    };
    m_unk_C.X = position.X * coverMatrix.M[0] + position.Y * coverMatrix.M[4] +
                position.Z * coverMatrix.M[8] + coverMatrix.M[12];
    m_unk_C.Y = position.X * coverMatrix.M[1] + position.Y * coverMatrix.M[5] +
                position.Z * coverMatrix.M[9] + coverMatrix.M[13];
    m_unk_C.Z = position.X * coverMatrix.M[2] + position.Y * coverMatrix.M[6] +
                position.Z * coverMatrix.M[10] + coverMatrix.M[14];

    m_unk_18.X = 0.0f;
    m_unk_18.Y = 1.0f;
    m_unk_18.Z = 0.0f;

    const glitch::core::vector3df center = { 0.0f, 0.0f, 0.0f };
    m_unk_18.rotateXYBy(point->m_unk_C, center);

    const glitch::core::vector3df direction = m_unk_18;
    m_unk_18.X = direction.X * directionMatrix.M[0] + direction.Y * directionMatrix.M[4] +
                 direction.Z * directionMatrix.M[8];
    m_unk_18.Y = direction.X * directionMatrix.M[1] + direction.Y * directionMatrix.M[5] +
                 direction.Z * directionMatrix.M[9];
    m_unk_18.Z = direction.X * directionMatrix.M[2] + direction.Y * directionMatrix.M[6] +
                 direction.Z * directionMatrix.M[10];

    m_unk_28 = cosf(point->m_unk_1C);
    m_unk_24 = 0;
    if (IsFlagSet(point->m_unk_18))
        m_unk_24 = 1;
    if (IsFlagSet(point->m_unk_1A))
        m_unk_24 |= 4;
    if (IsFlagSet(point->m_unk_19))
        m_unk_24 |= 2;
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

CCoverPoint::CCoverPoint(CGameObject *gameObject)
    : m_unk_0(0), m_gameObject(gameObject), m_unk_8(1)
{
    m_unk_C.X = 0.0f;
    m_unk_C.Y = 0.0f;
    m_unk_C.Z = 0.0f;
    m_unk_18.X = 0.0f;
    m_unk_18.Y = 0.0f;
    m_unk_18.Z = 0.0f;
}
