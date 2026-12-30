#include "game/CJumpZoneComponent.h"
#include "game/CBoxNodeComponent.h"
#include "game/CComponentJumpZone.h"
#include "game/CGameObject.h"
#include "game/CMemoryStream.h"
#include "game/CTriggerShapeBox.h"
#include "game/Capsule.h"

extern void *g_00528128;

int CJumpZoneComponent::GetType() const
{
    return 0x3c;
}

void CJumpZoneComponent::Update(int)
{
}

bool CJumpZoneComponent::CheckIntersection(const Capsule &capsule)
{
    return m_triggerShapeBox->IntersectWith(capsule);
}

bool CJumpZoneComponent::CheckCinematicCamera()
{
    if (m_unk_1C <= 0)
        return false;

    --m_unk_1C;
    return true;
}

void CJumpZoneComponent::SaveLoad(CMemoryStream *stream)
{
    stream->Read(m_unk_1C);
}

void CJumpZoneComponent::SaveSave(CMemoryStream *stream)
{
    stream->Write(m_unk_1C);
}

void CJumpZoneComponent::Init()
{
    if (m_triggerShapeBox != 0)
        return;

    IComponent *component = m_gameObject->GetComponent(0x40);
    CBoxNodeComponent *boxComponent = static_cast<CBoxNodeComponent *>(component);
    m_triggerShapeBox = new CTriggerShapeBox(m_gameObject, &boxComponent->m_componentBuiltinBox);
}

CJumpZoneComponent::~CJumpZoneComponent()
{
    *reinterpret_cast<void **>(this) = &g_00528128;
    delete m_triggerShapeBox;
    if (m_componentJumpZone != 0 && m_componentJumpZone != m_unk_8)
        delete m_componentJumpZone;
}

__attribute__((optnone))
CJumpZoneComponent::CJumpZoneComponent(CGameObject *gameObject)
    : IComponent(gameObject)
{
    m_triggerShapeBox = 0;
    m_unk_1C = 0;
}
