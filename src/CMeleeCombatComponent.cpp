#include "game/CMeleeCombatComponent.h"
#include "game/CBulletTime.h"
#include "game/CComponentMeleeCombat.h"
#include "game/CDamage.h"
#include "game/CGameCamera.h"
#include "game/CHealthComponent.h"
#include "game/CMemoryStream.h"
#include "game/CWeaponManager.h"
#include "game/VoxSoundManager.h"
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

extern int g_ScreenW;
extern int g_ScreenH;
int random(int, int);

enum EMeleeCombatState { STATE_IDLE, STATE_ATTACK, STATE_PLAYER_HITS, STATE_ENEMY_HITS, STATE_PLAYER_DIES };

enum { LAST_ROUND = 3 };

namespace {

struct SRoundAnims {
    const char *m_attacker[4];
    const char *m_defender[4];
};

extern const SRoundAnims g_anims[] = {
    { { "att_ph01_part1", "att_ph01_part2-win", "att_ph01_part2-fail_hit_fatality", "att_ph01_part2-fail_hit_fatality" },
      { "def_ph01_part1", "def_ph01_part2-win", "def_ph01_part2-fail_hit", "def_ph01_part2-fail_fatality" } },
    { { "att_ph02_part1", "att_ph02_part2-win_fail_hit_fatality", "att_ph02_part2-win_fail_hit_fatality", "att_ph02_part2-win_fail_hit_fatality" },
      { "def_ph02_part1", "def_ph02_part2-win", "def_ph02_part2-fail_hit", "def_ph02_part2-fail_fatality" } },
    { { "att_ph03_part1", "att_ph03_part2-win_fail_hit_fatality", "att_ph03_part2-win_fail_hit_fatality", "att_ph03_part2-win_fail_hit_fatality" },
      { "def_ph03_part1", "def_ph03_part2-win", "def_ph03_part2-fail_hit", "def_ph03_part2-fail_fatality" } },
    { { "att_ph04_part1", "att_ph04_part2_win", "att_ph04_part2-fail_fatality", "att_ph04_part2-fail_fatality" },
      { "def_ph04_part1", "def_ph04_part2_win", "def_ph04_part2-fail_fatality", "def_ph04_part2-fail_fatality" } },
};

}

static inline void SetTimeScale(CBulletTime *bulletTime, float scale)
{
    bulletTime->m_unk_4C = scale;
}

CMeleeCombatComponent::CMeleeCombatComponent(CGameObject *gameObject)
    : IComponent(gameObject)
    , m_unk_14(0)
    , m_unk_24(0)
{
}

CMeleeCombatComponent::~CMeleeCombatComponent()
{
    if (m_componentMeleeCombat && m_componentMeleeCombat != m_unk_8)
        delete m_componentMeleeCombat;
}

void CMeleeCombatComponent::ResetComponent()
{
    SetState(0);
    m_unk_1C = 3000;
}

bool CMeleeCombatComponent::MayStartCombat()
{
    if (m_unk_14 != 0 || m_unk_1C <= 2999) {
        return false;
    }

    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    if (CLevel::GetLevel()->GetPlayerComponent()->m_unk_180 != 0) {
        return false;
    }

    CGameObject *owner = m_gameObject;
    glitch::core::vector3df dir = player->GetPosition() - owner->GetPosition();
    const float dist = dir.getLength();
    if (dist > 130.0f) {
        return false;
    }

    dir /= dist;
    if (dir.dotProduct(owner->m_unk_A8) < -1.0f) {
        return false;
    }
    return -1.0f <= (-dir).dotProduct(player->m_unk_A8);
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
            if (CMinigameControls::GetInstance()->success()) {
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

void CMeleeCombatComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentMeleeCombat = new CComponentMeleeCombat();
        m_componentMeleeCombat->Load(stream);
    } else {
        m_componentMeleeCombat = static_cast<CComponentMeleeCombat *>(m_unk_8);
    }
    if (!m_componentMeleeCombat) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x89,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/MeleeCombatComponent.cpp");
    }
}

void CMeleeCombatComponent::Init()
{
    m_unk_1C = 3000;
}

int CMeleeCombatComponent::GetType() const
{
    return 9;
}

