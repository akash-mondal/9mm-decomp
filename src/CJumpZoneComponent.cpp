#include "glitch/ps/PSConstants.h"
#include "game/CJumpZoneComponent.h"
#include "game/CBoxNodeComponent.h"
#include "game/CComponentJumpZone.h"
#include "game/CGameObject.h"
#include "game/CMemoryStream.h"
#include "game/CTriggerShapeBox.h"
#include "game/Capsule.h"
#include <cstdio>

CJumpZoneComponent::CJumpZoneComponent(CGameObject *gameObject)
    : IComponent(gameObject)
{
    m_triggerShapeBox = 0;
    m_unk_1C = 0;
}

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
            capsule.m_unk_0.X = pos.X;
            capsule.m_unk_0.Y = pos.Y;
            capsule.m_unk_0.Z = pos.Z;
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

CJumpZoneComponent::~CJumpZoneComponent()
{
    if (m_triggerShapeBox != 0)
        delete m_triggerShapeBox;
    if (m_componentJumpZone != 0 && m_componentJumpZone != m_unk_8)
        delete m_componentJumpZone;
}

void CJumpZoneComponent::Init()
{
    if (m_triggerShapeBox != 0)
        return;

    IComponent *component = m_gameObject->GetComponent(0x40);
    CBoxNodeComponent *boxComponent = static_cast<CBoxNodeComponent *>(component);
    m_triggerShapeBox = new CTriggerShapeBox(m_gameObject, &boxComponent->m_componentBuiltinBox);
}

void CJumpZoneComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentJumpZone = new CComponentJumpZone();
        m_componentJumpZone->Load(stream);
    } else {
        m_componentJumpZone = static_cast<CComponentJumpZone *>(m_unk_8);
    }
    m_unk_1C = m_componentJumpZone->m_unk_8;
    if (!m_componentJumpZone) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x3d,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/JumpZoneComponent.cpp");
    }
}

void CJumpZoneComponent::SaveSave(CMemoryStream *stream)
{
    stream->Write(m_unk_1C);
}

void CJumpZoneComponent::SaveLoad(CMemoryStream *stream)
{
    stream->Read(m_unk_1C);
}

bool CJumpZoneComponent::CheckCinematicCamera()
{
    if (m_unk_1C <= 0)
        return false;

    --m_unk_1C;
    return true;
}

bool CJumpZoneComponent::CheckIntersection(const Capsule &capsule)
{
    return m_triggerShapeBox->IntersectWith(capsule);
}

void CJumpZoneComponent::Update(int)
{
}

int CJumpZoneComponent::GetType() const
{
    return 0x3c;
}
