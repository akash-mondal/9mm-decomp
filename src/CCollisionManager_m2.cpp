#include "game/CCollisionManager.h"
#include "glitch/core/aabbox3d.h"

bool CCollisionManager::CollideCameraWithWorld(const glitch::core::vector3df& position,
                                               const glitch::core::vector3df& target,
                                               float radius,
                                               glitch::core::vector3df& result)
{
    const float startX = position.X;
    const float startY = position.Y;
    const float startZ = position.Z;
    const float endX = target.X;
    const float endY = target.Y;
    const float endZ = target.Z;

    glitch::core::aabbox3df bounds;
    bounds.MinEdge.X = startX;
    bounds.MinEdge.Y = startY;
    bounds.MinEdge.Z = startZ;
    bounds.MaxEdge.X = endX;
    bounds.MaxEdge.Y = endY;
    bounds.MaxEdge.Z = endZ;

    if (endX < startX) {
        bounds.MinEdge.X = endX;
        bounds.MaxEdge.X = startX;
    }
    if (endY < startY) {
        bounds.MinEdge.Y = endY;
        bounds.MaxEdge.Y = startY;
    }
    if (endZ < startZ) {
        bounds.MinEdge.Z = endZ;
        bounds.MaxEdge.Z = startZ;
    }

    bounds.MinEdge.X -= radius;
    bounds.MinEdge.Y -= radius;
    bounds.MinEdge.Z -= radius;
    bounds.MaxEdge.X += radius;
    bounds.MaxEdge.Y += radius;
    bounds.MaxEdge.Z += radius;

    m_unk_A0 = 0;
    const glitch::core::vector3df scale(1.0f / radius, 1.0f / radius, 1.0f / radius);
    TransformCollisionTriangles(scale, bounds, true);

    m_unk_9C = false;
    m_unk_98 = 3.4028235e+38f;

    m_unk_2C = startX * scale.X;
    m_unk_30 = startY * scale.Y;
    m_unk_34 = startZ * scale.Z;

    const float deltaX = (endX - startX) * scale.X;
    const float deltaY = (endY - startY) * scale.Y;
    const float deltaZ = (endZ - startZ) * scale.Z;

    m_unk_38 = deltaX;
    m_unk_3C = deltaY;
    m_unk_40 = deltaZ;
    m_unk_44 = glitch::core::vector3df(deltaX, deltaY, deltaZ);
    m_unk_44.normalize();

    m_unk_68 = m_unk_2C;
    m_unk_6C = m_unk_30;
    m_unk_70 = m_unk_34;

    CollideWithWorld(0, false);

    result.X = radius * m_unk_50;
    result.Y = radius * m_unk_54;
    result.Z = radius * m_unk_58;
    return true;
}
