#include "game/CCivilianAIComponent.h"
#include "game/CMemoryStream.h"
#include "game/CStateAutomatComponent.h"
#include "game/StateAutomat.h"
#include "functions.h"
#include "globals.h"
#include "Structs/GameObjectState.h"

void CCivilianAIComponent::SaveLoad(CMemoryStream *memoryStream)
{
    CStateAutomatComponent::SaveLoad(memoryStream);
}

void CCivilianAIComponent::SA_OnFocusGain(StateAutomat::State &state)
{
    CStateAutomatComponent::SA_OnFocusGain(state);
}

Structs::GameObjectState *CCivilianAIComponent::SA_CreateStateData(int value, CMemoryStream *memoryStream)
{
    return CStateAutomatComponent::SA_CreateStateData(value, memoryStream);
}

void CCivilianAIComponent::ReInit()
{
}
