#include "glitch/ps/PSConstants.h"
#include "game/CDogFightComponent.h"
#include "game/CComponentDogFight.h"
#include "game/CComponentListenerArray.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CMemoryStream.h"
#include "game/CSoldierAIComponent.h"
#include "game/CWeaponManager.h"
#include "game/NPCAnimationComponent.h"
#include "game/PlayerComponent.h"
#include "game/CBulletTime.h"
#include "game/CDamage.h"
#include "game/CGameCamera.h"
#include "game/CMinigameControls.h"
#include "game/CMotionComponent.h"
#include "game/EvGeneric.h"
#include "game/FlashManager.h"
#include "game/GlobalEventManager.h"
#include "game/PlayerAnimationComponent.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"

extern int g_ScreenW;
extern int g_ScreenH;
int random(int, int);

enum { EVENT_MINIGAME_FINISHED = 31 };

enum EDogFightState { STATE_IDLE, STATE_LEAP, STATE_HIT, STATE_FIGHT, STATE_DOG_WINS, STATE_PLAYER_WINS };

enum { ROUND_LINE = 0, ROUND_PAUSE = 2, ROUND_BUTTON = 3 };

namespace {

struct SDogFightAnims {
    const char *m_dog[5];
    const char *m_player[5];
};

extern const SDogFightAnims g_anims = {
    { "dog_mc_attack_and_miss_2", "dog_mc_dogfight_attack", "dog_mc_dogfight_loop", "dog_mc_dogfight_dogwin", "dog_mc_dogfight_dogloose" },
    { "mc_na", "mc_dogfight_attack", "mc_dogfight_loop", "mc_dogfight_mcloose", "mc_dogfight_mcwin" },
};

}

bool CDogFightComponent::m_playFirstWinSound;

void CDogFightComponent::ResetComponent()
{
    SetState(0);
    m_playFirstWinSound = true;
}

void CDogFightComponent::OnEvent(int event, const void *data)
{
    switch (event)
    {
    case 5:
    {
        const char *name = *static_cast<const char *const *>(data);
        if (!strcmp(name, "LEAP_HIT"))
            SetState(2);
        break;
    }
    }
}

CDogFightComponent::CDogFightComponent(CGameObject *gameObject)
    : IComponent(gameObject), m_unk_14(0)
{
}

void CDogFightComponent::Load(CMemoryStream *stream)
{
    if (stream != NULL)
    {
        m_componentDogFight = new CComponentDogFight;
        m_componentDogFight->m_unk_4 = stream->ReadChar() != '\0';
    }
    else
    {
        m_componentDogFight = static_cast<CComponentDogFight *>(m_unk_8);
    }

    CComponentDogFight *m_pLocalTemplate = m_componentDogFight;
    if (m_pLocalTemplate == NULL)
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 109,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/DogFightComponent.cpp");
}

void CDogFightComponent::Init()
{
    m_gameObject->m_npcAnimationComponent->m_unk_108.AddComponent(this);
    m_playFirstWinSound = true;
}

CDogFightComponent::~CDogFightComponent()
{
    if (m_componentDogFight != NULL && m_componentDogFight != m_unk_8)
        delete m_componentDogFight;
}

bool CDogFightComponent::MayStartLeap()
{
    if (m_unk_14 == STATE_IDLE) {
        CGameObject *player = CLevel::GetLevel()->GetPlayer();
        const int playerState = CLevel::GetLevel()->GetPlayerComponent()->m_unk_180;
        if (playerState == 0 || playerState == 7) {
            glitch::core::vector3df direction = player->m_unk_58 - m_gameObject->m_unk_58;
            const float distance = direction.getLength();
            if (distance >= 210.0f && distance <= 240.0f) {
                direction /= distance;
                if (direction.dotProduct(m_gameObject->m_unk_A8) >= 0.75f)
                    return 0.75f <= (-direction).dotProduct(player->m_unk_A8);
            }
        }
    }
    return false;
}

