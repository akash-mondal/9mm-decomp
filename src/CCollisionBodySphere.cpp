#include "game/CCollisionBodySphere.h"
#include "game/CGameObject.h"
#include "game/Sphere.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"
#include "glitch/scene/ISceneNode.h"

extern char vt_00522708[];

CCollisionBodySphere::CCollisionBodySphere(float radius)
{
    m_unk_4 = 1.0f;
    m_unk_8 = 1.0f;
    m_parentSceneNode = nullptr;
    *reinterpret_cast<void **>(this) = vt_00522708;
    m_capsule.m_unk_0 = 0.0f;
    m_capsule.m_unk_4 = 0.0f;
    m_capsule.m_unk_8 = 0.0f;
    m_capsule.m_unk_C = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    m_capsule.m_unk_18 = radius;
    m_unk_2C = 0.0f;
    m_unk_30 = 0.0f;
    m_unk_34 = 0.0f;
}

CCollisionBodySphere::~CCollisionBodySphere()
{
    this->CCollisionBody::~CCollisionBody();
    *reinterpret_cast<void **>(this) = vt_00522708;
}

bool CCollisionBodySphere::CheckCollisionWithFrustum(
    const glitch::scene::SViewFrustum &frustum,
    glitch::core::vector3df &intersection) const
{
    const Sphere &sphere = reinterpret_cast<const Sphere &>(m_capsule.m_unk_C);
    return sphere.TestFrustumIntersection(frustum, intersection);
}

bool CCollisionBodySphere::CheckCollisionWithRay(
    const Capsule &ray,
    glitch::core::vector3df &intersection,
    glitch::core::vector3df &normal) const
{
    const Sphere &sphere = reinterpret_cast<const Sphere &>(m_capsule.m_unk_C);
    return ray.TestSphereIntersection(sphere, intersection, normal);
}

void CCollisionBodySphere::Update(CGameObject *gameObject)
{
    if (m_parentSceneNode != nullptr) {
        m_capsule.m_unk_C = m_parentSceneNode->getAbsolutePosition();
        return;
    }

    glitch::core::quaternion rotation = { 0.0f, 0.0f, 0.0f, 1.0f };
    gameObject->GetQuaternionRotation(rotation);
    const glitch::core::matrix4 matrix = rotation.getMatrix();

    glitch::core::vector3df center;
    center.X = m_unk_2C * matrix.M[0] + m_unk_30 * matrix.M[4]
        + m_unk_34 * matrix.M[8] + matrix.M[12];
    center.Y = m_unk_2C * matrix.M[1] + m_unk_30 * matrix.M[5]
        + m_unk_34 * matrix.M[9] + matrix.M[13];
    center.Z = m_unk_2C * matrix.M[2] + m_unk_30 * matrix.M[6]
        + m_unk_34 * matrix.M[10] + matrix.M[14];

    m_capsule.m_unk_C.X = center.X + m_capsule.m_unk_0 + gameObject->m_unk_58.X;
    m_capsule.m_unk_C.Y = center.Y + m_capsule.m_unk_4 + gameObject->m_unk_58.Y;
    m_capsule.m_unk_C.Z = center.Z + m_capsule.m_unk_8 + gameObject->m_unk_58.Z;
}

bool CCollisionBodySphere::GetType()
{
    return false;
}

float CCollisionBodySphere::GetRadius()
{
    return m_capsule.m_unk_18;
}

float CCollisionBodySphere::GetHeight()
{
    return m_capsule.m_unk_18;
}

glitch::core::vector3df CCollisionBodySphere::GetCenter()
{
    return m_capsule.m_unk_C;
}
