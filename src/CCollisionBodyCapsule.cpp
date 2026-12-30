#include "game/CCollisionBodyCapsule.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/SViewFrustum.h"
#include "game/Capsule.h"

float CCollisionBodyCapsule::GetRadius()
{
    return m_capsule.m_unk_18;
}

bool CCollisionBodyCapsule::GetType()
{
    return 1;
}

CCollisionBodyCapsule::~CCollisionBodyCapsule()
{
}

bool CCollisionBodyCapsule::CheckCollisionWithRay(const Capsule &capsule, glitch::core::vector3df &vector3df2, glitch::core::vector3df &vector3df3) const
{
    return capsule.TestCapsuleIntersection(m_capsule, vector3df2, vector3df3);
}

bool CCollisionBodyCapsule::CheckCollisionWithFrustum(const glitch::scene::SViewFrustum &viewFrustum, glitch::core::vector3df &vector3df2) const
{
    return m_capsule.TestFrustumIntersection(viewFrustum, vector3df2);
}

glitch::core::vector3df CCollisionBodyCapsule::GetCenter()
{
    float amount = m_capsule.m_unk_8;
    float amount2 = m_capsule.m_unk_C.Z;
    float amount3 = m_capsule.m_unk_4;
    float amount4 = m_capsule.m_unk_C.Y;
    return glitch::core::vector3df((m_capsule.m_unk_0 + m_capsule.m_unk_C.X) * 0.5f, (amount3 + amount4) * 0.5f, (amount + amount2) * 0.5f);
}
