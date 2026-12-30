// CJumpZoneComponent_m1.cpp
#include "game/CJumpZoneComponent.h"
#include "game/CGameObject.h"
#include "game/CTriggerShapeBox.h"
#include "game/Capsule.h"

bool CJumpZoneComponent::CheckTarget(CGameObject *target, glitch::core::vector3df velocity, glitch::core::vector3df &outNormal, bool &)
{
    if (!m_unk_D || !m_triggerShapeBox)
        return false;

    glitch::core::vector3df normal = m_gameObject->m_unk_A8;
    glitch::core::vector3df pos = target->m_unk_58;
    float side = (pos.X - m_gameObject->m_unk_58.X) * normal.X
        + (pos.Y - m_gameObject->m_unk_58.Y) * normal.Y
        + (pos.Z - m_gameObject->m_unk_58.Z) * normal.Z;
    if (side > 0.0f) {
        normal.X = -normal.X;
        normal.Y = -normal.Y;
        normal.Z = -normal.Z;
    }

    float dirDot = normal.X * target->m_unk_A8.X + normal.Y * target->m_unk_A8.Y + normal.Z * target->m_unk_A8.Z;
    if (dirDot >= 0.8f) {
        float velDot = normal.X * velocity.X + normal.Y * velocity.Y + normal.Z * velocity.Z;
        if (velDot > 50.0f) {
            Capsule capsule;
            capsule.m_unk_0 = pos.X;
            capsule.m_unk_4 = pos.Y;
            capsule.m_unk_8 = pos.Z;
            capsule.m_unk_C = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
            capsule.m_unk_18 = 0.0f;
            capsule.m_unk_C.Z = target->GetHeight() + target->m_unk_58.Z;
            capsule.m_unk_C.Y = target->m_unk_58.Y + 0.0f;
            capsule.m_unk_C.X = target->m_unk_58.X + 0.0f;
            capsule.m_unk_18 = target->GetRadius();

            if (m_triggerShapeBox->IntersectWith(capsule)) {
                outNormal = normal;
                return true;
            }
        }
    }
    return false;
}
