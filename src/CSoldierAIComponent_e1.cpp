#include "game/CSoldierAIComponent.h"
#include "game/CWeaponComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameObject.h"

bool CSoldierAIComponent::CanSprint()
{
    CWeaponComponent *weaponComponent = m_weaponComponent;
    return weaponComponent->IsShotgun();
}

void CSoldierAIComponent::DropBloodDecal()
{
    m_unk_D0 = 700;
    m_unk_D4 = 0xa8c;
}

void CSoldierAIComponent::SetForceCover(bool value)
{
    reinterpret_cast<bool *>(m_componentSoldierAI)[0x34] = value;
}

int CSoldierAIComponent::GetMood()
{
    return m_componentSoldierAI->m_unk_C;
}

void CSoldierAIComponent::SetHitByExplosive(bool value)
{
    m_hitByExplosive = value;
}

int CSoldierAIComponent::GetTeam()
{
    return m_team;
}

void CSoldierAIComponent::DropBloodStain()
{
    m_unk_D0 = 2000;
    m_unk_D4 = 0;
}

void CSoldierAIComponent::SetWeaponVisisble(bool value)
{
    m_unk_118->SetVisible(value);
    m_unk_11C->SetVisible(value);
}

void CSoldierAIComponent::SwitchToSecondaryWeapon()
{
    m_unk_118->SetVisible(0);
    CGameObject *gameObject = m_unk_11C;
    m_weaponComponent = static_cast<CWeaponComponent *>(gameObject->GetComponent(0x1e));
    m_unk_11C->SetVisible(1);
}
