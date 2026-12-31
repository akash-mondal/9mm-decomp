#include "game/CCivilianAIComponent.h"
#include "game/CComponentCivilianAI.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CMemoryStream.h"
#include "game/PlayerComponent.h"
#include "glitch/core/vector2d.h"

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

void CCivilianAIComponent::CheckJumpDir()
{
    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    PlayerComponent *playerComponent = CLevel::GetLevel()->GetPlayerComponent();

    CGameObject *owner = m_gameObject;
    float diffX = owner->m_unk_58.X - player->m_unk_58.X;
    float diffY = owner->m_unk_58.Y - player->m_unk_58.Y;
    float diffZ = owner->m_unk_58.Z - player->m_unk_58.Z;
    if (diffX * diffX + diffY * diffY + diffZ * diffZ > 90000.0f)
        return;

    float speed = __builtin_sqrtf(
        playerComponent->m_unk_2A4.X * playerComponent->m_unk_2A4.X +
        playerComponent->m_unk_2A4.Y * playerComponent->m_unk_2A4.Y +
        playerComponent->m_unk_2A4.Z * playerComponent->m_unk_2A4.Z);
    if (speed * 1000.0f < 200.0f)
        return;

    glitch::core::vector2df ownerDir = { owner->m_unk_A8.X, owner->m_unk_A8.Y };
    ownerDir.normalize();

    CGameObject *aimOwner = m_gameObject;
    glitch::core::vector2df aimDir = { aimOwner->m_unk_9C.X, aimOwner->m_unk_9C.Y };
    aimDir.normalize();

    glitch::core::vector2df velocityDir = {
        playerComponent->m_unk_2A4.X,
        playerComponent->m_unk_2A4.Y
    };
    velocityDir.normalize();

    CGameObject *targetOwner = m_gameObject;
    glitch::core::vector2df toPlayerDir = {
        player->m_unk_58.X - targetOwner->m_unk_58.X,
        player->m_unk_58.Y - targetOwner->m_unk_58.Y
    };
    toPlayerDir.normalize();

    float ownerVelocityDot = ownerDir.X * velocityDir.X + ownerDir.Y * velocityDir.Y;
    if (__builtin_fabsf(ownerVelocityDot) >= 0.7071067811865476) {
        float aimPlayerDot = aimDir.X * toPlayerDir.X + aimDir.Y * toPlayerDir.Y;
        m_unk_3C = (aimPlayerDot < 0.0f) + 1;
    } else {
        float ownerPlayerDot = ownerDir.X * toPlayerDir.X + ownerDir.Y * toPlayerDir.Y;
        m_unk_3C = !(ownerPlayerDot < 0.0f) + 3;
    }
}
