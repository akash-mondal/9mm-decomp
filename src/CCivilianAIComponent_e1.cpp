#include "game/CCivilianAIComponent.h"
#include "game/CMemoryStream.h"
#include "game/CStateAutomatComponent.h"
#include "game/StateAutomat.h"
#include "functions.h"
#include "globals.h"
#include "Structs/GameObjectState.h"
#include "game/EventManager.h"
#include "game/IEvent.h"
#include "game/GameObjectState.h"
#include "Structs/SA_State.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"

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

void CCivilianAIComponent::SaveSave(CMemoryStream *memoryStream)
{
    CStateAutomatComponent::SaveSave(memoryStream);
}

void CCivilianAIComponent::OnEvent(int value, const void *data)
{
    CStateAutomatComponent::OnEvent(value, data);
}

GameObjectState *CCivilianAIComponent::SA_CreateState(StateAutomat &stateAutomat, const Structs::SA_State &a_State)
{
    return CStateAutomatComponent::SA_CreateState(stateAutomat, a_State);
}

void CCivilianAIComponent::SA_OnUpdate(StateAutomat::State &state, int value)
{
    CStateAutomatComponent::SA_OnUpdate(state, value);
}

void CCivilianAIComponent::SA_OnFocusLost(StateAutomat::State &state)
{
    CStateAutomatComponent::SA_OnFocusLost(state);
}

void CCivilianAIComponent::onEvent(const IEvent *event, const EventManager *eventManager)
{
}

void CCivilianAIComponent::ResetComponent()
{
    m_isAutomatEnabled = 1;
    if (m_stateAutomat) {
        m_stateAutomat->ResetAllStates();
    }
}

void CCivilianAIComponent::Update(int value)
{
    CheckJumpDir();
    CStateAutomatComponent::Update(value);
    m_unk_3C = 0;
}

void CCivilianAIComponent::SA_ProcessScriptInstruction(int value, int value2)
{
    switch (value) {
    case 7:
        CGameObject *gameObject = CLevel::GetLevel()->GetPlayer();
        m_gameObject->m_motionComponent->LookAtYaw(gameObject, 360.0f);
        m_gameObject->m_motionComponent->LockTarget(gameObject);
        return;
    case 8:
        m_gameObject->m_motionComponent->ReleaseTarget();
        return;
    case 0xc:
        return;
    default:
        CStateAutomatComponent::SA_ProcessScriptInstruction(value, value2);
        return;
    }
}

CCivilianAIComponent::~CCivilianAIComponent()
{
}
