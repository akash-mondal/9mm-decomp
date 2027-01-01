// The player: input, movement, aiming, shooting, jumps and the state of the body
#include "game/PlayerComponent.h"
#include "functions.h"
#include "game/Application.h"
#include "game/CBulletTime.h"
#include "game/CCameraShaker.h"
#include "game/CCollisionManager.h"
#include "game/CComponentPlayerComponent.h"
#include "game/CComponentWeapon.h"
#include "game/CDamage.h"
#include "game/CGameCamera.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CHealthComponent.h"
#include "game/CInteractiveComponent.h"
#include "game/CJumpZoneComponent.h"
#include "game/CLevel.h"
#include "game/CMemoryStream.h"
#include "game/CMinigameControls.h"
#include "game/CPlayerBaseComponent.h"
#include "game/CPlayerObjectiveComponent.h"
#include "game/CSoldierAIComponent.h"
#include "game/CSpawnPointObject.h"
#include "game/CTargetableComponent.h"
#include "game/CWayPointObject.h"
#include "game/CWeaponComponent.h"
#include "game/CWeaponManager.h"
#include "game/CZone.h"
#include "game/CZonesManager.h"
#include "game/Capsule.h"
#include "game/EnemySoundsManager.h"
#include "game/FlashJoystick.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"
#include "game/NPCAnimationComponent.h"
#include "game/PlayerAnimationComponent.h"
#include "game/PlayerPosition.h"
#include "game/SoundStateManager.h"
#include "game/Sphere.h"
#include "game/VoxSoundManager.h"
#include "Menus/HudState.h"
#include "glitch/IDevice.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/os/Randomizer.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/SColor.h"
#include <float.h>

extern glitch::IDevice *g_device;
extern const char *SHOOT_ANIM_NAMES[88];
extern const char *HURT_ANIM_NAMES[28];
extern const char *SHOTGUN_RELOAD_ANIM_NAMES[4];

#define PLAYER_COMPONENT_PATH "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Player/PlayerComponent.cpp"

enum EPlayerState {
    PLAYER_STATE_NORMAL = 0,
    PLAYER_STATE_HEAD_BUTT = 1,
    PLAYER_STATE_JUMP_OVER = 2,
    PLAYER_STATE_MINIGAME = 3,
    PLAYER_STATE_ROLL = 4,
    PLAYER_STATE_FALL = 5,
    PLAYER_STATE_CINEMATIC = 6,
    PLAYER_STATE_COMMON_ANIM = 7,
    PLAYER_STATE_WALK = 8,
    PLAYER_STATE_SPECIAL_JUMP = 9,
    PLAYER_STATE_DEAD = 10
};

enum ESpecialJumpPhase { JUMP_PHASE_START = 0, JUMP_PHASE_BEGIN = 1, JUMP_PHASE_FLY = 2, JUMP_PHASE_LAND = 3 };

struct JumpRotation {
    int m_angle;
    int m_time;
};

struct JumpAngles {
    float m_minPitch;
    float m_maxPitch;
    float m_minYaw;
    float m_maxYaw;
};

const char *SPECIAL_JUMPS_ANIMS[6][7] = {
    {"mc_fall_shoot_left", "mc_fall_shoot_straight", "mc_fall_shoot_right", "mc_fall_shoot_up", "mc_fall_shoot_down", "mc_fall_thru_roof_begin",
     "mc_fall_thru_roof_end"},
    {"jump_from_balcony_fly_aim_left", "jump_from_balcony_fly_aim_straight", "jump_from_balcony_fly_aim_right", "jump_from_balcony_fly_aim_up",
     "jump_from_balcony_fly_aim_down", "jump_from_balcony_jump", "jump_from_balcony_fall_150"},
    {"mc_jump_from_balcony_left", "mc_jump_from_balcony_02", "mc_jump_from_balcony_right", "mc_jump_from_balcony_02", "mc_jump_from_balcony_02",
     "mc_jump_from_balcony_01", "mc_jump_from_balcony_03"},
    {"mc_on_cargocart_02_aimleft", "mc_on_cargocart_02_aim", "mc_on_cargocart_02_aimright", "mc_on_cargocart_02_aimup",
     "mc_on_cargocart_02_aimdown", "mc_on_cargocart_01", "mc_on_cargocart_03"},
    {"jump_from_balcony_fly_aim_left", "jump_from_balcony_fly_aim_straight", "jump_from_balcony_fly_aim_right", "jump_from_balcony_fly_aim_up",
     "jump_from_balcony_fly_aim_down", "jump_from_balcony_jump", "jump_from_balcony_fall"},
    {"mc_fall_thru_roof_mansion_shoot_left", "mc_fall_thru_roof_mansion_shoot_straight", "mc_fall_thru_roof_mansion_shoot_right",
     "mc_fall_thru_roof_mansion_shoot_up", "mc_fall_thru_roof_mansion_shoot_down", "mc_fall_thru_roof_mansion_begin",
     "mc_fall_thru_roof_mansion_end"}};

static const JumpRotation SPECIAL_JUMPS_FIRST_PHASE_ROTATIONS[6] = {{170, 290}, {0, 0}, {-40, 80}, {90, 200}, {0, 0}, {0, 0}};

static const JumpAngles SPECIAL_JUMPS_ANGLES[6] = {{-30.0f, 30.0f, -45.0f, 45.0f}, {-30.0f, 30.0f, -110.0f, 110.0f},
                                                  {-30.0f, 30.0f, -70.0f, 70.0f}, {-30.0f, 30.0f, -80.0f, 80.0f},
                                                  {-30.0f, 30.0f, -110.0f, 110.0f}, {-30.0f, 30.0f, -110.0f, 110.0f}};

static const float SPECIAL_JUMPS_SLOW_FACTOR[6] = {0.38f, 0.24f, 0.35f, 0.3f, 0.38f, 0.38f};

static inline float NormalizeAngle(float angle)
{
    while (angle >= 180.0f)
        angle -= 360.0f;
    while (angle < -180.0f)
        angle += 360.0f;
    return angle;
}

static inline void AddToAngle(float &angle, float delta)
{
    if (delta > 360.0f || delta < 0.0f)
        angle = NormalizeAngle(delta + angle);
    else
        angle += delta;
}

static inline bool IsNeighbour(CZone *zone, int id)
{
    return std::find(zone->m_unk_F8.begin(), zone->m_unk_F8.end(), id) != zone->m_unk_F8.end();
}

static inline bool IsNearZero(float value, float limit)
{
    bool nearZero;
    if (value < 0.0f)
        nearZero = value > -limit;
    else
        nearZero = value < limit;
    return nearZero;
}


static inline bool IsNoLongerTargeted(const PlayerComponent *player, int targetedBy)
{
    return !targetedBy && player->m_unk_408 && player->m_unk_25C > 0;
}

static inline CGameObject *GetLocalPlayerObject(const MpManager *manager)
{
    return manager->m_unk_4 >= 0 ? manager->m_unk_4510[manager->m_unk_4]->m_gameObject : 0;
}