void CMeleeCombatComponent::SetState(int state)
{
    if (m_unk_14 == state)
        return;

    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    PlayerComponent *playerComponent = CLevel::GetLevel()->GetPlayerComponent();
    PlayerAnimationComponent *playerAnimation = player->m_playerAnimationComponent;
    CDamage playerDamage(10.0f);
    CDamage enemyDamage(30.0f);

    int animLength;
    const int oldState = m_unk_14;
    switch (oldState) {
    case STATE_IDLE:
        m_gameObject->m_unk_EC->EnableAutomat(false);
        m_unk_18 = 0;
        m_unk_24 = 0;
        playerComponent->EnableMinigame(true);
        playerComponent->EnablePlayerRotate(false);
        playerComponent->m_gameCamera->StartMeleeCombatCamera(m_gameObject, player);
        playerComponent->m_gameCamera->SetFovInterpolation(CGameCamera::FOV, 300.0f);
        CLevel::GetLevel()->m_weaponManager->StopShooting(false);
        m_unk_20 = CBulletTime::GetInstance()->m_unk_4C;
        CBulletTime::GetInstance()->m_unk_4C = 0.2f;
        CBulletTime::GetInstance()->Deactivate();
        CBulletTime::GetInstance()->Activate(false);
        playerAnimation->SetCommonAnimMotionParam(3);
        m_gameObject->m_motionComponent->StopMotion(false);
        m_gameObject->m_npcAnimationComponent->StateAnimStop(0);
        SetWeaponsVisible(false);
        m_gameObject->m_motionComponent->ReleaseTarget();
        if (m_gameObject->m_unk_EC)
            m_gameObject->m_unk_EC->NotifyAllForMeleeFight(true);
        AdjustPositions();
        VoxSoundManager::GetInstance()->Stop("m_urban_radio1", 0);
        if (m_componentMeleeCombat->m_unk_5)
            VoxSoundManager::GetInstance()->Play("m_urban_final_boss", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;

    case STATE_ATTACK:
        CMinigameControls::GetInstance()->reset();
        CBulletTime::GetInstance()->m_unk_4C = 0.6f;
        break;

    case STATE_PLAYER_HITS:
        m_unk_18++;
        break;

    case STATE_ENEMY_HITS:
        m_unk_18++;
        m_unk_24++;
        player->ReceiveDamage(playerDamage);
        break;

    case STATE_PLAYER_DIES:
        m_unk_24++;
        player->ReceiveDamage(playerDamage);
        player->m_healthComponent->m_unk_14 = 0.0f;
        break;
    }

    m_unk_14 = state;
    m_unk_1C = 0;

    switch (m_unk_14) {
    case STATE_IDLE:
        if (oldState != STATE_PLAYER_HITS)
            m_gameObject->m_unk_EC->EnableAutomat(true);
        if (!player->IsDead()) {
            playerComponent->EnableMinigame(false);
            playerComponent->EnablePlayerRotate(true);
            playerComponent->m_gameCamera->SwitchToPlayerCamera();
            SetWeaponsVisible(true);
        }
        CBulletTime::GetInstance()->Deactivate();
        SetTimeScale(CBulletTime::GetInstance(), m_unk_20);
        playerAnimation->SetHeadRotationTarget(NULL);
        playerComponent->m_unk_416 = false;
        if (m_gameObject->m_unk_EC)
            m_gameObject->m_unk_EC->NotifyAllForMeleeFight(false);
        if (m_componentMeleeCombat->m_unk_5)
            VoxSoundManager::GetInstance()->Stop("m_urban_final_boss", 2000);
        break;

    case STATE_ATTACK: {
        m_gameObject->m_npcAnimationComponent->PlayAnimation(g_anims[m_unk_18].m_attacker[0], 50, false);
        playerAnimation->CommonAnimStart(g_anims[m_unk_18].m_defender[0], false, 1.0f, 50);
        animLength = m_gameObject->m_npcAnimationComponent->GetCurrentAnimationLength();
        const int x = random(100, g_ScreenW - 100);
        const int y = random(100, g_ScreenH - 100);
        CMinigameControls::GetInstance()->startButton(x, y, animLength);
        CBulletTime::GetInstance()->m_unk_4C = 0.2f;
        break;
    }

    case STATE_PLAYER_HITS:
        m_gameObject->m_npcAnimationComponent->PlayAnimation(g_anims[m_unk_18].m_attacker[1], 50, false);
        playerAnimation->CommonAnimStart(g_anims[m_unk_18].m_defender[1], false, 1.0f, 50);
        if (m_unk_18 >= LAST_ROUND) {
            m_gameObject->m_healthComponent->SetImmortal(false);
            m_gameObject->ReceiveDamage(enemyDamage);
        }
        break;

    case STATE_ENEMY_HITS:
        m_gameObject->m_npcAnimationComponent->PlayAnimation(g_anims[m_unk_18].m_attacker[2], 50, false);
        playerAnimation->CommonAnimStart(g_anims[m_unk_18].m_defender[2], false, 1.0f, 50);
        playerComponent->m_unk_416 = true;
        break;

    case STATE_PLAYER_DIES:
        m_gameObject->m_npcAnimationComponent->PlayAnimation(g_anims[m_unk_18].m_attacker[3], 50, false);
        playerAnimation->CommonAnimStart(g_anims[m_unk_18].m_defender[3], false, 1.0f, 50);
        playerComponent->m_unk_416 = true;
        break;
    }
}
