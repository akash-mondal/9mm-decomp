#include "game/CGameObject.h"
#include "game/CActorsCollisionComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CPool.h"
#include "game/CSoldierAIComponent.h"
#include "game/CZone.h"
#include "game/NPCAnimationComponent.h"

void CGameObject::Validate()
{
    m_unk_50 = true;
    SetVisible(true);
}

void CGameObject::SetTeam(char team)
{
    m_team = team;
}

void CGameObject::ResetOldPosition()
{
    m_unk_C0 = m_unk_58;
}

int CGameObject::GetTeam()
{
    CSoldierAIComponent* soldier = static_cast<CSoldierAIComponent*>(GetComponent(0x2d));
    if (soldier != 0)
        return soldier->GetTeam();
    return m_team;
}

bool CGameObject::IsEnemy(CGameObject* object)
{
    CSoldierAIComponent* soldier = static_cast<CSoldierAIComponent*>(GetComponent(0x2d));
    if (soldier == 0)
        return true;
    return soldier->IsEnemy(object->GetTeam());
}

void CGameObject::ReqInvalidate()
{
    if (m_pool != 0 && m_unk_50)
        m_pool->FreeElement(this);
}

void CGameObject::RemoveComponent(IComponent* component)
{
    if (component == 0)
        printf("assert %s failed(%d) %s\n", "pComponent", 0x119,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/GameObject.cpp");

    switch (component->GetType()) {
    case 0x0c:
        m_animationComponent = 0;
        break;
    case 0x10:
        m_actorsCollisionComponent = 0;
        break;
    case 0x11:
        m_healthComponent = 0;
        break;
    case 0x12:
        m_targetableComponent = 0;
        break;
    case 0x13:
        m_motionComponent = 0;
        break;
    case 0x15:
        m_awarenessComponent = 0;
        break;
    case 0x18:
        m_unk_10C = 0;
        break;
    case 0x24:
        m_debugDrawComponent = 0;
        break;
    case 0x2a:
        m_interactiveComponent = 0;
        break;
    case 0x2d:
        m_unk_EC = 0;
        m_unk_F0 = 0;
        break;
    case 0x2f:
        m_destroyableComponent = 0;
        break;
    case 0x34:
        m_unk_118 = 0;
        break;
    case 0x35:
        m_affectableComponent = 0;
        break;
    case 0x3b:
        m_enemySpawnPointComponent = 0;
        break;
    }
}

void CGameObject::DetachAllEventsFromZone(CZone* zone)
{
    if (m_unk_175)
        return;

    for (std::map<unsigned int, std::set<IEventRecv*> >::iterator it = m_unk_4.begin(); it != m_unk_4.end(); ++it)
        zone->detach(it->first, static_cast<IEventRecv*>(this));
}

void CGameObject::onEvent(const IEvent* event, const EventManager*)
{
    if (m_unk_13C && event != 0)
        raiseAsync(*event);
}

int CGameObject::GetCurrentAnimationLength()
{
    if (m_animationComponent != 0)
        return m_animationComponent->m_unk_24;
    if (m_npcAnimationComponent == 0)
        return 0;

    typedef int (CGameObject::*GetCurrentAnimationLengthFunction)();
    GetCurrentAnimationLengthFunction function =
        reinterpret_cast<GetCurrentAnimationLengthFunction>(
            &NPCAnimationComponent::GetCurrentAnimationLength);
    [[clang::musttail]] return (reinterpret_cast<CGameObject*>(m_npcAnimationComponent)->*function)();
}

void CGameObject::PlayAnimation(const char* name, int priority)
{
    if (m_animationComponent != 0) {
        int id = m_animationComponent->GetAnimnationIdFromName(name);
        m_animationComponent->PlayAnimation(id, priority);
        return;
    }

    if (m_npcAnimationComponent != 0) {
        int id = m_npcAnimationComponent->GetAnimnationIdFromName(name);
        m_npcAnimationComponent->PlayAnimation(id, priority, false, 1.0f);
    }
}

void CGameObject::PlayAnimation(const char* name, bool loop, bool reverse, int priority)
{
    if (m_animationComponent == 0 && m_npcAnimationComponent == 0)
        return;

    PlayAnimation(name, priority);

    if (m_animationComponent == 0) {
        m_npcAnimationComponent->SetCurrentAnimationLoop(loop);
        m_npcAnimationComponent->SetCurrentAnimationSpeed(reverse ? -1.0f : 1.0f);
        return;
    }

    if (m_animationComponent->m_unk_14 != 0)
        m_animationComponent->m_unk_34 = loop;

    float newSpeed = reverse ? -1.0f : 1.0f;
    if (m_animationComponent->m_unk_14 != 0) {
        float oldSpeed = m_animationComponent->m_unk_30;
        m_animationComponent->m_unk_30 = newSpeed;
        if ((0.0f > oldSpeed) != (0.0f > newSpeed)) {
            unsigned int length = static_cast<unsigned int>(m_animationComponent->m_unk_24);
            unsigned int currentFrame = static_cast<unsigned int>(m_animationComponent->m_unk_3C);
            m_animationComponent->m_unk_3C = static_cast<int>(length - 1u - currentFrame);
        }
    }
}

float CGameObject::GetHeight() const
{
    if (m_actorsCollisionComponent != 0)
        return m_actorsCollisionComponent->GetHeight();
    return 0.0f;
}

float CGameObject::GetRadius() const
{
    if (m_actorsCollisionComponent != 0)
        return m_actorsCollisionComponent->GetRadius();
    return 0.0f;
}