void PlayerComponent::Update(int time)
{
    const float SLOW_FOV_FACTOR = 0.7f;
    const int RESPAWN_DELAY = 6000;

    if (CLevel::GetLevel()->m_weaponManager->GetLoadedAmmo() > 0)
        m_unk_1D6 = false;

    if (!CCameraShaker::GetInstance()->RecoilIsActive() && CLevel::GetLevel()->m_unk_71 && ControlMovementActive()) {
        if (!m_unk_415) {
            CCameraShaker::GetInstance()->StartShaking(0x7fffffff, glitch::core::vector3df(0.0015f), glitch::core::vector3df(0.7f),
                                                       glitch::core::vector3df(0.0f), glitch::core::vector3df(0.0f));
            m_unk_415 = true;
        }
    } else if (!CCameraShaker::GetInstance()->RecoilIsActive() &&
               (CLevel::GetLevel()->m_unk_71 || (m_unk_415 && !CLevel::GetLevel()->m_unk_71))) {
        CCameraShaker::GetInstance()->StartShaking(0, glitch::core::vector3df(0.0f), glitch::core::vector3df(0.0f), glitch::core::vector3df(0.0f),
                                                   glitch::core::vector3df(0.0f));
        m_unk_415 = false;
    }

    m_playerBaseComponent->UpdateBase(time);
    UpdateReloadAnim();
    UpdateAutoFireAfterAim();
    UpdateAutoStandUp(time);
    UpdateDelayedSMTurnOff(time);
    m_playerAnimationComponent->RotateHead(NormalizeAngle(m_aimYawOffset), 0.3f);
    m_unk_1D4 = false;
    m_unk_3E4 = 1;

    if (MpManager::GetInstance()->IsMultiplayerGame() &&
        (GetLocalPlayerObject(MpManager::GetInstance())->IsDead() ||
         MpManager::GetInstance()->m_unk_4510[MpManager::GetInstance()->m_unk_4]->m_unk_1C)) {
        if (!m_unk_174) {
            m_playerBaseComponent->ClearHurtEffects();
            SetState(PLAYER_STATE_DEAD);
            m_unk_174 = S_GetTime();
            if (MpManager::GetInstance()->IsMultiplayerGame()) {
                MpManager::GetInstance()->MP_AddCreateObjectMessage(
                    static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_componentWeapon->m_unk_60, 0,
                    CLevel::GetLevel()->GetZonesManager()->FindZoneIndex(m_gameObject->m_unk_CC->m_unk_44),
                    m_gameObject->GetPosition() + glitch::core::vector3df(0.0f, 10.0f, 0.0f));
            }
        } else if (S_GetTime() > m_unk_174 + RESPAWN_DELAY) {
            if (MpManager::GetInstance()->IsServer()) {
                int team = MpManager::GetInstance()->m_unk_4510[m_unk_170]->m_unk_18;
                int spawnPoint = CLevel::GetLevel()->GetRandomSpawnPoint(team, false);
                m_unk_1D0 = spawnPoint;
                Respawn();
                MpManager *manager = MpManager::GetInstance();
                manager->MP_ServerAddRespawnMessage(GetLocalPlayerObject(manager), spawnPoint);
                CLevel::GetLevel()->m_gameCamera->SwitchToPlayerCamera();
            } else {
                MpManager::GetInstance()->MP_ClientAddRequestRespawnMessage();
                m_unk_174 = 0x7fffffff - RESPAWN_DELAY - 1;
            }
        }
    } else if (m_gameObject->IsDead() && m_unk_180 != PLAYER_STATE_DEAD) {
        CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(false);
        SetState(PLAYER_STATE_DEAD);
        return;
    }

    if (m_unk_3B3) {
        if (m_isSprinting) {
            if (ControlActive())
                SetSprinting(false, false);
        } else if (!ControlActive()) {
            SetSprinting(true, false);
        }
    }

    if (m_isSprinting)
        UpdateFromInput(time - 6);
    else
        UpdateFromInput(time);

    if (m_isSprinting) {
        m_gameCamera->SetFovInterpolation(CGameCamera::FOV * SLOW_FOV_FACTOR, 80.0f);
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SetCrouching(false, true);
    }
    UpdateTimers(time);

    float charge = (float)CBulletTime::GetInstance()->GetCurrentCharge() / (float)CBulletTime::GetInstance()->GetMaximumCharge();

    if (m_unk_2C) {
        m_unk_2C = false;
        if (m_unk_4A4 >= m_unk_4A8) {
            m_unk_474 = 0;
            if (CBulletTime::GetInstance()->IsActive()) {
                if (m_unk_180 == PLAYER_STATE_ROLL) {
                    CBulletTime::GetInstance()->Deactivate();
                    m_gameCamera->SetFovInterpolation(CGameCamera::FOV, 100.0f);
                } else {
                    m_unk_478 = (int)(CBulletTime::GetInstance()->GetTimeFactor() * 300.0f);
                }
            } else if (charge >= 0.25f) {
                CBulletTime::GetInstance()->Activate(true);
                m_gameCamera->SetFovInterpolation(CGameCamera::FOV * SLOW_FOV_FACTOR, 100.0f);
                CLevel::GetLevel()->m_weaponManager->AutoTurnPlayerToEnemy();
            }
        }
    }

    if (m_unk_2D) {
        m_unk_2D = false;
        if (m_unk_4A4 >= m_unk_4A8) {
            if (m_unk_180 == PLAYER_STATE_NORMAL ||
                (m_unk_180 == PLAYER_STATE_MINIGAME && CMinigameControls::GetInstance()->m_unk_10 == "line")) {
                m_unk_294 = NormalizeAngle(m_gameObject->m_unk_64.Z + m_aimYawOffset + (float)(atan2(-m_unk_30.X, -m_unk_30.Y) * glitch::core::RADTODEG));
                SetState(PLAYER_STATE_ROLL);
            }
        }
    }
    if (m_unk_4A4 < m_unk_4A8)
        m_unk_4A4 += time;

    if (m_unk_180 == PLAYER_STATE_ROLL && !CBulletTime::GetInstance()->IsActive() && !m_unk_1D5)
        m_playerAnimationComponent->StateAnimSetSpeed(18, 1.0f);

    if (charge <= 0.0f && CBulletTime::GetInstance()->IsActive()) {
        CBulletTime::GetInstance()->Deactivate();
        m_gameCamera->SetFovInterpolation(CGameCamera::FOV, 100.0f);
    }

    if (CurrentWeaponShotgun()) {
        if (m_playerAnimationComponent->TorsoAnimFinished()) {
            if (m_unk_46D) {
                m_unk_46D = false;
            } else if (m_unk_490) {
                m_unk_490 = false;
                if (!CLevel::GetLevel()->m_weaponManager->GetLoadedAmmo())
                    CLevel::GetLevel()->m_weaponManager->RequestReloadWeapon();
            } else {
                m_unk_1D6 = false;
            }
        } else {
            CLevel::GetLevel()->m_weaponManager->GetLoadedAmmo();
            static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->GetClipSize();
        }
    }

    switch (m_unk_180) {
    case PLAYER_STATE_WALK: {
        UpdateMoveIntensity(glitch::core::vector2df(0.0f, 50.0f));
        m_playerAnimationComponent->StateAnimStop(300);
        m_playerAnimationComponent->StateAnimStart(17, 1.0f, 300);
        const glitch::core::vector3df velocity = m_unk_2A4;
        glitch::core::vector3df position = m_gameObject->GetPosition() + velocity * (float)time;
        m_gameObject->SetPosition(position);
        break;
    }
    case PLAYER_STATE_NORMAL: {
        if (m_gameCamera->GetCameraState() == 3) {
            UpdateFire();
            return;
        }

        const float MIN_PITCH = -45.0f;
        const float MAX_PITCH = 45.0f;
        float ratio = (glitch::core::clamp(GetAimPitch(), MIN_PITCH, MAX_PITCH) + 45.0f) / 90.0f;
        float aimHigh = ratio * 2.0f - 1.0f;
        float aimLow, aimMiddle;
        if (aimHigh > 0.0f) {
            aimMiddle = 1.0f - aimHigh;
            aimLow = 0.0f;
        } else {
            aimLow = ratio * -2.0f + 1.0f;
            aimMiddle = 1.0f - aimLow;
            aimHigh = 0.0f;
        }
        int blendTime;
        if (CBulletTime::GetInstance()->IsActive() && !m_playerAnimationComponent->IsReadyToShoot())
            blendTime = 250;
        else
            blendTime = 200;
        if (CBulletTime::GetInstance()->IsActive())
            RequestAiming(3000);

        int targetedBy = GetTargetedByCount();
        if (targetedBy) {
            if (!m_unk_408)
                SoundStateManager::GetInstance()->EnableActionState(true);
            m_unk_410 = 5000;
        } else if (m_unk_410 > 0) {
            m_unk_410 -= time;
            if (m_unk_410 < 0)
                SoundStateManager::GetInstance()->EnableActionState(false);
        }
        if (IsNoLongerTargeted(this, targetedBy))
            m_unk_40C = true;
        m_unk_408 = targetedBy;

        if (m_unk_40C && m_unk_25C <= 0) {
            m_unk_40C = false;
            PitchTo(0.0f, 80);
        }

        if (m_unk_13C != 0.0f) {
            float turn = m_unk_140 * time;
            if (m_unk_13C > 0.0f) {
                RotateAimYawOffset(turn);
                m_unk_13C -= turn;
                if (m_unk_13C < 0.0f) {
                    RotateAimYawOffset(m_unk_13C);
                    m_unk_13C = 0.0f;
                }
            } else {
                RotateAimYawOffset(-turn);
                m_unk_13C += turn;
                if (m_unk_13C > 0.0f) {
                    RotateAimYawOffset(m_unk_13C);
                    m_unk_13C = 0.0f;
                }
            }
        }

        bool autoRunning = m_autoRun && !ControlActive();
        if (ControlMovementActive() || m_isSprinting || autoRunning) {
            if (m_isSprinting)
                UpdateSprintAnim(1.0f);
            m_unk_474 = 0;
            if (!m_unk_46B && m_isSprinting) {
                m_gameCamera->SetFovInterpolation(CGameCamera::FOV * SLOW_FOV_FACTOR, 80.0f);
                CCameraShaker::GetInstance()->StartShaking(0x7fffffff, glitch::core::vector3df(0.0045f), glitch::core::vector3df(0.35f),
                                                           glitch::core::vector3df(0.0f), glitch::core::vector3df(0.0f));
                static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SetCrouching(false, true);
            }
            m_playerAnimationComponent->StateAnimStop(blendTime);
            if (m_unk_3B0) {
                m_playerAnimationComponent->StateAnimStart(17, 1.0f, 300);
            } else {
                if (m_unk_25C > 0) {
                    if (m_isSprinting) {
                        m_playerAnimationComponent->StateAnimStart(16, 1.0f, 300);
                    } else if (IsCrouching()) {
                        m_playerAnimationComponent->StateAnimStart(13, aimHigh, blendTime);
                        m_playerAnimationComponent->StateAnimStart(14, aimMiddle, blendTime);
                        m_playerAnimationComponent->StateAnimStart(15, aimLow, blendTime);
                    } else {
                        m_playerAnimationComponent->StateAnimStart(5, aimHigh, blendTime);
                        m_playerAnimationComponent->StateAnimStart(6, aimMiddle, blendTime);
                        m_playerAnimationComponent->StateAnimStart(7, aimLow, blendTime);
                    }
                } else if (m_isSprinting) {
                    m_playerAnimationComponent->StateAnimStart(16, 1.0f, 300);
                } else if (IsCrouching()) {
                    m_playerAnimationComponent->StateAnimStart(12, 1.0f, 300);
                } else {
                    m_playerAnimationComponent->StateAnimStart(4, 1.0f, 300);
                }
                if (ControlRunActive() || autoRunning)
                    UpdateRunAnim(1.0f);
                else
                    UpdateRunAnim(0.7f);
            }
        } else {
            m_playerAnimationComponent->StateAnimStop(blendTime);
            if (m_unk_25C > 0) {
                if (IsCrouching()) {
                    m_playerAnimationComponent->StateAnimStart(9, aimHigh, blendTime);
                    m_playerAnimationComponent->StateAnimStart(10, aimMiddle, blendTime);
                    m_playerAnimationComponent->StateAnimStart(11, aimLow, blendTime);
                } else {
                    m_playerAnimationComponent->StateAnimStart(1, aimHigh, blendTime);
                    m_playerAnimationComponent->StateAnimStart(2, aimMiddle, blendTime);
                    m_playerAnimationComponent->StateAnimStart(3, aimLow, blendTime);
                }
            } else if (IsCrouching()) {
                m_playerAnimationComponent->StateAnimStart(8, 1.0f, 300);
            } else {
                m_playerAnimationComponent->StateAnimStart(0, 1.0f, 300);
            }
        }

        m_unk_46B = ControlMovementActive() || m_isSprinting;
        bool sprinting = m_isSprinting;
        if (m_isSprinting != m_unk_46A) {
            if (CLevel::GetLevel()->m_weaponManager->GetWeaponAnimationGroup() > 1)
                m_playerAnimationComponent->TorsoAnimStart("mc_weapon_change", false, 1.0f, 300);
        }
        m_unk_46A = sprinting;

        if (m_unk_25C > 0 && CLevel::GetLevel()->m_weaponManager->m_unk_4C.m_unk_0)
            RequestAiming(3000);
        m_unk_254 -= time;
        m_unk_118 += time;
        ++m_unk_11C;
        UpdateAutoLeveling(time);
        UpdateVelocity(time);
        UpdateFire();
        if (m_unk_1E0) {
            if (!m_playerAnimationComponent->TorsoAnimRunning()) {
                StartReloadAnim();
                if (m_unk_474 > 0)
                    m_unk_474 = 1400;
            }
            m_unk_1E0 = false;
            if (MpManager::GetInstance()->IsMultiplayerGame()) {
                int local = MpManager::GetInstance()->m_unk_4;
                if (local != -1)
                    MpManager::GetInstance()->MP_AddReloadWeaponMessage(local);
            }
        }
        CheckJumpZones();
        break;
    }
    case PLAYER_STATE_COMMON_ANIM: {
        glitch::core::vector3df position = m_gameObject->GetPosition() + m_unk_2A4 * (float)time;
        if (m_unk_3B1)
            m_gameObject->SetPosition(position);
        else
            MoveTo(position);
        if (m_playerAnimationComponent->CommonAnimFinished())
            SetState(PLAYER_STATE_NORMAL);
        break;
    }
    case PLAYER_STATE_SPECIAL_JUMP: {
        if (m_unk_464 == 3 && m_unk_460 != JUMP_PHASE_LAND)
            m_unk_2A4.Y = 0.0f;
        glitch::core::vector3df position = m_gameObject->GetPosition() + m_unk_2A4 * (float)time;
        m_gameObject->SetPosition(position);

        bool enemiesDead = true;
        for (std::vector<CGameObject *>::iterator it = m_gameObject->m_unk_CC->m_unk_54.begin(); it != m_gameObject->m_unk_CC->m_unk_54.end(); ++it) {
            if ((*it)->GetComponent(45) && !(*it)->IsDead())
                enemiesDead = false;
        }
        if (enemiesDead)
            m_playerAnimationComponent->StateAnimSetSpeed(21, 1.0f);

        switch (m_unk_460) {
        case JUMP_PHASE_START:
            m_sceneNode->setVisible(false);
            m_unk_1D7 = false;
            m_playerAnimationComponent->StateAnimStop(200);
            m_playerAnimationComponent->SetFreeLookJumpAnimations(SPECIAL_JUMPS_ANIMS[m_unk_464][0], SPECIAL_JUMPS_ANIMS[m_unk_464][1],
                                                                  SPECIAL_JUMPS_ANIMS[m_unk_464][2], SPECIAL_JUMPS_ANIMS[m_unk_464][3],
                                                                  SPECIAL_JUMPS_ANIMS[m_unk_464][4]);
            m_playerAnimationComponent->CommonAnimStart(SPECIAL_JUMPS_ANIMS[m_unk_464][5], false, 1.0f, 200);
            FlashManager::GetInstance()->SetButtonVisible(12, false);
            m_playerAnimationComponent->SetCommonAnimMotionParam(7);
            m_unk_460 = JUMP_PHASE_BEGIN;
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowCrosshair(false);
            break;
        case JUMP_PHASE_BEGIN:
            if (m_playerAnimationComponent->CommonAnimFinished()) {
                EnablePlayerRotate(true);
                SetSprinting(false, false);
                m_playerAnimationComponent->StateAnimStart(21, 1.0f, 200);
                if (m_unk_468)
                    CBulletTime::GetInstance()->Activate(false);
                m_unk_460 = JUMP_PHASE_FLY;
                static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowCrosshair(true);
            }
            break;
        case JUMP_PHASE_FLY:
            UpdateFire();
            UpdateFreeLookIntensity(SPECIAL_JUMPS_ANGLES[m_unk_464].m_minPitch, SPECIAL_JUMPS_ANGLES[m_unk_464].m_maxPitch,
                                    SPECIAL_JUMPS_ANGLES[m_unk_464].m_minYaw, SPECIAL_JUMPS_ANGLES[m_unk_464].m_maxYaw, m_aimPitch, m_aimYawOffset);
            if (m_unk_468 && !enemiesDead)
                m_playerAnimationComponent->StateAnimSetSpeed(21, SPECIAL_JUMPS_SLOW_FACTOR[m_unk_464]);
            else
                m_playerAnimationComponent->StateAnimSetSpeed(21, 1.0f);
            if (m_playerAnimationComponent->StateAnimFinished()) {
                m_unk_1D7 = true;
                m_unk_1DC = m_aimYawOffset / -200.0f;
                EnablePlayerRotate(true);
                m_playerAnimationComponent->CommonAnimStart(SPECIAL_JUMPS_ANIMS[m_unk_464][6], false, 1.0f, 200);
                if (m_unk_468)
                    CBulletTime::GetInstance()->Deactivate();
                m_unk_460 = JUMP_PHASE_LAND;
            }
            break;
        case JUMP_PHASE_LAND:
            if (m_unk_1D7) {
                float oldOffset = m_aimYawOffset;
                RotateAimYawOffset(m_unk_1DC * time);
                if ((oldOffset > 0.0f) != (m_aimYawOffset > 0.0f)) {
                    m_unk_1D7 = false;
                    m_aimYawOffset = 0.0f;
                }
            }
            if (m_playerAnimationComponent->CommonAnimFinished()) {
                m_aimYawOffset = 0.0f;
                m_unk_1D7 = false;
                EnablePlayerRotate(true);
                m_sceneNode->setVisible(true);
                FlashManager::GetInstance()->SetButtonVisible(12, true);
                SetState(PLAYER_STATE_NORMAL);
            }
            break;
        }
        break;
    }
    case PLAYER_STATE_HEAD_BUTT:
        if (m_playerAnimationComponent->CommonAnimFinished())
            SetState(PLAYER_STATE_NORMAL);
        break;
    case PLAYER_STATE_JUMP_OVER: {
        glitch::core::vector3df position = m_gameObject->GetPosition() + m_unk_2A4 * (float)time;
        m_gameObject->SetPosition(position);
        if (m_playerAnimationComponent->CommonAnimFinished())
            SetState(PLAYER_STATE_NORMAL);
        break;
    }
    case PLAYER_STATE_MINIGAME: {
        glitch::core::vector3df step = m_unk_2A4 * (float)time;
        glitch::core::vector3df position = m_gameObject->GetPosition() + step;
        if (!m_unk_4A0) {
            glitch::scene::ISceneNode *node = m_playerAnimationComponent->m_unk_178;
            if (node) {
                glitch::core::vector3df nodePosition = node->getAbsolutePosition();
                ECollisionTypes type;
                glitch::core::vector3df hit;
                glitch::core::triangle3df triangle;
                if (CLevel::GetLevel()->RayCollision(nodePosition - step, nodePosition - m_gameObject->m_unk_A8 * 35.0f, hit, triangle, type, false, false)) {
                    position -= step;
                    m_unk_4A0 = true;
                }
            }
            m_gameObject->SetPosition(position);
        }
        CMinigameControls::GetInstance()->updateTime(time);
        break;
    }
    case PLAYER_STATE_ROLL:
        RequestAiming(3000);
        if (m_playerAnimationComponent->StateAnimFinished()) {
            m_unk_1D5 = false;
            m_playerAnimationComponent->SetJumpShootRollTransitionDuration(50);
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowCrosshair(true);
            SetState(PLAYER_STATE_NORMAL);
            if (CBulletTime::GetInstance()->IsActive()) {
                CBulletTime::GetInstance()->Deactivate();
                m_gameCamera->SetFovInterpolation(CGameCamera::FOV, 300.0f);
            }
        } else {
            glitch::core::vector3df position = m_gameObject->GetPosition() + m_unk_2A4 * (float)time;
            MoveTo(position);
            UpdateFire();
            if (m_unk_1D5)
                RotateAimYawOffset(-m_unk_58);
            if (m_unk_1E0) {
                StartReloadAnim();
                m_unk_1E0 = false;
                if (MpManager::GetInstance()->IsMultiplayerGame()) {
                    int local = MpManager::GetInstance()->m_unk_4;
                    if (local != -1)
                        MpManager::GetInstance()->MP_AddReloadWeaponMessage(local);
                }
            }
            if (m_unk_1D6 && m_playerAnimationComponent->TorsoAnimFinished()) {
                m_unk_1D6 = false;
                if (!CurrentWeaponShotgun())
                    CLevel::GetLevel()->m_weaponManager->ReloadCurrentWeapon(0);
            }
        }
        break;
    case PLAYER_STATE_FALL: {
        m_unk_1D4 = true;
        if (m_gameObject->GetPosition().Z > m_unk_2F8)
            m_unk_2F8 = m_gameObject->GetPosition().Z;

        glitch::core::vector3df velocity = m_unk_2B0;
        if (m_unk_2E4.X != 0.0f || m_unk_2E4.Y != 0.0f || m_unk_2E4.Z != 0.0f) {
            velocity += m_unk_2E4;
            m_unk_2E4 *= m_componentPlayerComponent->m_unk_24;
            if (IsNearZero(m_unk_2E4.X, 0.01f))
                m_unk_2E4.X = 0.0f;
            if (IsNearZero(m_unk_2E4.Y, 0.01f))
                m_unk_2E4.Y = 0.0f;
            if (IsNearZero(m_unk_2E4.Z, 0.01f))
                m_unk_2E4.Z = 0.0f;
        }

        glitch::core::vector3df oldPosition;
        oldPosition = m_gameObject->GetPosition();
        glitch::core::vector3df position = m_gameObject->GetPosition() + velocity * (float)time;
        if (velocity.Z > 0.0f) {
            MoveTo(position);
            if (oldPosition.Z + 0.01f > m_gameObject->GetPosition().Z)
                m_unk_2B0.Z = 0.0f;
            m_unk_2B0 += m_unk_2D8 * (float)time;
        } else if (!MoveTo(position)) {
            SetState(PLAYER_STATE_NORMAL);
            if (m_componentPlayerComponent->m_unk_28 < m_unk_2F8 - m_gameObject->GetPosition().Z) {
                float meters = (m_unk_2F8 - m_gameObject->GetPosition().Z) / 100.0f;
                float damagePerMeter = m_componentPlayerComponent->m_unk_30;
                if (!MpManager::GetInstance()->IsMultiplayerGame()) {
                    float amount = meters * meters * damagePerMeter;
                    if (amount > 5.0f) {
                        CDamage damage(amount);
                        m_gameObject->ReceiveDamage(damage);
                    }
                }
            }
            m_unk_2F8 = -FLT_MAX;
        } else {
            m_unk_2B0 += m_unk_2D8 * (float)time;
        }
        break;
    }
    }

    CheckInteract(m_unk_180 == PLAYER_STATE_NORMAL);
    UpdateHeartbeat(time);

    if (MpManager::GetInstance()->IsMultiplayerGame()) {
        const unsigned int MAX_POSITIONS = 64;

        PlayerPosition position(glitch::core::vector3df(m_gameObject->GetPosition()), S_GetTime() - MpManager::GetInstance()->m_unk_4C);
        MpManager::GetInstance()->m_unk_4510[m_unk_170]->m_unk_5C.push_back(position);
        while (MpManager::GetInstance()->m_unk_4510[m_unk_170]->m_unk_5C.size() >= MAX_POSITIONS) {
            std::vector<PlayerPosition> &positions = MpManager::GetInstance()->m_unk_4510[m_unk_170]->m_unk_5C;
            positions.erase(positions.begin());
        }
    }

    m_wayPointObject->m_zone = m_gameObject->m_unk_CC;
    glitch::core::vector3df wayPosition = m_gameObject->GetPosition();
    m_wayPointObject->m_unk_C = wayPosition;

    if (MpManager::GetInstance()->IsMultiplayerGame()) {
        int flags = ControlMovementActive();
        flags |= (m_isSprinting ? 2 : 0);
        flags |= (IsCrouching() ? 4 : 0);
        flags |= ((m_unk_180 == PLAYER_STATE_ROLL) << 3);
        flags |= (m_unk_25C > 0 ? 0x10 : 0);
        flags |= (m_playerAnimationComponent->ShootAnimRunning() ? 0x20 : 0);
        flags |= (CLevel::GetLevel()->m_weaponManager->GetLoadedAmmo() == 0 ? 0x40 : 0);
        MpManager::GetInstance()->m_unk_4510[m_unk_170]->m_unk_94 = flags;

        if (IsCrouching())
            m_gameObject->m_targetableComponent->ReinitCollisionBodies(1, 361.0f);
        else if (m_unk_180 == PLAYER_STATE_ROLL)
            m_gameObject->m_targetableComponent->ReinitCollisionBodies(2, 361.0f);
        else
            m_gameObject->m_targetableComponent->ReinitCollisionBodies(0, 361.0f);
    }
}