void CDogFightComponent::AdjustPositions()
{
    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    CGameObject *object = m_gameObject;
    glitch::core::vector3df offset(8.0f, 125.0f, 0.0f);
    glitch::core::vector3df origin(0.0f, 0.0f, 0.0f);
    offset.rotateXYBy(player->m_unk_64.Z, origin);

    glitch::core::vector3df position(player->m_unk_58.X + offset.X,
                                     player->m_unk_58.Y + offset.Y,
                                     player->m_unk_58.Z + offset.Z);
    object->SetPosition(position);
    object->RotateYaw(player->m_unk_64.Z - object->m_unk_64.Z + 180.0f);
}

void CDogFightComponent::SetWeaponsVisible(bool visible)
{
    bool soldierVisible = visible && !m_gameObject->IsDead();
    static_cast<CSoldierAIComponent *>(m_gameObject->GetComponent(0x2d))
        ->SetWeaponVisisble(soldierVisible);
    CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(visible);
}

int CDogFightComponent::GetType() const
{
    return 11;
}

void CDogFightComponent::SetState(int state)
{
    if (m_unk_14 == state)
        return;

    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    PlayerComponent *playerComponent = CLevel::GetLevel()->GetPlayerComponent();
    PlayerAnimationComponent *playerAnimation = player->m_playerAnimationComponent;

    switch (m_unk_14) {
    case STATE_IDLE:
        m_gameObject->m_unk_EC->EnableAutomat(false);
        m_gameObject->GetSceneNode()->getSceneNodeFromUID("shadow-node")->setVisible(false);
        playerAnimation->SetCommonAnimMotionParam(7);
        break;
    case STATE_FIGHT:
        FlashManager::GetInstance()->SetButtonVisible(11, false);
        break;
    case STATE_PLAYER_WINS:
        m_gameObject->m_motionComponent->LockTarget(player);
        break;
    }

    m_unk_14 = state;
    m_unk_18 = 0;

    switch (m_unk_14) {
    case STATE_IDLE:
        m_gameObject->m_unk_EC->EnableAutomat(true);
        m_gameObject->GetSceneNode()->getSceneNodeFromUID("shadow-node")->setVisible(true);
        if (!player->IsDead()) {
            playerComponent->EnableMinigame(false);
            playerComponent->EnablePlayerRotate(true);
            playerComponent->m_gameCamera->SwitchToPlayerCamera();
            SetWeaponsVisible(false);
            EvGeneric event(EVENT_MINIGAME_FINISHED);
            GlobalEventManager::GetInstance()->raiseSync(event);
        }
        if (m_playFirstWinSound)
            VoxSoundManager::GetInstance()->Stop("m_park_dogs_action", 79);
        break;

    case STATE_LEAP:
        m_gameObject->m_npcAnimationComponent->StateAnimStop(0);
        m_gameObject->m_npcAnimationComponent->PlayAnimation(g_anims.m_dog[1], 50, false);
        m_gameObject->m_motionComponent->ReleaseTarget();
        playerComponent->m_gameCamera->StartDogFightCamera(m_gameObject, player);
        if (!VoxSoundManager::GetInstance()->IsPlaying("m_park_dogs_action"))
            VoxSoundManager::GetInstance()->Play("m_park_dogs_action", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        VoxSoundManager::GetInstance()->Stop("m_park_dogs_idle", 79);
        break;

    case STATE_HIT:
        playerComponent->EnableMinigame(true);
        CMinigameControls::GetInstance()->start("line", "up", 90000, "", -1, "", -1, "");
        m_unk_20 = 0;
        m_unk_24 = 0;
        playerComponent->EnablePlayerRotate(false);
        playerAnimation->SetCommonAnimMotionParam(3);
        SetWeaponsVisible(false);
        AdjustPositions();
        playerAnimation->CommonAnimStart(g_anims.m_player[1], false, 1.0f, 50);
        VoxSoundManager::GetInstance()->Play("sfx_dog_minigame_bite_start_loop", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        VoxSoundManager::GetInstance()->Play(m_playFirstWinSound ? "m_park_dogs_brass_1" : "m_park_dogs_brass_2", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        m_playFirstWinSound = !m_playFirstWinSound;
        break;

    case STATE_FIGHT:
        m_gameObject->m_motionComponent->StopMotion(false);
        m_gameObject->m_npcAnimationComponent->StateAnimStop(0);
        m_gameObject->m_npcAnimationComponent->PlayAnimation(g_anims.m_dog[2], 50, true);
        playerAnimation->CommonAnimStart(g_anims.m_player[2], true, 1.0f, 50);
        break;

    case STATE_DOG_WINS:
        m_gameObject->m_npcAnimationComponent->PlayAnimation(g_anims.m_dog[3], 50, false);
        playerAnimation->CommonAnimStart(g_anims.m_player[3], false, 1.0f, 50);
        VoxSoundManager::GetInstance()->Stop("sfx_dog_minigame_bite_start_loop", 0);
        break;

    case STATE_PLAYER_WINS:
        m_gameObject->m_npcAnimationComponent->PlayAnimation(g_anims.m_dog[4], 50, false);
        playerAnimation->CommonAnimStart(g_anims.m_player[4], false, 1.0f, 50);
        VoxSoundManager::GetInstance()->Stop("sfx_dog_minigame_bite_start_loop", 0);
        VoxSoundManager::GetInstance()->Play("sfx_dog_minigame_success", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
}

void CDogFightComponent::Update(int elapsed)
{
    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    CLevel::GetLevel()->GetPlayerComponent();
    PlayerAnimationComponent *playerAnimation = player->m_playerAnimationComponent;
    CDamage damage(2.0f);

    if (m_gameObject->IsDead())
        return;

    switch (m_unk_14) {
    case STATE_IDLE:
        if (MayStartLeap())
            SetState(STATE_LEAP);
        break;

    case STATE_LEAP:
        if (m_gameObject->m_npcAnimationComponent->IsCurrentAnimFinished()) {
            SetState(STATE_IDLE);
            return;
        }
        break;

    case STATE_HIT:
        if (m_gameObject->m_npcAnimationComponent->IsCurrentAnimFinished() && playerAnimation->CommonAnimFinished())
            SetState(STATE_FIGHT);
        break;

    case STATE_FIGHT:
        if (m_unk_20 <= 0) {
            if (CMinigameControls::GetInstance()->success()) {
                if (++m_unk_20 <= 0) {
                    CMinigameControls::GetInstance()->start("line", "up", 90000, "", -1, "", -1, "");
                } else {
                    m_unk_24 = 400;
                    m_unk_20 = ROUND_PAUSE;
                }
            }
        } else if (m_unk_20 == ROUND_PAUSE) {
            if (m_unk_24 < 0) {
                const int x = random(100, g_ScreenW - 100);
                const int y = random(100, g_ScreenH - 100);
                CMinigameControls::GetInstance()->startButton(x, y, 1000);
                m_unk_20 = ROUND_BUTTON;
            } else {
                m_unk_24 -= elapsed;
            }
        } else if (!CMinigameControls::GetInstance()->started()) {
            if (CMinigameControls::GetInstance()->success()) {
                SetState(STATE_PLAYER_WINS);
            } else {
                m_unk_20 = ROUND_LINE;
                CMinigameControls::GetInstance()->start("line", "up", 90000, "", -1, "", -1, "");
            }
        }

        if (m_unk_18 > 500) {
            if (player->GetHealth() <= 2.0f)
                SetState(STATE_DOG_WINS);
            player->ReceiveDamage(damage);
            m_unk_18 = 0;
        }
        break;

    case STATE_DOG_WINS:
        if (m_gameObject->m_npcAnimationComponent->IsCurrentAnimFinished() && playerAnimation->CommonAnimFinished())
            SetState(STATE_IDLE);
        break;
    case STATE_PLAYER_WINS:
        if (m_gameObject->m_npcAnimationComponent->IsCurrentAnimFinished() && playerAnimation->CommonAnimFinished())
            SetState(STATE_IDLE);
        break;
    }
    m_unk_18 += elapsed;
}
