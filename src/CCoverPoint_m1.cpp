#include "game/CCoverPoint.h"
#include "game/CContainerCoverPoint.h"
#include "glitch/core/CMatrix4.h"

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
