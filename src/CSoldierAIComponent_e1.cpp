#include "game/CSoldierAIComponent.h"
#include "game/CWeaponComponent.h"
#include "functions.h"
#include "globals.h"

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