void PlayerComponent::SpawnPlayer()
{
    int id;
    if (MpManager::GetInstance()->IsMultiplayerGame()) {
        id = m_unk_1D0;
        CLevel::GetLevel()->m_weaponManager->InitMPWeapons(false, true);
        MpManager::GetInstance()->MP_UpdatePlayerActiveSkill();
    } else {
        id = CLevel::GetLevel()->m_unk_84;
    }

    CSpawnPointObject *spawnPoint = CLevel::GetLevel()->FindSpawnPointInRooms(id);
    if (spawnPoint) {
        m_gameObject->SetPosition(spawnPoint->m_unk_58);
        m_gameObject->SetRotation(spawnPoint->m_unk_64);
        m_gameObject->SetZone(spawnPoint->m_unk_CC);
        CZonesManager::GetInstance()->TeleportInZone(spawnPoint->m_unk_CC);
        CLevel::GetLevel()->RunSpawnScript(id);
        m_unk_244 = 3000;
    } else if (!m_gameObject->m_unk_CC) {
        printf("assert %s failed(%d) %s\n", "m_pObject->GetZone()", 0xb2e, PLAYER_COMPONENT_PATH);
    }
    m_gameCamera->ResetInterpolation();
}

void PlayerComponent::UpdateSprintAnim(float speed)
{
    float factor = CLevel::GetLevel()->m_weaponManager->GetPlayerRunSpeedFactor() * speed;
    if (CGameSettings::GetInstance()->m_unk_14)
        factor *= 5.0f;
    if (MpManager::GetInstance()->IsMultiplayerGame())
        factor *= MpManager::GetInstance()->m_unk_4510[MpManager::GetInstance()->m_unk_4]->GetSprintAnimFactor();
    m_playerAnimationComponent->StateAnimSetSpeed(16, factor);
}

void PlayerComponent::Respawn()
{
    ResetComponent();
    Init();
    if (MpManager::GetInstance()->IsMultiplayerGame()) {
        m_gameObject->Enable(true);
        MpManager::GetInstance()->m_unk_4510[m_unk_170]->m_unk_1C = false;
    }
    float maxHealth = m_gameObject->m_healthComponent->GetMaxHealth();
    m_gameObject->m_healthComponent->m_unk_14 = maxHealth;
    m_gameObject->m_targetableComponent->ReInit();
    if (MpManager::GetInstance()->IsMultiplayerGame())
        m_gameObject->m_targetableComponent->ReinitCollisionBodies(0, 361.0f);

    CZone *zone = m_gameObject->m_unk_CC;
    CZonesManager *zones = CLevel::GetLevel()->GetZonesManager();
    zones->m_unk_0 = zone;
    zones->m_unk_10 = false;
    m_unk_174 = 0;
    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SetCrouching(false, true);
    m_playerAnimationComponent->StateAnimStop(0);
    m_playerAnimationComponent->StateAnimStart(0, 1.0f, 0);
    m_playerAnimationComponent->Update(0);
    MpManager::GetInstance();
}

void PlayerComponent::CheckJumpZones()
{
    const int JUMP_ZONE_ID = 20004;

    CZone *zone = m_gameObject->m_unk_CC;
    for (std::vector<CGameObject *>::iterator it = zone->m_unk_54.begin(); it != zone->m_unk_54.end(); it = it + 1) {
        if ((*it)->m_unk_7C == JUMP_ZONE_ID) {
            CJumpZoneComponent *jumpZone = static_cast<CJumpZoneComponent *>((*it)->GetComponent(60));
            glitch::core::vector3df direction;
            bool sprinting = m_isSprinting;
            if (jumpZone->CheckTarget(m_gameObject, m_unk_2A4 * 1000.0f, direction, sprinting)) {
                m_unk_1C0 = direction;
                m_unk_1CC = sprinting;
                SetState(PLAYER_STATE_JUMP_OVER);
                if (jumpZone->CheckCinematicCamera())
                    m_gameCamera->StartDeathCamera(m_gameObject);
                break;
            }
        }
    }
}

PlayerComponent::PlayerComponent(CGameObject *gameObject)
        : IComponent(gameObject), CPlayerControl(gameObject), m_unk_170(0), m_unk_17C(true), m_unk_1D5(false), m_unk_1D6(false), m_unk_1D7(false),
      m_unk_1D8(false), m_unk_1DC(0.0f), m_unk_1E0(false), m_unk_1E4(0.0f), m_unk_1E8(0), m_unk_278(1.0f, 1.0f, 1.0f), m_unk_380(0), m_unk_384(0),
      m_unk_388(0), m_unk_38C(0), m_unk_390(0), m_unk_394(0), m_unk_398(0), m_unk_39C(0), m_unk_3A0(0), m_unk_3A4(0.0f), m_sceneNode(0),
      m_wayPointObject(new CWayPointObject(0)), m_unk_3B0(false), m_unk_3B1(false), m_autoRun(false), m_unk_3B3(false), m_unk_3E4(0),
      m_unk_3E8(false), m_unk_408(0), m_unk_40C(false), m_unk_40D(true), m_unk_410(0), m_unk_414(false), m_unk_415(false), m_unk_416(false),
      m_unk_424(0.0f), m_unk_428(0.0f), m_unk_42C(0.0f), m_unk_430(0.0f), m_unk_434(0.0f), m_unk_438(0.0f), m_unk_43C(0.0f), m_unk_440(0.0f),
      m_unk_444(0.0f), m_unk_448(0.0f), m_unk_44C(0.0f), m_unk_450(0.0f), m_unk_454(0.0f), m_unk_458(0.0f), m_unk_45C(1.0f), m_unk_460(0),
      m_unk_464(0), m_unk_468(true), m_isSprinting(false), m_unk_46A(false), m_unk_46B(false), m_unk_46C(true), m_unk_46D(false), m_unk_470(0),
      m_unk_474(0), m_unk_478(0), m_unk_47C(false), m_unk_480(0), m_unk_484(-1), m_unk_488(false), m_unk_48C(0), m_unk_490(false), m_unk_4A4(750),
      m_unk_4A8(750)
{
    m_gameCamera = 0;
    m_gameObject->m_healthComponent->m_unk_38.AddComponent(this);
    m_gameObject->m_healthComponent->m_unk_A0.AddComponent(this);
    m_gameObject->m_componentListenerArray.AddComponent(this);
    ResetComponent();
    m_playerBaseComponent = static_cast<CPlayerBaseComponent *>(m_gameObject->GetComponent(29));
    m_playerAnimationComponent = static_cast<PlayerAnimationComponent *>(m_gameObject->GetComponent(32));
}

