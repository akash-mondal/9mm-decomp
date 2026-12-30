#include "game/CCollisionComponent.h"
#include "game/CComponentCollision.h"
#include "game/SCollisionTriangleInfo.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"

static glitch::core::vector3df TransformPoint(
    const glitch::core::matrix4 &matrix,
    const glitch::core::vector3df &point)
{
    return glitch::core::vector3df(
        point.X * matrix.M[0] + point.Y * matrix.M[4] + point.Z * matrix.M[8] + matrix.M[12],
        point.X * matrix.M[1] + point.Y * matrix.M[5] + point.Z * matrix.M[9] + matrix.M[13],
        point.X * matrix.M[2] + point.Y * matrix.M[6] + point.Z * matrix.M[10] + matrix.M[14]);
}

static void ExpandBounds(glitch::core::aabbox3df &box, const glitch::core::vector3df &point)
{
    if (box.MaxEdge.X < point.X) box.MaxEdge.X = point.X;
    if (box.MaxEdge.Y < point.Y) box.MaxEdge.Y = point.Y;
    if (box.MaxEdge.Z < point.Z) box.MaxEdge.Z = point.Z;
    if (point.X < box.MinEdge.X) box.MinEdge.X = point.X;
    if (point.Y < box.MinEdge.Y) box.MinEdge.Y = point.Y;
    if (point.Z < box.MinEdge.Z) box.MinEdge.Z = point.Z;
}

void CCollisionComponent::UpdateDinamicCollision()
{
    if (m_componentCollision->m_unk_4 || !m_unk_58) {
        return;
    }

    m_unk_58->updateAbsolutePosition(false);
    const glitch::core::matrix4 &world = m_unk_58->getAbsoluteTransformation();

    if (world.definitelyIdentityMatrix && m_unk_5C.definitelyIdentityMatrix) {
        return;
    }

    bool changed = false;
    for (int i = 0; i < 16; ++i) {
        if (world.M[i] != m_unk_5C.M[i]) {
            changed = true;
            break;
        }
    }
    if (!changed) {
        return;
    }

    memcpy(&m_unk_5C, &world, 0x41);
    glitch::core::vector3df origin = m_unk_58->getAbsolutePosition();
    m_unk_10.MaxEdge = origin;
    m_unk_10.MinEdge = origin;

    unsigned int count = static_cast<unsigned int>(m_unk_2C.size());
    for (unsigned int i = 0; i < count; ++i) {
        const glitch::core::triangle3df &src = m_unk_2C[i];
        glitch::core::triangle3df transformed;
        transformed.pointA = TransformPoint(world, src.pointA);
        transformed.pointB = TransformPoint(world, src.pointB);
        transformed.pointC = TransformPoint(world, src.pointC);

        ExpandBounds(m_unk_10, transformed.pointA);
        ExpandBounds(m_unk_10, transformed.pointB);
        ExpandBounds(m_unk_10, transformed.pointC);

        m_unk_38[i] = transformed;
        glitch::core::vector3df normal = transformed.getNormal();
        m_unk_44[i].m_unk_0 = normal.X;
        m_unk_44[i].m_unk_4 = normal.Y;
        m_unk_44[i].m_unk_8 = normal.Z;
    }
}
