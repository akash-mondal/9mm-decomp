#include "game/CSoldierAIComponent.h"
#include "game/CStateAutomatComponent.h"
#include "game/StateAutomat.h"
#include "functions.h"
#include "globals.h"

void CSoldierAIComponent::SA_OnUpdate(StateAutomat::State &state, int value)
{
    CStateAutomatComponent::SA_OnUpdate(state, value);
}

void CSoldierAIComponent::SA_OnFocusLost(StateAutomat::State &state)
{
    CStateAutomatComponent::SA_OnFocusLost(state);
}

void CSoldierAIComponent::StopShootSound()
{
    m_weaponComponent->StopPlayingShootSound(0);
}