void PlayerComponent::ResetComponent()
{
    SetState(PLAYER_STATE_FALL);
    m_unk_2F0 = 0.0f;
    m_unk_2F4 = 0.0f;
    m_unk_414 = false;
    m_isSprinting = false;
    m_unk_1D5 = false;
    m_unk_4A0 = false;
    m_unk_1FC = 45.0f;
    m_unk_200 = cosf(m_unk_1FC * glitch::core::DEGTORAD);
    ResetControls();
    if (!CLevel::GetLevel()->m_unk_70 && FlashManager::GetInstance()->GetHud()) {
        CLevel::GetLevel()->ShowInteractButton(false, 0);
        CLevel::GetLevel()->ShowInteractButton(false, 1);
        FlashManager::GetInstance()->SetButtonVisible(10, false);
        FlashManager::GetInstance()->SetButtonVisible(11, false);
        FlashManager::GetInstance()->SetButtonVisible(6, false);
        CMinigameControls::GetInstance()->reset();
    }
    m_unk_1B4 = 0;
    m_unk_1B8 = 0;
    m_unk_1BC = 0;
    m_unk_1EC = 0;
    m_unk_23C = 0;
    m_unk_240 = 0;
    m_unk_244 = 0;
    m_unk_248 = 0;
    m_unk_24C = 0;
    m_unk_250 = 0;
    m_unk_258 = 0;
    m_unk_25C = 0;
    m_unk_1E0 = false;
    m_unk_1D6 = false;
    m_unk_416 = false;
    m_unk_1F0.set(0.0f, 0.0f, 1.0f);
    if (m_gameCamera) {
        m_gameCamera->ActivateFromCurrentCamera();
        m_gameCamera->SwitchToPlayerCamera();
    }
    m_unk_2A4.set(0.0f, 0.0f, 0.0f);
    m_unk_2B0.set(0.0f, 0.0f, 0.0f);
    m_unk_2E4.set(0.0f, 0.0f, 0.0f);
    m_unk_2F8 = -FLT_MAX;
    m_unk_2FC = 0;
    m_unk_1A8.set(0.0f, 0.0f, 0.0f);
    m_unk_174 = 0;
    m_unk_380 = 0;
    m_unk_384 = 0;
    m_unk_388 = 0;
    m_unk_38C = 0;
    m_unk_390 = 0;
    m_unk_394 = 0;
    m_unk_398 = 0;
    m_unk_39C = 0;
    m_unk_3A0 = 0;
    m_unk_3A4 = 0;
    m_isSprinting = false;
    m_unk_46B = false;
    m_unk_46A = false;
    m_autoRun = false;
    m_unk_3B3 = false;
    m_unk_3E8 = false;
    m_aimYawOffset = 0.0f;
    m_aimPitch = 0.0f;
    m_unk_3F0.clear();
    m_unk_408 = 0;
    if (FlashManager::GetInstance() && FlashManager::GetInstance()->GetHud())
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ClearRadarTargets();
    CBulletTime::GetInstance()->Reset();
    m_unk_415 = false;
}

void PlayerComponent::UpdateVelocity(int time)
{
    glitch::core::vector3df velocity = m_unk_2A4;
    if (m_unk_2E4.X != 0.0f || m_unk_2E4.Y != 0.0f || m_unk_2E4.Z != 0.0f) {
        velocity += m_unk_2E4;
        m_unk_2E4 *= m_componentPlayerComponent->m_unk_24;
        if (IsNearZero(m_unk_2E4.X, 0.01f))
            m_unk_2E4.X = 0.0f;
        if (IsNearZero(m_unk_2E4.Y, 0.01f))
            m_unk_2E4.Y = 0.0f;
        if (IsNearZero(m_unk_2E4.Z, 0.01f))
            m_unk_2E4.Z = 0.0f;
    }

    const int isMoving = velocity.X != 0.0f || velocity.Y != 0.0f || velocity.Z != 0.0f;
    if (isMoving) {
        m_unk_1D4 = true;
        glitch::core::vector3df position = m_gameObject->GetPosition() + velocity * (float)time;
        if (MoveTo(position)) {
            m_unk_2B0 = m_unk_2A4;
            SetState(PLAYER_STATE_FALL);
        }
    } else {
        float height = m_gameObject->GetHeight();
        glitch::core::vector3df size(m_gameObject->GetRadius(), m_gameObject->GetRadius(), height * 0.5f);
        bool falling = false;
        glitch::core::vector3df target = m_gameObject->GetPosition();
        target.Z -= 20.0f;
        glitch::core::vector3df position;
        CLevel::GetLevel()->m_collisionManager->CollideEllipsoidWithWorld(glitch::core::vector3df(m_gameObject->GetPosition()), target, size, position,
                                                                          m_unk_1F0, falling, true, true, false);
        if (falling) {
            m_unk_1F0.set(0.0f, 0.0f, 1.0f);
            m_unk_2B0 = m_unk_2A4;
            SetState(PLAYER_STATE_FALL);
        } else if (m_unk_1F0.Z < m_unk_200) {
            m_gameObject->SetPosition(position);
        } else {
            m_gameObject->ResetOldPosition();
        }
    }
}

static inline bool IsDamageBlocked(const PlayerComponent *p)
{
    return p->m_unk_244 > 0 || p->m_unk_3E8 || p->m_unk_180 == PLAYER_STATE_CINEMATIC;
}

void PlayerComponent::ReceiveDamage(const CDamage &damage)
{
    CGameObject *attacker = damage.m_gameObject;
    if (m_gameObject->IsDead()) {
        CLevel::GetLevel()->StopCurrentMessage();
        PlayDeathSound();
        if (attacker && attacker->m_unk_F0 && attacker->m_unk_F0->m_weaponComponent->m_componentWeapon->m_unk_4 == 5)
            m_gameCamera->StartDeathCamera(attacker);
        SetState(PLAYER_STATE_DEAD);
        return;
    }

    if (CLevel::GetLevel()->m_unk_71)
        m_gameCamera->StartShakeEffect(250, 0.08f, 0.15f);
    else
        m_gameCamera->StartShakeEffect(250, 0.33f, 0.75f);

    if (IsDamageBlocked(this))
        return;

    if (m_gameCamera->IsActiveCamera())
        m_playerBaseComponent->ReceiveDamage(damage);
    if (m_gameObject->IsDead()) {
        m_gameCamera->PlayCameraAnimation(glitch::os::Randomizer::rand() % 2 + 4, false);
        CCameraShaker::GetInstance()->StartShaking(600, glitch::core::vector3df(0.00225f), glitch::core::vector3df(1.05f),
                                                   glitch::core::vector3df(0.0f), glitch::core::vector3df(0.0f));
        PlayDeathSound();
    }
    if (m_unk_180 != PLAYER_STATE_MINIGAME && !m_gameObject->IsDead() && !m_playerAnimationComponent->HurtAnimRunning()) {
        int group = CLevel::GetLevel()->m_weaponManager->GetWeaponAnimationGroup();
        m_playerAnimationComponent->HurtAnimStart(HURT_ANIM_NAMES[random(2) + group * 2], false, 1.0f, 1.0f);
        PlayHurtSound();
    }
}

void PlayerComponent::MeleeAttack()
{
    if (m_unk_1B8 && m_unk_180 != PLAYER_STATE_HEAD_BUTT)
        SetState(PLAYER_STATE_HEAD_BUTT);
}

void PlayerComponent::SaveLoad(CMemoryStream *stream)
{
    int spawnPoint;
    stream->Read(spawnPoint);
    stream->Read(m_autoRun);
    stream->Read(m_unk_3B3);
    stream->Read(m_unk_484);
    const int savedSpawnPoint = spawnPoint;
    CLevel::GetLevel()->m_unk_84 = savedSpawnPoint;

    CGameObject *objective = CLevel::GetLevel()->FindObject(m_unk_484);
    if (objective) {
        CPlayerObjectiveComponent *component = static_cast<CPlayerObjectiveComponent *>(objective->GetComponent(8));
        if (!component)
            printf("assert %s failed(%d) %s\n", "objComp", 0xbc4, PLAYER_COMPONENT_PATH);
        component->SetAsCurrentObjective();
    }

    SpawnPlayer();
    SetState(PLAYER_STATE_NORMAL);
    CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(true);
    RestoreOldWeapon();
    ResetControls();
    EnablePlayerControl(true);
    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SetCrouching(false, true);
    m_isSprinting = false;
    m_gameCamera->SetFovInterpolation(CGameCamera::FOV, 9999.0f);
    CCameraShaker::GetInstance()->Reset();
}

void PlayerComponent::StartCinematic(const glitch::core::vector3df &direction, float speed)
{
    if (m_unk_3E8)
        return;
    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SetCrouching(false, true);
    if (CBulletTime::GetInstance()->IsActive())
        CBulletTime::GetInstance()->Deactivate();
    m_unk_188 = m_unk_180;
    m_unk_3E8 = true;
    SetState(PLAYER_STATE_CINEMATIC);
    ResetControls();
    m_gameCamera->SetDirectionToReach(m_gameObject->m_unk_A8, direction, speed, false);
}

void PlayerComponent::EndCinematic()
{
    m_unk_3E8 = false;
    SetState(PLAYER_STATE_NORMAL);
    if (CLevel::GetLevel()->GetPlayer()->m_playerAnimationComponent->m_unk_1A0 != 7)
        CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(true);
    RestoreOldWeapon();
    ResetControls();
    EnablePlayerControl(true);
    m_aimYawOffset = 0.0f;
}

void PlayerComponent::ForceAnimWalk(bool enable)
{
    SetState(enable ? PLAYER_STATE_WALK : PLAYER_STATE_NORMAL);
}

void PlayerComponent::EnableMinigame(bool enable)
{
    if (enable)
        SetState(PLAYER_STATE_MINIGAME);
    else if (m_unk_180 != PLAYER_STATE_ROLL)
        SetState(PLAYER_STATE_NORMAL);
}

