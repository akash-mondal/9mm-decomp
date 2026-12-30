#include "game/CMeleeCombatComponent.h"
#include "functions.h"
#include "globals.h"

int CMeleeCombatComponent::GetType() const
{
    return 9;
}

void CMeleeCombatComponent::Init()
{
    m_unk_1C = 3000;
}

void CMeleeCombatComponent::ResetComponent()
{
    SetState(0);
    m_unk_1C = 3000;
}
