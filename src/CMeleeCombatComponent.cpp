#include "game/CMeleeCombatComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/PlayerComponent.h"
#include "game/PlayerAnimationComponent.h"
#include "game/NPCAnimationComponent.h"
#include "game/CMotionComponent.h"
#include "game/CMinigameControls.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include <math.h>
#include <stdio.h>
#include "game/CSoldierAIComponent.h"

void CMeleeCombatComponent::ResetComponent()
{
    SetState(0);
    m_unk_1C = 3000;
}

void CMeleeCombatComponent::Update(int deltaTime)
{
    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    CLevel::GetLevel()->GetPlayerComponent();

    switch (m_unk_14) {
    case 0:
        if (m_gameObject->IsDead())
            return;
        if (MayStartCombat())
            SetState(1);
        break;
    case 1:
        AdjustPositions();
        if (m_gameObject->m_npcAnimationComponent->IsCurrentAnimFinished()) {
            if (!CMinigameControls::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 18,
                    "../../src/Game/Gameplay/MinigameControls.h");
            }
            if (CMinigameControls::Singleton->success()) {
                SetState(2);
            } else {
                float health = player->GetHealth();
                const bool shouldAttack = m_unk_24 > 0 || m_unk_18 > 2;
                if (health <= 10.0f || shouldAttack)
                    SetState(4);
                else
                    SetState(3);
            }
        }
        break;
    case 2:
    case 3:
        if (!m_gameObject->m_npcAnimationComponent->IsCurrentAnimFinished()) {
            int motionState = m_gameObject->m_motionComponent->m_unk_16C;
            if (motionState == 0 || motionState == 4)
                break;
        }
        if (m_unk_18 > 2)
            SetState(0);
        else
            SetState(1);
        break;
    case 4:
        if (m_gameObject->m_npcAnimationComponent->IsCurrentAnimFinished())
            SetState(0);
        break;
    }
    m_unk_1C += deltaTime;
}

void CMeleeCombatComponent::AdjustPositions()
{
    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    CGameObject *owner = m_gameObject;
    glitch::core::vector3df direction = owner->GetPosition() - player->GetPosition();
    direction /= direction.getLength();
    owner->SetPosition(direction * 97.37848663330078f + player->GetPosition());

    const float angleOffset = static_cast<float>(atan2(23.899999618530273, 94.4000015258789) * glitch::core::RADTODEG64);
    const float targetYaw = static_cast<float>(-90.0 - glitch::core::vector2df(direction.X, direction.Y).getAngle());
    player->RotateYaw(targetYaw - player->m_unk_64.Z + angleOffset);
    owner->RotateYaw(targetYaw - owner->m_unk_64.Z + angleOffset + 180.0f);
    CLevel::GetLevel()->GetPlayerComponent()->m_playerAnimationComponent->SetHeadRotationTarget(owner);
}

void CMeleeCombatComponent::SetWeaponsVisible(bool value)
{
    bool ok;
    CGameObject *gameObject;
    if (!value || (gameObject = m_gameObject, (ok = 1, gameObject->IsDead()))) {
        ok = 0;
    }
    gameObject = m_gameObject;
    static_cast<CSoldierAIComponent *>(gameObject->GetComponent(0x2d))->SetWeaponVisisble(ok);
    CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(value);
}

void CMeleeCombatComponent::Init()
{
    m_unk_1C = 3000;
}

int CMeleeCombatComponent::GetType() const
{
    return 9;
}