void PlayerComponent::SetState(int state)
{
    m_unk_184 = m_unk_180;
    m_unk_180 = state;

    switch (m_unk_184) {
    case PLAYER_STATE_NORMAL:
        m_unk_1D6 = false;
        break;
    case PLAYER_STATE_HEAD_BUTT:
        m_unk_1BC = 0;
        EnablePlayerRotate(true);
        FlashManager::GetInstance()->SetVisible("hurtanim1", false, false);
        FlashManager::GetInstance()->SetVisible("hurtanim2", false, false);
        FlashManager::GetInstance()->SetVisible("hurtanim3", false, false);
        break;
    case PLAYER_STATE_JUMP_OVER:
        EnablePlayerRotate(true);
        break;
    case PLAYER_STATE_MINIGAME:
        m_unk_4A0 = false;
        CLevel::GetLevel()->ShowAllControls(true);
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowCrosshair(true);
        if (CMinigameControls::GetInstance()->started())
            CMinigameControls::GetInstance()->reset();
        FlashManager::GetInstance()->SetButtonVisible(6, false);
        break;
    case PLAYER_STATE_ROLL:
        m_gameCamera->SetFovInterpolation(CGameCamera::FOV, 170.0f);
        FlashManager::GetInstance()->SetButtonVisible(13, true);
        if (m_unk_488)
            FlashManager::GetInstance()->SetButtonVisible(15, true);
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->UpdateSniperAndJumpButtonsMP();
        break;
    case PLAYER_STATE_SPECIAL_JUMP:
        m_playerAnimationComponent->StateAnimStop(400);
    case PLAYER_STATE_CINEMATIC:
        m_unk_2F8 = -FLT_MAX;
        break;
    }

    switch (m_unk_180) {
    case PLAYER_STATE_CINEMATIC:
        ResetControls();
        ForceReleaseButtons();
        m_unk_2B0 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
        m_unk_2A4 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
        break;
    case PLAYER_STATE_HEAD_BUTT: {
        m_unk_1BC = m_unk_1B8;
        CDamage damage(2.0f);
        damage.m_gameObject = m_gameObject;
        damage.m_unk_2D = true;
        damage.m_unk_4 = 6;
        if (m_unk_1B8->GetHealth() < 2.0f)
            m_unk_1B8->m_unk_F0->m_unk_C8 = true;
        m_unk_1B8->ReceiveDamage(damage);
        RotateTo(m_unk_1B8->m_unk_58, 135);
        EnablePlayerRotate(false);
        m_playerAnimationComponent->SetCommonAnimMotionParam(3);
        VoxSoundManager::GetInstance()->Play("sfx_mc_headbutt_hit", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        m_playerAnimationComponent->CommonAnimStart("mc_head_butt", false, 1.0f, 300);
        break;
    }
    case PLAYER_STATE_JUMP_OVER: {
        RotateTo(m_gameObject->GetPosition() + m_unk_1C0, 300);
        const char *name = m_unk_1CC ? "mc_jump_over_fence_sprint" : "mc_jump_over_fence_standing";
        EnablePlayerRotate(false);
        m_playerAnimationComponent->SetCommonAnimMotionParam(3);
        m_playerAnimationComponent->CommonAnimStart(name, false, 1.0f, 100);
        break;
    }
    case PLAYER_STATE_MINIGAME:
        CLevel::GetLevel()->ShowAllControls(false);
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowCrosshair(false);
        ForceReleaseButtons();
        m_playerAnimationComponent->StateAnimStop(0);
        m_playerAnimationComponent->StateAnimStart(0, 1.0f, 0);
        FlashManager::GetInstance()->SetButtonVisible(6, true);
        break;
    case PLAYER_STATE_ROLL:
        SetSprinting(false, false);
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ReleaseSprintButton();
        m_unk_494 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
        m_playerBaseComponent->PlayJumpStartSound();
        m_playerAnimationComponent->StateAnimStop(400);
        m_playerAnimationComponent->StateAnimStart(18, 1.0f, 400);
        if (CBulletTime::GetInstance()->IsActive())
            m_playerAnimationComponent->StateAnimSetSpeed(18, 0.5f);
        else
            m_playerAnimationComponent->StateAnimSetSpeed(18, 1.0f);
        UpdateRollIntensity(glitch::core::vector2df(m_unk_14, m_unk_18));
        if (MpManager::GetInstance()->IsMultiplayerGame()) {
            glitch::core::vector2df direction(m_unk_30.X, m_unk_30.Y);
            MpManager::GetInstance()->MP_AddStartJumpMessage(direction, MpManager::GetInstance()->m_unk_4);
        }
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SetCrouching(false, true);
        FlashManager::GetInstance()->SetButtonVisible(13, false);
        m_unk_488 = FlashManager::GetInstance()->IsButtonVisible(15);
        FlashManager::GetInstance()->SetButtonVisible(15, false);
        m_unk_1D5 = false;
        m_unk_46A = false;
        m_unk_474 = 0;
        break;
    case PLAYER_STATE_COMMON_ANIM:
        ForceReleaseButtons();
        CLevel::GetLevel()->m_weaponManager->StopShooting(false);
        if (m_unk_3B1)
            m_playerAnimationComponent->SetCommonAnimMotionParam(7);
        else
            m_playerAnimationComponent->SetCommonAnimMotionParam(3);
        m_playerAnimationComponent->CommonAnimStart(m_unk_300, false, 1.0f, 300);
        break;
    case PLAYER_STATE_SPECIAL_JUMP:
        m_unk_460 = JUMP_PHASE_START;
        EnablePlayerRotate(false);
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SetCrouching(false, true);
        break;
    case PLAYER_STATE_DEAD:
        if (m_unk_184 != PLAYER_STATE_MINIGAME || CLevel::GetLevel()->m_unk_6C == "nc_mission_01.lvc") {
            if (m_unk_184 == PLAYER_STATE_SPECIAL_JUMP) {
                CLevel::GetLevel()->GetPlayerComponent()->m_controlEnabled[CONTROL_LEFT] = true;
                CLevel::GetLevel()->GetPlayerComponent()->m_controlEnabled[CONTROL_RIGHT] = true;
                CLevel::GetLevel()->GetPlayerComponent()->m_controlEnabled[CONTROL_FORWARD] = true;
                CLevel::GetLevel()->GetPlayerComponent()->m_controlEnabled[CONTROL_BACKWARD] = true;
                CLevel::GetLevel()->GetPlayerComponent()->m_controlEnabled[CONTROL_ROLL] = true;
                CLevel::GetLevel()->GetPlayerComponent()->m_controlEnabled[CONTROL_CROUCH] = true;
                CLevel::GetLevel()->GetPlayerComponent()->m_controlEnabled[CONTROL_SPRINT] = true;
            }
            CBulletTime::GetInstance()->Deactivate();
            VoxSoundManager::GetInstance()->StopMusic(0.0f);
            CLevel::GetLevel()->m_weaponManager->StopShooting(true);
            CCameraShaker::GetInstance()->Reset();
            m_playerAnimationComponent->SetCommonAnimMotionParam(3);
            m_playerAnimationComponent->CommonAnimStart("mc_death_front", false, 1.0f, 300);
        }
        break;
    }
}

void PlayerComponent::OnEvent(int event, const void *data)
{
    switch (event) {
    case 10:
        ReceiveDamage(*static_cast<const CDamage *>(data));
        break;
    case 7:
        ReceiveDamage(*static_cast<const CDamage *>(data));
        if (MpManager::GetInstance()->IsMultiplayerGame() && MpManager::GetInstance()->IsTeamGame()) {
            CHealthComponent *health = m_gameObject->m_healthComponent;
            if (health->m_unk_14 < health->GetMaxHealth() * 0.5f) {
                const int voiceIndex = m_unk_480;
                int voice = CLevel::GetLevel()->m_unk_E0[voiceIndex];
                int sound = EnemySoundsManager::GetInstance()->GetRandomHelpSoundIndex(voice);
                MpManager::GetInstance()->MP_ClientSendHelpTauntMessage(m_unk_170, voice, sound);
            }
        }
        break;
    case 2:
        m_unk_298 = *static_cast<const glitch::core::vector3df *>(data);
        break;
    case 5: {
        const char *name = *static_cast<const char *const *>(data);
        if (strcmp(name, "JUMP_SLOW_START") == 0) {
            if (m_unk_180 == PLAYER_STATE_ROLL) {
                CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(true);
                if (CBulletTime::GetInstance()->IsActive())
                    m_playerAnimationComponent->StateAnimSetSpeed(18, 0.33f);
                else
                    m_playerAnimationComponent->StateAnimSetSpeed(18, 1.0f);
            }
        } else if (strcmp(name, "JUMP_ROLL_START") == 0) {
            if (m_unk_180 == PLAYER_STATE_ROLL) {
                CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(true);
                CBulletTime::GetInstance()->Deactivate();
                m_gameCamera->SetFovInterpolation(CGameCamera::FOV, 300.0f);
                m_playerAnimationComponent->StateAnimSetSpeed(18, 2.0f);
                if (!m_unk_1D5) {
                    m_unk_1D5 = true;
                    m_playerAnimationComponent->SetJumpShootRollTransitionDuration(300);
                    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowCrosshair(false);

                    float angle = NormalizeAngle(m_unk_294 - m_gameObject->m_unk_64.Z);
                    glitch::core::vector2df direction(0.0f, 1.0f);
                    float quarter = floorf((angle + 45.0f) / 90.0f) * 90.0f;
                    m_unk_1E4 = NormalizeAngle(angle - quarter);
                    m_unk_128 = m_unk_1E4;
                    direction.rotateBy(quarter);
                    UpdateRollIntensity(direction);
                    m_unk_124 = 300;
                    m_unk_120 = 300;
                }
            }
        } else if (strcmp(name, "JUMP_ROLL_STAND_UP") == 0) {
            if (m_unk_180 == PLAYER_STATE_ROLL) {
                m_unk_128 = -m_unk_1E4;
                m_unk_124 = 300;
                m_unk_120 = 300;
                m_unk_4A4 = 0;
            }
        } else if (strcmp(name, "HEAD_BUTT_HIT") == 0) {
            m_gameCamera->StartShakeEffect(250, 2.0f, 4.0f);
            FlashManager::GetInstance()->SetVisible("hurtanim1", true, false);
            FlashManager::GetInstance()->SetVisible("hurtanim2", true, false);
            FlashManager::GetInstance()->SetVisible("hurtanim3", true, false);
            FlashManager::GetInstance()->GotoFrame("hurtanim1", 0, true);
            FlashManager::GetInstance()->GotoFrame("hurtanim2", 0, true);
            FlashManager::GetInstance()->GotoFrame("hurtanim3", 0, true);
        } else if (strcmp(name, "SPECIAL_JUMP_HIT_GROUND") == 0) {
            VoxSoundManager::GetInstance()->Play("sfx_body_roll_concrete", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        } else if (strcmp(name, "SPECIAL_JUMP_START_CAMERA_ROTATE") == 0) {
            if (m_unk_460 == JUMP_PHASE_BEGIN && m_unk_180 == PLAYER_STATE_SPECIAL_JUMP) {
                if (SPECIAL_JUMPS_FIRST_PHASE_ROTATIONS[m_unk_464].m_angle)
                    RotateTo(m_gameObject->m_unk_64.Z + SPECIAL_JUMPS_FIRST_PHASE_ROTATIONS[m_unk_464].m_angle,
                             SPECIAL_JUMPS_FIRST_PHASE_ROTATIONS[m_unk_464].m_time);
                if (m_unk_464 == 3)
                    m_aimYawOffset = NormalizeAngle(m_aimYawOffset - 60.0f);
            }
        } else if (strcmp(name, "HEAD_BUTT_START_SLOW") == 0) {
        } else if (strcmp(name, "HEAD_BUTT_END_SLOW") == 0) {
        } else if (strcmp(name, "SHOOT_RH") == 0) {
        } else if (strcmp(name, "MC_SND_STEP") == 0) {
            m_playerBaseComponent->PlayFootstepSound();
        } else if (strcmp(name, "MC_BODY_ROLL") == 0) {
            m_playerBaseComponent->PlayBodyRollSound();
        } else if (strcmp(name, "WEAPON_SWAP") == 0) {
            if (m_unk_46D) {
                CLevel::GetLevel()->m_weaponManager->SwitchWeapon();
                m_playerAnimationComponent->SetCurrentWeaponAnimationGroup(CLevel::GetLevel()->m_weaponManager->GetWeaponAnimationGroup());
                if (!CurrentWeaponShotgun())
                    m_unk_46D = false;
                if (MpManager::GetInstance()->IsMultiplayerGame()) {
                    int weapon = CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponID();
                    MpManager::GetInstance()->MP_AddSwapWeaponMessage(MpManager::GetInstance()->m_unk_4, weapon);
                }
            }
            if (m_isSprinting) {
                if (!(static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_componentWeapon->m_unk_4 == 1 && !static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_componentWeapon->m_unk_C))
                    CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(false);
                else
                    CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(true);
            } else {
                CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(true);
            }
        } else if (strcmp(name, "SHOTGUN_FIRE_END") == 0) {
            if (CLevel::GetLevel()->m_weaponManager->CurrentWeaponIsShotgun() && CLevel::GetLevel()->m_weaponManager->GetLoadedAmmo() > 0) {
                m_unk_490 = true;
                m_playerAnimationComponent->TorsoAnimStart(SHOTGUN_RELOAD_ANIM_NAMES[m_unk_3E4], false, 1.0f, 300);
                int rate = CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponFireRate(CBulletTime::GetInstance()->IsActive());
                m_playerAnimationComponent->SetReloadingAnimScale((m_playerAnimationComponent->GetShootingAnimDuration() + 1000.0f) / rate);
                CLevel::GetLevel()->m_weaponManager->PlayPumpSound();
            }
        } else if (strcmp(name, "RELOAD_END") == 0) {
            bool shotgun = CurrentWeaponShotgun();
            static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->IsBenelli();
            CWeaponComponent *component = static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent());
            int shells;
            if (shotgun && CGameProgress::GetInstance()->m_upgradesManager.IsXMagUnlocked(component->m_componentWeapon->m_unk_48))
                shells = 8;
            else
                shells = 4;
            if (shotgun) {
                CLevel::GetLevel()->m_weaponManager->ReloadCurrentWeapon(shells);
                m_unk_1D6 = true;
            }
            if (!shotgun) {
                CLevel::GetLevel()->m_weaponManager->ReloadCurrentWeapon(0);
                m_unk_1D6 = false;
            }
            CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponType();
            if (shotgun) {
                int ammo = CLevel::GetLevel()->m_weaponManager->GetLoadedAmmo();
                if (ammo == static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->GetClipSize()) {
                    m_playerAnimationComponent->TorsoAnimStop(50);
                    m_playerAnimationComponent->TorsoAnimStart("mc_remington_aim_reload_end", false, 1.0f, 100);
                    m_unk_490 = true;
                }
            }
        }
        break;
    }
    }
}

void PlayerComponent::BeforeReload()
{
    CheckInteract(false);
    m_unk_3F0.clear();
    m_unk_408 = 0;
    if (FlashManager::GetInstance() && FlashManager::GetInstance()->GetHud())
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ClearRadarTargets();
}

template<typename T, typename U> inline bool hIsDifferentRef(const T &a, const U &b) { return a != b; }

void PlayerComponent::CheckInteract(bool active)
{
    const int isOffline = !MpManager::GetInstance()->IsMultiplayerGame() || !m_gameObject->m_unk_CC;
    if (isOffline)
        CheckHitMelee(active);

    CGameObject *found = 0;
    if (active && !m_unk_1B8) {
        std::vector<CGameObject *> objects;
        CZone *zone = m_gameObject->m_unk_CC;
        for (std::vector<CGameObject *>::iterator it = zone->m_unk_54.begin(); hIsDifferentRef(it, zone->m_unk_54.end()); ++it) {
            if ((*it)->m_interactiveComponent && (*it)->m_interactiveComponent->m_unk_D)
                objects.push_back(*it);
        }

        CZonesManager *zones = CZonesManager::GetInstance();
        for (std::vector<CZone *>::iterator other = zones->m_unk_24.begin(); hIsDifferentRef(other, zones->m_unk_24.end()); ++other) {
            CZone *candidate = *other;
            if (hIsDifferentRef(std::find(candidate->m_unk_F8.begin(), candidate->m_unk_F8.end(), static_cast<int>(m_gameObject->m_unk_CC->m_unk_44)), candidate->m_unk_F8.end())) {
                CZone *neighbour = *other;
                for (std::vector<CGameObject *>::iterator it = neighbour->m_unk_54.begin(); hIsDifferentRef(it, neighbour->m_unk_54.end()); ++it) {
                    if ((*it)->m_interactiveComponent && (*it)->m_interactiveComponent->m_unk_D)
                        objects.push_back(*it);
                }
            }
        }

        for (std::vector<CGameObject *>::iterator it = objects.begin(); hIsDifferentRef(objects.end(), it); ++it) {
            Capsule body;
            body.m_unk_0 = glitch::core::vector3df(m_gameObject->GetPosition());
            body.m_unk_C = glitch::core::vector3df(0.0f, 0.0f, m_gameObject->GetHeight()) + body.m_unk_0;
            body.m_unk_18 = m_gameObject->GetRadius();

            glitch::core::matrix4 transform;
            if ((*it)->GetSceneNode()) {
                transform = (*it)->GetSceneNode()->getAbsoluteTransformation();
            } else {
                glitch::core::quaternion rotation;
                (*it)->GetQuaternionRotation(rotation);
                transform = rotation.getMatrix();
                transform.postScale((*it)->m_scale);
                const glitch::core::vector3df &translation = (*it)->m_unk_58;
                transform[12] = translation.X;
                transform[13] = translation.Y;
                transform[14] = translation.Z;
            }
            glitch::core::matrix4 inverse;
            transform.getInverse(inverse);
            inverse.transformVect(body.m_unk_0);
            inverse.transformVect(body.m_unk_C);

            if ((*it)->m_interactiveComponent->CheckAngle(m_gameObject)) {
                if (body.TestCapsuleIntersection((*it)->m_interactiveComponent->GetInteractCapsule())) {
                    found = *it;
                    (*it)->m_interactiveComponent->ShowInteractInterface(true);
                } else {
                    (*it)->m_interactiveComponent->ShowInteractInterface(false);
                }
            } else {
                (*it)->m_interactiveComponent->ShowInteractInterface(false);
            }
        }
    }

    if (hIsDifferentRef(m_unk_1B4, found)) {
        if (m_unk_1B4)
            m_unk_1B4->m_interactiveComponent->ShowInteractInterface(false);
        m_unk_1B4 = found;
    }
}

void PlayerComponent::StartReloadAnim()
{
    m_unk_1D6 = true;
    if (m_isSprinting) {
        if (static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_componentWeapon->m_unk_4 != 1 || static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_componentWeapon->m_unk_C)
            CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(true);
    }
    int group = CLevel::GetLevel()->m_weaponManager->GetWeaponAnimationGroup();
    m_playerAnimationComponent->TorsoAnimStart(SHOOT_ANIM_NAMES[group * 6 + 2], false, 1.0f, 300);
    UpdateReloadAnim();
}

void PlayerComponent::UpdateReloadAnim()
{
    if (m_unk_1D6) {
        const float duration = m_playerAnimationComponent->GetReloadingAnimDuration();
        float scale = duration / CLevel::GetLevel()->m_weaponManager->GetWeaponReloadTime();
        if (CurrentWeaponShotgun())
            scale = 1.0f;
        if (MpManager::GetInstance()->IsMultiplayerGame())
            scale *= MpManager::GetInstance()->m_unk_4510[MpManager::GetInstance()->m_unk_4]->GetReloadAnimScale();
        m_playerAnimationComponent->SetReloadingAnimScale(scale);
    } else if (m_playerAnimationComponent->TorsoAnimFinished() && m_isSprinting) {
        if (static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_componentWeapon->m_unk_4 != 1 || static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_componentWeapon->m_unk_C)
            CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(false);
    }
}

void PlayerComponent::StartChangingWeapons()
{
    m_playerAnimationComponent->TorsoAnimStart("mc_weapon_change", false, 1.0f, 300);
    m_unk_46D = true;
    m_unk_490 = false;
    CLevel::GetLevel()->m_weaponManager->StopShooting(false);
    if (MpManager::GetInstance()->IsMultiplayerGame())
        MpManager::GetInstance()->MP_AddChangeWeaponMessage(MpManager::GetInstance()->m_unk_4);
}

void PlayerComponent::UpdateRunAnim(float speed)
{
    float factor = CLevel::GetLevel()->m_weaponManager->GetPlayerRunSpeedFactor() * speed;
    if (CGameSettings::GetInstance()->m_unk_14)
        factor *= 3.0f;
    if (MpManager::GetInstance()->IsMultiplayerGame())
        factor *= MpManager::GetInstance()->m_unk_4510[MpManager::GetInstance()->m_unk_4]->GetRunAnimFactor();
    m_playerAnimationComponent->StateAnimSetSpeed(4, factor);
    m_playerAnimationComponent->StateAnimSetSpeed(5, factor);
    m_playerAnimationComponent->StateAnimSetSpeed(6, factor);
    m_playerAnimationComponent->StateAnimSetSpeed(7, factor);
}

void PlayerComponent::Init()
{
    m_unk_488 = false;
    CGameCamera::ZFAR = 50000.0f;
    m_gameCamera->SetDrawDistance();
    if (!Application::GetInstance()->ExistsCheckPointSave() || MpManager::GetInstance()->IsMultiplayerGame() || CLevel::GetLevel()->m_unk_70)
        SpawnPlayer();

    m_sceneNode = m_gameObject->GetSceneNode()->getSceneNodeFromUID("shadow-node");

    m_unk_2C8 = m_componentPlayerComponent->m_unk_1C * 0.0001f;
    m_unk_2CC = glitch::core::vector3df(0.0f, 0.0f, -1.0f);
    m_unk_2D8 = m_unk_2CC * m_unk_2C8;
    m_unk_2BC = sqrt(2.0f * (m_unk_2C8 * 10000.0f) * m_componentPlayerComponent->m_unk_14) * 0.1f;

    m_playerAnimationComponent->m_unk_D4.AddComponent(this);
    m_playerAnimationComponent->m_unk_108.AddComponent(this);
    m_playerAnimationComponent->SetMoveIntensities(&m_unk_424, &m_unk_428, &m_unk_42C, &m_unk_430, &m_unk_434, &m_unk_438);
    m_playerAnimationComponent->SetRollIntensities(&m_unk_43C, &m_unk_440, &m_unk_444, &m_unk_448);
    m_playerAnimationComponent->SetFreeLookJumpIntensities(&m_unk_44C, &m_unk_450, &m_unk_454, &m_unk_458, &m_unk_45C);
    m_playerAnimationComponent->SetupCustomEvents();
    m_gameObject->SetTeam(0);
    Enable(true);
    m_unk_46C = true;
    SetSprinting(false, true);
    m_unk_3B4 = 0;
    m_unk_3B8 = 1.0f;
    m_unk_3BC.clear();
    m_unk_415 = false;
}

void PlayerComponent::PlayDeathSound() const
{
    std::string sounds[2] = {"sfx_mc_death_1", "sfx_mc_death_2"};
    int index = getRand(0, 1);
    VoxSoundManager::GetInstance()->Play(sounds[index].c_str(), glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
}

void PlayerComponent::UpdateAutoStandUp(int time)
{
    if (m_unk_470 > 0) {
        m_unk_470 -= time;
        if (m_unk_470 <= 0) {
            bool wasFiring = m_unk_29;
            m_unk_29 = true;
            UpdateFire();
            if (!wasFiring)
                m_unk_29 = false;
            m_unk_474 = CurrentWeaponShotgun() ? 1100 : 600;
        }
    }

    if (m_unk_474 > 0) {
        m_unk_474 -= time;
        if (m_unk_474 <= 0)
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SetCrouching(true, true);
    }
}

void PlayerComponent::UpdateAutoFireAfterAim()
{
    if (m_unk_47C && m_playerAnimationComponent->IsReadyToShoot()) {
        bool wasFiring = m_unk_29;
        m_unk_29 = true;
        UpdateFire();
        if (!wasFiring)
            m_unk_29 = false;
        m_unk_47C = false;
    }
}

void PlayerComponent::UpdateFire()
{
    if (m_gameObject->IsDead() || m_unk_414 || m_isSprinting || m_unk_1D5 || m_gameCamera->GetCameraState() == 3) {
        CLevel::GetLevel()->m_weaponManager->StopShooting(false);
        return;
    }

    bool bulletTime = CBulletTime::GetInstance()->IsActive();
    bool shotgun = CurrentWeaponShotgun();
    if (m_unk_29 && !(m_isSprinting && ControlMovementActive())) {
        RequestAiming(3000);
        if (IsCrouching() && !CLevel::GetLevel()->m_unk_71) {
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SetCrouching(false, true);
            m_unk_470 = 350;
            return;
        }
        if (m_unk_470 > 0)
            return;

        int timeSinceShot = CLevel::GetLevel()->m_weaponManager->m_unk_21C;
        int fireRate = CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponFireRate(bulletTime);
        if (!m_playerAnimationComponent->ShootAnimRunning() && (m_playerAnimationComponent->TorsoAnimFinished() || (shotgun && !m_unk_46D)) &&
            timeSinceShot > fireRate) {
            int ammo = CLevel::GetLevel()->m_weaponManager->GetLoadedAmmo();
            if (!ammo && m_unk_2A) {
                CLevel::GetLevel()->m_weaponManager->PlayNoAmmoSound();
                if (!CLevel::GetLevel()->m_weaponManager->GetNotLoadedAmmo())
                    CLevel::GetLevel()->m_weaponManager->RequestWeaponChangeWhenOutOfAmmo();
            }

            unsigned int weaponType = CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponType();
            if (!m_playerAnimationComponent->IsReadyToShoot() && !(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponType() == 5 && CLevel::GetLevel()->m_unk_71)) {
                m_unk_47C = true;
            } else if (!CLevel::GetLevel()->m_weaponManager->m_unk_214 &&
                       (m_playerAnimationComponent->IsReadyToShoot() || (weaponType == 5 && CLevel::GetLevel()->m_unk_71)) &&
                       m_playerAnimationComponent->IsNotReloading()) {
                bool shoot = false;
                if (!shotgun) {
                    if (m_playerAnimationComponent->IsNotReloading())
                        shoot = true;
                } else if (!m_unk_490 && ammo) {
                    if (m_playerAnimationComponent->IsNotReloading())
                        m_playerAnimationComponent->TorsoAnimStop(50);
                    shoot = true;
                }

                if (shoot) {
                    m_unk_28 = false;
                    if (m_unk_474 > 0)
                        m_unk_474 = CurrentWeaponShotgun() ? 1100 : 600;
                    CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(true);
                    CLevel::GetLevel()->m_weaponManager->ShootOnce();
                    if (CLevel::GetLevel()->m_unk_71)
                        CCameraShaker::GetInstance()->StartRecoil();

                    float blend = CLevel::GetLevel()->m_weaponManager->HasAnyAmmo() ? 1.0f : 0.2f;
                    int group = CLevel::GetLevel()->m_weaponManager->GetWeaponAnimationGroup();
                    std::string name(SHOOT_ANIM_NAMES[IsCrouching() + group * 6]);
                    if (static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_componentWeapon->m_unk_C && !static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_unk_79)
                        name.append("_left");
                    m_playerAnimationComponent->ShootAnimStart(name.c_str(), false, 1.0f, blend);

                    float rate = CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponFireRate(bulletTime);
                    float duration = m_playerAnimationComponent->GetShootingAnimDuration();
                    if (CLevel::GetLevel()->m_weaponManager->CurrentWeaponIsShotgun())
                        duration += 1000.0f;
                    m_playerAnimationComponent->SetShootAnimScale(duration / rate);
                }
            }
        }

        m_unk_3B4 += Application::GetInstance()->m_unk_74;
        if (m_unk_3B4 > 500 && CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponType() != 5)
            m_gameCamera->SetFovInterpolation(CGameCamera::FOV, 40.0f);
    } else {
        if (CLevel::GetLevel()->m_weaponManager->IsShooting())
            CLevel::GetLevel()->m_weaponManager->StopShooting(false);
        m_unk_3B4 = 0;
        if (!m_isSprinting && m_unk_180 != PLAYER_STATE_ROLL && !CBulletTime::GetInstance()->IsActive() &&
            CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponType() != 5)
            m_gameCamera->SetFovInterpolation(CGameCamera::FOV, 90.0f);
    }
    m_unk_2A = false;
    m_unk_2B = false;
}

void PlayerComponent::PlayHurtSound() const
{
    std::string sounds[5] = {"sfx_mc_hurt_1", "sfx_mc_hurt_2", "sfx_mc_hurt_3", "sfx_mc_hurt_4", "sfx_mc_hurt_5"};
    int index = getRand(0, 4);
    if (VoxSoundManager::GetInstance()->SoundIs3D(sounds[index].c_str()))
        VoxSoundManager::GetInstance()->Play(sounds[index].c_str(), glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    else
        VoxSoundManager::GetInstance()->Play(sounds[index].c_str(), glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
}

void PlayerComponent::UpdateDelayedSMTurnOff(int time)
{
    if (m_unk_478 > 0 && m_unk_180 != PLAYER_STATE_ROLL) {
        m_unk_478 -= time;
        if (m_unk_478 < 0) {
            CBulletTime::GetInstance()->Deactivate();
            m_gameCamera->SetFovInterpolation(CGameCamera::FOV, 100.0f);
        }
    }
}

void PlayerComponent::UpdateHeartbeat(int time)
{
    if (m_unk_1D4) {
        m_unk_380 += time;
        if (m_unk_380 > 6000) {
            m_unk_390 += 5;
            m_unk_380 = 0;
        }
        m_unk_384 = 0;
    } else {
        m_unk_384 += time;
        if (m_unk_384 > 1000) {
            m_unk_390 -= 4;
            m_unk_384 = 0;
        }
        m_unk_380 = 0;
    }
    int pulse = m_unk_390 < 0 ? 0 : m_unk_390;
    m_unk_390 = pulse > 20 ? 20 : pulse;

    if (CBulletTime::GetInstance()->GetPlayTime() - m_unk_39C < 10000) {
        m_unk_388 += time;
        if (m_unk_388 > 10000) {
            m_unk_394 += 10;
            m_unk_388 = 0;
        }
        m_unk_38C = 0;
    } else {
        m_unk_38C += time;
        if (m_unk_38C > 1000) {
            m_unk_394 -= 4;
            m_unk_38C = 0;
        }
        m_unk_388 = 0;
    }
    pulse = m_unk_394 < 0 ? 0 : m_unk_394;
    m_unk_394 = pulse > 20 ? 20 : pulse;
}

void PlayerComponent::Draw()
{
    if (!CLevel::s_bDebugPlayer[0])
        return;

    glitch::video::CNullDriver *driver = g_device->m_nullDriver;
    driver->setTransform(static_cast<glitch::video::E_TRANSFORMATION_STATE>(1), glitch::core::matrix4());

    const float z = m_gameObject->GetPosition().Z;
    glitch::core::vector3df low(m_gameObject->GetPosition().X - 30.0f, m_gameObject->GetPosition().Y - 30.0f, z);
    const float height = m_gameObject->GetHeight();
    glitch::core::vector3df high(m_gameObject->GetPosition().X + 30.0f, m_gameObject->GetPosition().Y + 30.0f,
                                 m_gameObject->GetPosition().Z + height);
    glitch::core::aabbox3df innerBox = glitch::core::aabbox3df(low, high);
    driver->draw3DBox(innerBox, glitch::video::SColor(255, 0, 255, 0));

    low.set(m_gameObject->GetPosition().X - 2.0f, m_gameObject->GetPosition().Y - 2.0f, m_gameObject->GetPosition().Z);
    high.set(m_gameObject->GetPosition().X + 2.0f, m_gameObject->GetPosition().Y + 2.0f, m_gameObject->GetPosition().Z + 4.0f);
    glitch::core::aabbox3df outerBox = glitch::core::aabbox3df(low, high);
    driver->draw3DBox(outerBox, glitch::video::SColor(255, 0, 0, 255));
}


bool PlayerComponent::MoveTo(const glitch::core::vector3df &target)
{
    glitch::core::vector3df size(m_gameObject->GetRadius(), m_gameObject->GetRadius(), m_gameObject->GetHeight());
    size.Z *= 0.5f;
    bool onGround = false;
    glitch::core::vector3df position;
    CLevel::GetLevel()->m_collisionManager->CollideEllipsoidWithWorld(glitch::core::vector3df(m_gameObject->GetPosition()), target, size, position, m_unk_1F0,
                                                                      onGround, true, true, false);

    glitch::core::vector3df wanted = target - m_gameObject->GetPosition();
    glitch::core::vector3df moved = position - m_gameObject->GetPosition();
    float wantedLength = sqrtf(wanted.getLengthSQ());
    float movedLength = sqrtf(moved.getLengthSQ());
    if (wantedLength > 1.0f && movedLength > 1.0f) {
        glitch::core::vector3df wantedDirection = wanted * (1.0f / wantedLength);
        if (__builtin_fabsf(wantedDirection.Z) < 0.4f) {
            glitch::core::vector3df movedDirection = moved * (1.0f / movedLength);
            if (wantedDirection.dotProduct(movedDirection) < -0.01f) {
                position = glitch::core::vector3df(m_gameObject->GetPosition());
                moved = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
                movedLength = 0.0f;
            }
        }
    }

    glitch::core::vector3df wantedNormal = target - m_gameObject->GetPosition();
    wantedNormal.normalize();
    glitch::core::vector3df movedNormal = position - m_gameObject->GetPosition();
    movedNormal.normalize();

    CZone *zone = m_gameObject->m_unk_CC;
    bool collided = false;
    int triesLeft = 6;
    while (triesLeft--) {
        Capsule capsule(glitch::core::vector3df(m_gameObject->GetPosition()), position, m_gameObject->GetRadius());

        bool found = false;
        for (std::vector<CGameObject *>::iterator it = zone->m_unk_54.begin(); it != zone->m_unk_54.end(); ++it) {
            if (!(*it)->HasActorsCollision() || (*it)->IsDead() || !(*it)->IsVisible() || *it == m_gameObject)
                continue;
                const glitch::core::vector3df toObject = (*it)->GetPosition() - m_gameObject->GetPosition();
                const float distance = sqrtf(toObject.getLengthSQ());
            if (distance > 1.0f && movedLength > 1.0f) {
                if ((toObject * (1.0f / distance)).dotProduct(moved * (1.0f / movedLength)) < 0.0f)
                    continue;
            }

                Sphere sphere((*it)->GetPosition(), (*it)->GetRadius());
            glitch::core::vector3df contact;
                if (capsule.TestSphereIntersection(sphere, contact)) {
                    glitch::core::vector3df push(contact.X - (*it)->GetPosition().X, contact.Y - (*it)->GetPosition().Y, 0.0f);
                    push.normalize();
                    const float reach = capsule.m_unk_18 + sphere.m_unk_C + 1.0f;
                    position = glitch::core::vector3df(sphere.m_unk_0 + push.X * reach, sphere.m_unk_4 + push.Y * reach, position.Z + push.Z * reach);
                    (*it)->OnEvent(20, 0);
                    collided = true;
                    found = true;
                    break;
                }
        }
        if (!found)
            break;
    }

    if (collided) {
        if (!CLevel::s_bNoClip)
            CLevel::GetLevel()->m_collisionManager->CollideEllipsoidWithWorld(glitch::core::vector3df(m_gameObject->GetPosition()), position, size, position,
                                                                              m_unk_1F0, onGround, true, true, false);
        else
            position = target;
    }

    CheckObjectsCollision(position);
    m_gameObject->SetPosition(position);

    if (m_unk_1F0.Z < m_unk_200) {
        glitch::core::quaternion rotation;
        rotation.rotationFromTo(glitch::core::vector3df(0.0f, 0.0f, 1.0f), m_unk_1F0);
        float angle;
        glitch::core::vector3df axis;
        rotation.toAngleAxis(angle, axis);
        rotation.fromAngleAxis(glitch::core::DEGTORAD * m_unk_1FC, axis);
        rotation.getMatrix().rotateVect(m_unk_1F0, glitch::core::vector3df(0.0f, 0.0f, 1.0f));
    }
    return onGround;
}

PlayerComponent::~PlayerComponent()
{
    EnablePlayerControl(false);
    if (m_wayPointObject) {
        delete m_wayPointObject;
        m_wayPointObject = 0;
    }
    m_unk_D = false;
}

void PlayerComponent::UpdateAutoLeveling(int time)
{
    CGameSettings::GetInstance()->m_unk_1D = false;
    if (!CGameSettings::GetInstance()->m_unk_1D)
        return;
    if (CLevel::GetLevel()->m_unk_71)
        return;
    if (CLevel::GetLevel()->m_weaponManager->m_unk_104.m_unk_0)
        return;

    time += m_unk_114;
    m_unk_114 = time;
    CLevel::GetLevel();
    if ((float)time > CLevel::consts.m_unk_58[5]) {
        glitch::core::vector3df slope = m_unk_1F0.crossProduct(m_gameObject->m_unk_9C);
        glitch::core::quaternion rotation;
        glitch::core::vector3df flat(slope.X, slope.Y, 0.0f);
        rotation.rotationFromTo(flat, slope);
        glitch::core::vector3df angles;
        rotation.toEulerDegree(angles);
        m_unk_284 = true;
        float pitch = NormalizeAngle(angles.X);
        if (slope.Z < 0.0f)
            m_unk_288 = pitch < 0.0f ? pitch : -pitch;
        else
            m_unk_288 = pitch < 0.0f ? -pitch : pitch;
        int speed;
        if (m_aimPitch < 0.0f)
            speed = (int)(m_aimPitch * -3.0f + 1.0f);
        else
            speed = (int)(m_aimPitch * 3.0f + 1.0f);
        PitchTo(m_unk_288, speed);
        if (IsNearZero(m_unk_288 - m_aimPitch, 10.0f))
            m_unk_114 = 0;
    }
}

void PlayerComponent::SetTargetedBy(CGameObject *object, bool targeted)
{
    if (CLevel::GetLevel()->m_unk_70)
        return;

    if (targeted) {
        m_unk_3F0.insert(object);
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->AddRadarTarget(object);
    } else {
        m_unk_3F0.erase(object);
        if (FlashManager::GetInstance()->GetHud())
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->RemoveRadarTarget(object);
        return;
    }

    if (m_unk_25C <= 0)
        return;
    const int &delay = std::max(m_unk_25C, 3000);
    m_unk_25C = delay;
}

void PlayerComponent::UpdateFromInput(int time)
{
    if (m_unk_F1 && m_unk_1B4)
        m_unk_1B4->m_interactiveComponent->CheckKeyboardInteract(m_gameObject);

    CPlayerControl::UpdateFromInput(time);

    if (m_unk_180 == PLAYER_STATE_ROLL) {
        if (!m_unk_1D5) {
            float angle = NormalizeAngle(m_unk_294 - m_gameObject->m_unk_64.Z);
            glitch::core::vector2df direction(0.0f, 1.0f);
            direction.rotateBy(angle);
            UpdateRollIntensity(direction);
        }
    } else if (m_unk_180 != PLAYER_STATE_SPECIAL_JUMP) {
        if (m_unk_180 == PLAYER_STATE_COMMON_ANIM)
            UpdateMoveIntensity(glitch::core::vector2df(0.0f, 0.0f));
        else if (m_isSprinting)
            UpdateMoveIntensity(glitch::core::vector2df(m_unk_14, 25.0f));
        else if (ControlActive())
            UpdateMoveIntensity(glitch::core::vector2df(m_unk_14, m_unk_18));
        else if (m_autoRun)
            UpdateMoveIntensity(glitch::core::vector2df(0.0f, 50.0f));
        else
            UpdateMoveIntensity(glitch::core::vector2df(0.0f, 0.0f));
    }

    m_gameObject->RotateYaw(m_unk_58);

    if (m_unk_5C != 0.0f) {
        if (m_unk_180 != PLAYER_STATE_SPECIAL_JUMP) {
            if (m_unk_180 == PLAYER_STATE_ROLL)
                m_gameObject->RotateYaw(m_unk_54 - m_gameObject->m_unk_64.Z);
            else
                AddToAngle(m_aimYawOffset, m_unk_54 - m_gameObject->m_unk_64.Z);
        } else if (!m_unk_1D7) {
            AddToAngle(m_aimYawOffset, m_unk_54 - m_gameObject->m_unk_64.Z);
            m_aimYawOffset =
                glitch::core::clamp(m_aimYawOffset, SPECIAL_JUMPS_ANGLES[m_unk_464].m_minYaw, SPECIAL_JUMPS_ANGLES[m_unk_464].m_maxYaw);
        }
        m_unk_5C = 0.0f;
    }

    if ((m_unk_180 == PLAYER_STATE_ROLL && !m_unk_1D5) || (m_unk_180 != PLAYER_STATE_ROLL && m_unk_180 != PLAYER_STATE_SPECIAL_JUMP)) {
        if (ControlMovementActive() || m_unk_25C > 0 || m_isSprinting || m_autoRun || m_unk_3B3) {
            float turn = m_aimYawOffset * 0.25f;
            AddToAngle(m_aimYawOffset, -turn);
            m_gameObject->RotateYaw(turn);
        }
    }

    m_aimPitch += m_unk_6C;
    if (m_unk_68 != 0.0f)
        m_aimPitch += m_unk_68;

    if (m_unk_64 != 0.0f) {
        const bool isAimingTooHigh = m_unk_64 < 0.0f && m_aimPitch > m_unk_60;
        if (isAimingTooHigh) {
            m_aimPitch += m_unk_64;
            if (m_aimPitch <= m_unk_60) {
                m_aimPitch = m_unk_60;
                m_unk_64 = 0.0f;
            }
        } else if (m_unk_64 > 0.0f && m_aimPitch < m_unk_60) {
            m_aimPitch += m_unk_64;
            if (m_aimPitch >= m_unk_60) {
                m_aimPitch = m_unk_60;
                m_unk_64 = 0.0f;
            }
        }
    }

    ComputeControlVelocity(time);
}

void PlayerComponent::UpdateRollIntensity(glitch::core::vector2df roll)
{
    if (roll.X != 0.0f || roll.Y != 0.0f) {
        float sum = __builtin_fabsf(roll.X) + __builtin_fabsf(roll.Y);
        roll.X /= sum;
        roll.Y /= sum;
        m_unk_444 = roll.Y >= 0.0f ? roll.Y : 0.0f;
        m_unk_448 = roll.Y < 0.0f ? -roll.Y : 0.0f;
        m_unk_43C = roll.X < 0.0f ? -roll.X : 0.0f;
        m_unk_440 = roll.X >= 0.0f ? roll.X : 0.0f;
    } else {
        m_unk_444 = 0.0f;
        m_unk_448 = 0.0f;
        m_unk_43C = 0.0f;
        m_unk_440 = 0.0f;
    }
}

void PlayerComponent::Enable(bool enable)
{
    if (!CLevel::GetLevel()->m_unk_70) {
        CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(enable);
        if (m_unk_17C)
            EnablePlayerControl(enable);
    }
    m_unk_D = enable;
}

void PlayerComponent::SaveSave(CMemoryStream *stream)
{
    stream->Write(CLevel::GetLevel()->m_unk_84);
    stream->Write(m_autoRun);
    stream->Write(m_unk_3B3);
    stream->Write(m_unk_484);
}

glitch::core::vector3df PlayerComponent::GetAimVector() const
{
    glitch::core::vector3df direction(0.0f, 1.0f, 0.0f);
    direction.rotateYZBy(m_aimPitch);
    direction.rotateXYBy(m_gameObject->m_unk_64.Z + m_aimYawOffset);
    return direction;
}

glitch::core::vector3df PlayerComponent::GetAimVectorFront() const
{
    glitch::core::vector3df direction(0.0f, 1.0f, 0.0f);
    direction.rotateXYBy(m_gameObject->m_unk_64.Z + m_aimYawOffset);
    return direction;
}

glitch::core::vector3df PlayerComponent::GetAimVectorRight() const
{
    glitch::core::vector3df direction(0.0f, 1.0f, 0.0f);
    direction.rotateXYBy(m_gameObject->m_unk_64.Z + m_aimYawOffset - 90.0f);
    return direction;
}

bool PlayerComponent::SaveGame(CSpawnPointObject *spawnPoint)
{
    if (!m_gameObject->IsDead() && (spawnPoint || (spawnPoint = m_gameObject->m_unk_CC->FindFirstSpawnPointEnabled()))) {
        int id = spawnPoint->m_unk_54;
        if (id != -1) {
            CLevel::GetLevel()->m_unk_84 = id;
            Application::GetInstance()->Save(0);
        }
    }
    return false;
}

bool PlayerComponent::DeathFinished()
{
    bool animationFinished = true;
    if (m_unk_180 != PLAYER_STATE_DEAD || !m_playerAnimationComponent->CommonAnimFinished())
        animationFinished = false;
    CGameCamera *camera = m_gameCamera;
    bool cameraFinished = true;
    if (camera)
        cameraFinished = camera->GetCameraState() != 3;
    bool finished = animationFinished ? cameraFinished : false;
    return finished;
}

void PlayerComponent::SetWeaponVisible(bool value)
{
    CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(value);
}

void PlayerComponent::SwitchToWeapon(int type, bool rememberCurrent)
{
    CWeaponManager *weaponManager;
    if (rememberCurrent) {
        weaponManager = CLevel::GetLevel()->m_weaponManager;
        m_unk_48C = weaponManager->GetCurrentWeaponType();
    } else {
        m_unk_48C = 0;
    }
    weaponManager = CLevel::GetLevel()->m_weaponManager;
    if (weaponManager->GetCurrentWeaponType() != type) {
        CLevel::GetLevel()->m_weaponManager->RequestSwitchWeaponToType(type);
        m_playerAnimationComponent->SetCurrentWeaponAnimationGroup(type);
    }
}

void PlayerComponent::ForceWalk(bool enabled)
{
    m_unk_3B0 = enabled;
    CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(!enabled);
}

void PlayerComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentPlayerComponent = new CComponentPlayerComponent;
        m_componentPlayerComponent->Load(stream);
    } else {
        m_componentPlayerComponent = static_cast<CComponentPlayerComponent *>(m_unk_8);
    }
    if (!m_componentPlayerComponent)
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0xe3, PLAYER_COMPONENT_PATH);
}

int PlayerComponent::GetTargetedByCount()
{
    int count = 0;
    for (std::set<CGameObject *>::iterator it = m_unk_3F0.begin(); it != m_unk_3F0.end(); ++it) {
        CSoldierAIComponent *soldier = (*it)->m_unk_EC;
        if (soldier && soldier->GetMood() != 3 && soldier->GetMood() != 5) {
            if ((m_gameObject->GetPosition() - (*it)->m_unk_58).getLengthSQ() < 3800.0f * 3800.0f)
                ++count;
        }
    }
    return count;
}

void PlayerComponent::Interact()
{
    if (m_unk_1B4) {
        if (!m_unk_1B4->m_interactiveComponent)
            printf("assert %s failed(%d) %s\n", "m_pObjToInteract->m_InteractiveComponent && \"Object has no interactive Component !!!\"", 0xb8e,
                   PLAYER_COMPONENT_PATH);
        m_unk_1B4->m_interactiveComponent->Interact(m_gameObject);
    }
}

void PlayerComponent::ComputeControlVelocity(int time)
{
    m_unk_2A4 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    if (time) {
        glitch::core::vector3df velocity = m_unk_298 / (float)time;
        velocity.rotateXYBy(m_gameObject->m_unk_64.Z);
        m_unk_2A4 = velocity;
    }
}

void PlayerComponent::CheckHitMelee(bool active)
{
    if (CLevel::GetLevel()->m_unk_5A)
        return;

    CGameObject *target = 0;
    if (active && !m_unk_3B0) {
        CZone *zone = m_gameObject->m_unk_CC;
        for (std::vector<CGameObject *>::iterator it = zone->m_unk_54.begin(); it != zone->m_unk_54.end(); ++it) {
            CSoldierAIComponent *soldier = (*it)->m_unk_F0;
            if (soldier && soldier->m_unk_D && soldier->m_unk_80 != 14 && soldier->GetMood() != 5 && (*it)->IsVisible() && !(*it)->IsDead() &&
                (*it)->m_targetableComponent->IsTargetableForPlayer()) {
                glitch::core::vector3df distance = (*it)->m_unk_58 - m_gameObject->GetPosition();
                if (distance.getLengthSQ() >= 14400.0f)
                    continue;
                const float lookAngle = glitch::core::vector2df(m_gameObject->m_unk_A8.X, m_gameObject->m_unk_A8.Y).getAngle();
                float angle = glitch::core::vector2df(distance.X, distance.Y).getAngle();
                angle -= lookAngle;
                if (__builtin_fabsf(NormalizeAngle(angle)) > 30.0f)
                    continue;
                target = *it;
                break;
            }
        }
    }

    if (m_unk_1B8 != target && (!target || (target->m_npcAnimationComponent && target->m_npcAnimationComponent->IsCurrentAnimFinished()))) {
        FlashManager::GetInstance()->SetButtonVisible(11, target != 0);
        m_unk_1B8 = target;
    }
}

bool PlayerComponent::IsChangingWeapons()
{
    return !m_playerAnimationComponent->TorsoAnimFinished();
}

void PlayerComponent::ReInit()
{
    SetSprinting(false, false);
    m_unk_415 = false;
}

void PlayerComponent::ForceReleaseButtons()
{
    m_unk_29 = false;
    SetSprinting(false, false);
    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ReleaseSprintButton();
    static_cast<FlashJoystick *>(static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetButton(0))->ReturnToInitPos();
    m_unk_18 = 0.0f;
    m_unk_14 = 0.0f;
}

void PlayerComponent::SetSprinting(bool sprint, bool force)
{
    if (!force && m_isSprinting == sprint)
        return;

    if (!sprint) {
        m_isSprinting = false;
        m_gameCamera->SetFovInterpolation(CGameCamera::FOV, 300.0f);
        CCameraShaker::GetInstance()->StartShaking(0, glitch::core::vector3df(0.0015f), glitch::core::vector3df(0.7f), glitch::core::vector3df(0.0f),
                                                   glitch::core::vector3df(0.0f));
        if (m_unk_180 == PLAYER_STATE_MINIGAME) {
            FlashManager::GetInstance()->SetButtonVisible(1, false);
            int button = static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->m_unk_D4;
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->m_unk_408.push_back(button);
        } else {
            FlashManager::GetInstance()->SetButtonVisible(1, m_unk_46C);
        }
    } else {
        m_isSprinting = true;
        m_unk_29 = false;
        m_unk_46C = FlashManager::GetInstance()->IsButtonVisible(1);
        FlashManager::GetInstance()->SetButtonVisible(1, false);
    }

    if (CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent() && CLevel::GetLevel()->m_weaponManager->CurrentWeaponIsSniper())
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->EnableSniperMode(!sprint);
}

bool PlayerComponent::IsCrouching() const
{
    if (!FlashManager::GetInstance()->GetHud())
        return false;
    return static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->IsCrouching();
}

void PlayerComponent::RestoreOldWeapon()
{
    if (CGameProgress::GetInstance()->m_unk_0 && m_unk_48C) {
        if (m_unk_48C != CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponType()) {
            CLevel::GetLevel()->m_weaponManager->RequestSwitchWeaponToType(m_unk_48C);
            m_playerAnimationComponent->SetCurrentWeaponAnimationGroup(m_unk_48C);
        }
    }
}

bool PlayerComponent::ShootAnimRunning()
{
    return m_playerAnimationComponent->ShootAnimRunning();
}

bool PlayerComponent::CurrentWeaponShotgun()
{
    return CLevel::GetLevel()->m_weaponManager->CurrentWeaponIsShotgun();
}

void PlayerComponent::SetCommonAnim(const char *name, bool ignoreCollision)
{
    strcpy(m_unk_300, name);
    m_unk_3B1 = ignoreCollision;
}

void PlayerComponent::UpdateMoveIntensity(glitch::core::vector2df move)
{
    if (move != glitch::core::vector2df(0.0f, 0.0f)) {
        float sum = __builtin_fabsf(move.X) + __builtin_fabsf(move.Y);
        move.X /= sum;
        move.Y /= sum;
        if (move.Y >= 0.0f) {
            m_unk_434 = move.Y;
            m_unk_438 = 0.0f;
            m_unk_424 = move.X < 0.0f ? -move.X : 0.0f;
            m_unk_428 = move.X >= 0.0f ? move.X : 0.0f;
            m_unk_42C = 0.0f;
            m_unk_430 = 0.0f;
            if (move.Y > __builtin_fabsf(move.X))
                m_unk_3E4 = 1;
            else
                m_unk_3E4 = move.X < 0.0f ? 0 : 2;
        } else {
            m_unk_434 = 0.0f;
            m_unk_438 = -move.Y;
            m_unk_424 = 0.0f;
            m_unk_428 = 0.0f;
            m_unk_42C = move.X < 0.0f ? -move.X : 0.0f;
            m_unk_430 = move.X >= 0.0f ? move.X : 0.0f;
            if (-move.Y > __builtin_fabsf(move.X))
                m_unk_3E4 = 1;
            else
                m_unk_3E4 = move.X < 0.0f ? 0 : 2;
        }
    } else {
        m_unk_434 = 0.0f;
        m_unk_438 = 0.0f;
        m_unk_424 = 0.0f;
        m_unk_428 = 0.0f;
        m_unk_42C = 0.0f;
        m_unk_430 = 0.0f;
        m_unk_3E4 = 1;
    }
    m_unk_3E4 = 1;
}

bool PlayerComponent::WasSprinting()
{
    return m_unk_46A;
}

bool PlayerComponent::IsSprinting()
{
    return m_isSprinting;
}

void PlayerComponent::SetAutoSprint(bool value)
{
    if (m_unk_3B3 && !value)
        m_isSprinting = 0;
    m_unk_3B3 = value;
}

void PlayerComponent::SetAutoRun(bool value)
{
    m_autoRun = value;
}

bool PlayerComponent::IsHeadButtTarget(CGameObject *gameObject)
{
    return !(m_unk_180 == PLAYER_STATE_HEAD_BUTT) ? 0 : m_unk_1BC == gameObject;
}

void PlayerComponent::RequestReloadAnimation(bool enabled)
{
    if (!m_unk_1D6)
        m_unk_1E0 = enabled;
}

void PlayerComponent::RequestAiming(int time)
{
    m_unk_25C = std::max(m_unk_25C, time);
}

bool PlayerComponent::IsWatchingCinematic()
{
    return m_unk_3E8 || m_unk_180 == PLAYER_STATE_CINEMATIC;
}

bool PlayerComponent::IsAimingRequested()
{
    return m_unk_25C > 0;
}

void PlayerComponent::ResetAiming()
{
    m_unk_25C = 0;
}

bool PlayerComponent::IsAiming()
{
    return m_unk_25C > 0;
}

void PlayerComponent::CheckObjectsCollision(const glitch::core::vector3df &)
{
}

void PlayerComponent::UpdateTimers(int value)
{
    m_unk_2FC = m_unk_2FC - value;
    if (m_unk_1EC >= 1)
        m_unk_1EC = m_unk_1EC - value;
    if (m_unk_23C >= 1)
        m_unk_23C = m_unk_23C - value;
    if (m_unk_240 >= 1)
        m_unk_240 = m_unk_240 - value;
    if (m_unk_244 >= 1)
        m_unk_244 = m_unk_244 - value;
    if (m_unk_248 >= 1)
        m_unk_248 = m_unk_248 - value;
    if (m_unk_24C >= 1)
        m_unk_24C = m_unk_24C - value;
    if (m_unk_250 >= 1)
        m_unk_250 = m_unk_250 - value;
    if (m_unk_258 >= 1)
        m_unk_258 = m_unk_258 - value;
    if (m_unk_25C >= 1)
        m_unk_25C = m_unk_25C - value;
}

void PlayerComponent::UpdateFreeLookIntensity(float minPitch, float maxPitch, float minYaw, float maxYaw, float pitch, float yaw)
{
    float low = minPitch;
    float high = maxPitch;
    float ratio = (glitch::core::clamp(pitch, low, high) - low) / (high - low);
    float pitchLow, pitchMiddle;
    float pitchHigh = ratio * 2.0f - 1.0f;
    if (pitchHigh > 0.0f) {
        pitchMiddle = 1.0f - pitchHigh;
        pitchLow = 0.0f;
    } else {
        pitchLow = ratio * -2.0f + 1.0f;
        pitchMiddle = 1.0f - pitchLow;
        pitchHigh = 0.0f;
    }

    low = minYaw;
    high = maxYaw;
    ratio = (glitch::core::clamp(yaw, low, high) - low) / (high - low);
    float yawLow, middle;
    float yawHigh = ratio * 2.0f - 1.0f;
    if (yawHigh > 0.0f) {
        middle = 1.0f - yawHigh + pitchMiddle;
        yawLow = 0.0f;
    } else {
        yawLow = ratio * -2.0f + 1.0f;
        middle = 1.0f - yawLow + pitchMiddle;
        yawHigh = 0.0f;
    }
    m_unk_44C = yawHigh;
    m_unk_450 = middle;
    m_unk_454 = yawLow;
    m_unk_458 = pitchHigh;
    m_unk_45C = pitchLow;
}

float PlayerComponent::GetAimYaw() const
{
    return m_gameObject->m_unk_64.Z + m_aimYawOffset;
}

void PlayerComponent::RotateAimYawOffset(float angle)
{
    AddToAngle(m_aimYawOffset, angle);
}

float PlayerComponent::GetAimYawOffset() const
{
    return m_aimYawOffset;
}

void PlayerComponent::SetAimYawOffset(float value)
{
    m_aimYawOffset = value;
}

void PlayerComponent::RotAimPitch(float value)
{
    m_aimPitch = m_aimPitch + value;
}

float PlayerComponent::GetAimPitch() const
{
    return m_aimPitch;
}

void PlayerComponent::SetAimPitch(float value)
{
    m_aimPitch = value;
}

int PlayerComponent::GetType() const
{
    return 0x21;
}
