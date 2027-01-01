#include "glitch/ps/PSConstants.h"
#include "game/CCivilianAIComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameObject.h"
#include "game/CStateAutomatComponent.h"
#include "game/CMemoryStream.h"
#include "game/StateAutomat.h"
#include "Structs/GameObjectState.h"
#include "game/EventManager.h"
#include "game/IEvent.h"
#include "game/GameObjectState.h"
#include "Structs/SA_State.h"
#include "game/CLevel.h"
#include "game/CComponentCivilianAI.h"
#include "game/PlayerComponent.h"
#include "glitch/core/vector2d.h"



int CCivilianAIComponent::GetType() const
{
    return 0x2c;
}

CCivilianAIComponent::CCivilianAIComponent(CGameObject *gameObject)
    : CStateAutomatComponent(gameObject)
{
    m_componentCivilianAI = 0;
    m_unk_3C = 0;
}

CCivilianAIComponent::~CCivilianAIComponent()
{
}

void CCivilianAIComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentCivilianAI = new CComponentCivilianAI();
        stream->ReadString(m_componentCivilianAI->m_unk_4);
    } else {
        m_componentCivilianAI = static_cast<CComponentCivilianAI *>(IComponent::m_unk_8);
    }
    CStateAutomatComponent::Load(m_componentCivilianAI->m_unk_4);
}

void CCivilianAIComponent::Init()
{
    m_gameObject->m_componentListenerArray.AddComponent(this);
}

void CCivilianAIComponent::ResetComponent()
{
    m_isAutomatEnabled = 1;
    if (m_stateAutomat) {
        m_stateAutomat->ResetAllStates();
    }
}

void CCivilianAIComponent::SaveSave(CMemoryStream *memoryStream)
{
    CStateAutomatComponent::SaveSave(memoryStream);
}

void CCivilianAIComponent::SaveLoad(CMemoryStream *memoryStream)
{
    CStateAutomatComponent::SaveLoad(memoryStream);
}

void CCivilianAIComponent::Update(int value)
{
    CheckJumpDir();
    CStateAutomatComponent::Update(value);
    m_unk_3C = 0;
}

void CCivilianAIComponent::CheckJumpDir()
{
    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    PlayerComponent *playerComponent = CLevel::GetLevel()->GetPlayerComponent();

    CGameObject *owner = m_gameObject;
    float diffZ = owner->m_unk_58.Z - player->m_unk_58.Z;
    float diffY = owner->m_unk_58.Y - player->m_unk_58.Y;
    float diffX = owner->m_unk_58.X - player->m_unk_58.X;
    if (diffX * diffX + diffY * diffY + diffZ * diffZ > 90000.0f)
        return;

    float speed = __builtin_sqrtf(
        playerComponent->m_unk_2A4.X * playerComponent->m_unk_2A4.X +
        playerComponent->m_unk_2A4.Y * playerComponent->m_unk_2A4.Y +
        playerComponent->m_unk_2A4.Z * playerComponent->m_unk_2A4.Z);
    if (speed * 1000.0f < 200.0f)
        return;

    glitch::core::vector2df ownerTmp = { owner->m_unk_A8.X, owner->m_unk_A8.Y };
    glitch::core::vector2df ownerDir = ownerTmp.normalize();

    CGameObject *aimOwner = m_gameObject;
    glitch::core::vector2df aimTmp = { aimOwner->m_unk_9C.X, aimOwner->m_unk_9C.Y };
    glitch::core::vector2df aimDir = aimTmp.normalize();

    glitch::core::vector2df velocityTmp = {
        playerComponent->m_unk_2A4.X,
        playerComponent->m_unk_2A4.Y
    };
    glitch::core::vector2df velocityDir = velocityTmp.normalize();

    CGameObject *targetOwner = m_gameObject;
    glitch::core::vector2df toPlayerTmp = {
        player->m_unk_58.X - targetOwner->m_unk_58.X,
        player->m_unk_58.Y - targetOwner->m_unk_58.Y
    };
    glitch::core::vector2df toPlayerDir = toPlayerTmp.normalize();

    float ownerVelocityDot = ownerDir.X * velocityDir.X + ownerDir.Y * velocityDir.Y;
    if (__builtin_fabsf(ownerVelocityDot) >= 0.7071067811865476) {
        float aimPlayerDot = aimDir.X * toPlayerDir.X + aimDir.Y * toPlayerDir.Y;
        m_unk_3C = (aimPlayerDot < 0.0f) + 1;
    } else {
        float ownerPlayerDot = ownerDir.X * toPlayerDir.X + ownerDir.Y * toPlayerDir.Y;
        m_unk_3C = !(ownerPlayerDot < 0.0f) + 3;
    }
}

void CCivilianAIComponent::OnEvent(int value, const void *data)
{
    CStateAutomatComponent::OnEvent(value, data);
}

Structs::GameObjectState *CCivilianAIComponent::SA_CreateStateData(int value, CMemoryStream *memoryStream)
{
    return CStateAutomatComponent::SA_CreateStateData(value, memoryStream);
}

GameObjectState *CCivilianAIComponent::SA_CreateState(StateAutomat &stateAutomat, const Structs::SA_State &a_State)
{
    return CStateAutomatComponent::SA_CreateState(stateAutomat, a_State);
}

int CCivilianAIComponent::SA_CheckCondition(const StateAutomat::State &state, int condition)
{
    switch (condition) {
    case 0x53:
        return m_unk_3C == 1;
    case 0x54:
        return m_unk_3C == 2;
    case 0x55:
        return m_unk_3C == 3;
    case 0x56:
        return m_unk_3C == 4;
    default:
        return CStateAutomatComponent::SA_CheckCondition(state, condition);
    }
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

void CCivilianAIComponent::SA_OnFocusGain(StateAutomat::State &state)
{
    CStateAutomatComponent::SA_OnFocusGain(state);
}

void CCivilianAIComponent::SA_OnUpdate(StateAutomat::State &state, int value)
{
    CStateAutomatComponent::SA_OnUpdate(state, value);
}

void CCivilianAIComponent::SA_OnFocusLost(StateAutomat::State &state)
{
    CStateAutomatComponent::SA_OnFocusLost(state);
}

void CCivilianAIComponent::ReInit()
{
}

void CCivilianAIComponent::onEvent(const IEvent *event, const EventManager *eventManager)
{
}
