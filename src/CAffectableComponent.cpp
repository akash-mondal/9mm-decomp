#include "game/CAffectableComponent.h"
#include "game/CComponentAffectable.h"
#include "game/CGameObject.h"
#include "game/CMemoryStream.h"
#include "game/CSoldierAIComponent.h"
#include "game/CZone.h"

void CAffectableComponent::Init()
{
}

void CAffectableComponent::ReInit()
{
    Init();
}

void CAffectableComponent::ResetComponent()
{
    Init();
}

void CAffectableComponent::Update(int)
{
}

__attribute__((optnone)) CAffectableComponent::~CAffectableComponent()
{
    if (m_componentAffectable != 0 && m_componentAffectable != m_unk_8) {
        delete m_componentAffectable;
        m_componentAffectable = 0;
    }
}

void CAffectableComponent::Load(CMemoryStream *stream)
{
    if (stream != 0) {
        m_componentAffectable = new CComponentAffectable();
        m_componentAffectable->m_unk_4 = stream->ReadFloat();
    } else {
        m_componentAffectable = static_cast<CComponentAffectable *>(m_unk_8);
    }

    if (m_componentAffectable == 0) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x2b,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/AffectableComponent.cpp");
    }
}

void CAffectableComponent::GetHit()
{
    CZone *zone = m_gameObject->m_unk_CC;
    std::vector<CGameObject *>::iterator it = zone->m_unk_54.begin();
    while (it != zone->m_unk_54.end()) {
        CSoldierAIComponent *soldier = static_cast<CSoldierAIComponent *>((*it)->GetComponent(0x2d));
        if (soldier != 0) {
            glitch::core::vector3df position = (*it)->m_unk_58;
            float deltaX = position.X - m_gameObject->m_unk_58.X;
            float deltaY = position.Y - m_gameObject->m_unk_58.Y;
            float deltaZ = position.Z - m_gameObject->m_unk_58.Z;
            float distance = __builtin_sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
            if (distance <= m_componentAffectable->m_unk_4)
                soldier->m_unk_84 = true;
        }
        ++it;
    }
}

__attribute__((optnone)) CAffectableComponent::CAffectableComponent(CGameObject *gameObject)
    : IComponent()
{
    m_gameObject = gameObject;
    m_unk_8 = 0;
    m_unk_C = false;
    m_unk_D = true;
}

int CAffectableComponent::GetType() const
{
    return 0x35;
}

void CAffectableComponent::Enable(bool enabled)
{
    m_unk_D = enabled;
}
