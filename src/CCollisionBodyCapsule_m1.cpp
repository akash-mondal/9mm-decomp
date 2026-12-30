#include "game/CCollisionBodyCapsule.h"
#include "game/CGameObject.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"
#include "glitch/scene/ISceneNode.h"

void CCollisionBodyCapsule::Update(CGameObject *gameObject)
{
    if (m_parentSceneNode != nullptr) {
        const glitch::core::matrix4 &matrix = m_parentSceneNode->getAbsoluteTransformation();
        const float x1 = m_unk_2C;
        const float y1 = m_unk_30;
        const float z1 = m_unk_34;
        const float x2 = m_unk_38;
        const float y2 = m_unk_3C;

        m_capsule.m_unk_0 = x1 * matrix.M[0] + y1 * matrix.M[4] + z1 * matrix.M[8] + matrix.M[12];
        m_capsule.m_unk_4 = x1 * matrix.M[1] + y1 * matrix.M[5] + z1 * matrix.M[9] + matrix.M[13];
        m_capsule.m_unk_8 = x1 * matrix.M[2] + y1 * matrix.M[6] + z1 * matrix.M[10] + matrix.M[14];

        const float z2 = m_unk_40;
        m_capsule.m_unk_C.X = x2 * matrix.M[0] + y2 * matrix.M[4] + z2 * matrix.M[8] + matrix.M[12];
        m_capsule.m_unk_C.Y = x2 * matrix.M[1] + y2 * matrix.M[5] + z2 * matrix.M[9] + matrix.M[13];
        m_capsule.m_unk_C.Z = x2 * matrix.M[2] + y2 * matrix.M[6] + z2 * matrix.M[10] + matrix.M[14];
        return;
    }

    glitch::core::quaternion rotation = { 0.0f, 0.0f, 0.0f, 1.0f };
    gameObject->GetQuaternionRotation(rotation);
    const glitch::core::matrix4 matrix = rotation.getMatrix();

    const float x1 = m_unk_2C;
    const float y1 = m_unk_30;
    const float z1 = m_unk_34;
    const float x2 = m_unk_38;
    const float y2 = m_unk_3C;

    m_capsule.m_unk_0 = x1 * matrix.M[0] + y1 * matrix.M[4] + z1 * matrix.M[8] + matrix.M[12] + gameObject->m_unk_58.X;
    m_capsule.m_unk_4 = x1 * matrix.M[1] + y1 * matrix.M[5] + z1 * matrix.M[9] + matrix.M[13] + gameObject->m_unk_58.Y;
    m_capsule.m_unk_8 = x1 * matrix.M[2] + y1 * matrix.M[6] + z1 * matrix.M[10] + matrix.M[14] + gameObject->m_unk_58.Z;

    const float z2 = m_unk_40;
    m_capsule.m_unk_C.X = x2 * matrix.M[0] + y2 * matrix.M[4] + z2 * matrix.M[8] + matrix.M[12] + gameObject->m_unk_58.X;
    m_capsule.m_unk_C.Y = x2 * matrix.M[1] + y2 * matrix.M[5] + z2 * matrix.M[9] + matrix.M[13] + gameObject->m_unk_58.Y;
    m_capsule.m_unk_C.Z = x2 * matrix.M[2] + y2 * matrix.M[6] + z2 * matrix.M[10] + matrix.M[14] + gameObject->m_unk_58.Z;
}

void CCollisionBodyCapsule::SetTransform(
    const glitch::core::vector3df &position,
    const glitch::core::vector3df &rotation)
{
    const float degreesToRadians = 0.017453292f;
    m_quaternion.set(rotation.X * degreesToRadians,
                     rotation.Y * degreesToRadians,
                     rotation.Z * degreesToRadians);
    const glitch::core::matrix4 matrix = m_quaternion.getMatrix();

    const float positionX = position.X;
    const float positionY = position.Y;
    const float positionZ = position.Z;
    const float x1 = m_unk_2C;
    const float y1 = m_unk_30;
    const float z1 = m_unk_34;

    m_unk_2C = x1 * matrix.M[0] + y1 * matrix.M[4] + z1 * matrix.M[8] + positionX;
    m_unk_30 = x1 * matrix.M[1] + y1 * matrix.M[5] + z1 * matrix.M[9] + positionY;
    m_unk_34 = x1 * matrix.M[2] + y1 * matrix.M[6] + z1 * matrix.M[10] + positionZ;

    const float x2 = m_unk_38;
    const float y2 = m_unk_3C;
    const float z2 = m_unk_40;

    m_unk_38 = x2 * matrix.M[0] + y2 * matrix.M[4] + z2 * matrix.M[8] + positionX;
    m_unk_3C = x2 * matrix.M[1] + y2 * matrix.M[5] + z2 * matrix.M[9] + positionY;
    m_unk_40 = x2 * matrix.M[2] + y2 * matrix.M[6] + z2 * matrix.M[10] + positionZ;
}
