#include "game/CWeaponManager.h"
#include "Menus/HudState.h"
#include "game/Application.h"
#include "game/C9mmSceneManager.h"
#include "game/CBulletTime.h"
#include "game/CBulletsManager.h"
#include "game/CCollisionComponent.h"
#include "game/CComponentLevelProperties.h"
#include "game/CComponentWeapon.h"
#include "game/CContainerAmmo.h"
#include "game/CContainerBulletCategory.h"
#include "game/CContainerWeapon.h"
#include "game/CGameCamera.h"
#include "game/CGameObject.h"
#include "game/CGameObjectManager.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/CMemoryStream.h"
#include "game/CPickableComponent.h"
#include "game/CSoldierAIComponent.h"
#include "game/CTargetableComponent.h"
#include "game/CUpgradesManager.h"
#include "game/CWeaponComponent.h"
#include "game/CZone.h"
#include "game/CZonesManager.h"
#include "game/Capsule.h"
#include "game/CrosshairManager.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"
#include "game/MpProfile.h"
#include "game/PlayerAnimationComponent.h"
#include "game/PlayerComponent.h"
#include "game/VoxSoundManager.h"
#include "game/WeaponSwitcher.h"
#include "glitch/core/plane3d.h"
#include "glitch/core/triangle3d.h"
#include "glitch/ps/PSConstants.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CSceneCollisionManager.h"
#include "glitch/scene/ISceneCollisionManager.h"
#include "glitch/scene/ISceneNode.h"
#include <algorithm>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstring>

extern int g_ScreenW;
extern int g_ScreenH;
extern C9mmSceneManager *g_sceneManager;
int random(int minimum, int maximum);

enum
{
    COMPONENT_COLLISION = 0xe,
    COMPONENT_WEAPON = 0x1e,
    COMPONENT_SOLDIER_AI = 0x2d,
    COMPONENT_PICKABLE = 0x36,

    WEAPON_TYPE_SNIPER = 5,
    WEAPON_TYPE_COUNT = 7,
    AMMO_TYPE_COUNT = 10,
    UNLIMITED_AMMO = 999,

    UPGRADE_EXTRA_WEAPON = 0x1e,
    EXTRA_WEAPON_ID = 0x23a1,
    WEAPON_DEFAULT = 0x235d,
    WEAPON_DEFAULT_PRIMARY_MP = 0x13a2,

    PLAYER_STATE_SWITCHING_WEAPON = 4
};

static const float WEAPON_RANGE = 10000.0f;
static const float SNIPER_RANGE = 20000.0f;
static const float LOCK_RADIUS = 40.0f;
static const float LOCK_RADIUS_BULLET_TIME = 60.0f;
static const float AIM_ASSIST_SPEED = 0.016f;
static const double RADIANS_TO_DEGREES = 57.29577951308232;
#define SOUND_SWITCH_WEAPON "sfx_switch_weapon"
#define HUD static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())

FORCE_INLINE bool HasLimitedMpAmmo(int weaponId)
{
    switch (weaponId) {
    case 0x13a1:
    case 0x2382:
    case 0x238f:
    case 0x23a0:
    case 0x23a1:
    case 0x23bb:
    case 0x23bd:
    case 0x23c1:
    case 0x23c3:
    case 0x23c4:
        return true;
    }
    return false;
}

FORCE_INLINE CWeaponComponent *GetWeaponOf(CGameObject *weapon)
{
    return static_cast<CWeaponComponent *>(weapon->GetComponent(COMPONENT_WEAPON));
}

HEADER_INLINE bool CWeaponManager::HasAnyAmmo() const
{
    return GetCurrentWeaponComponent()->m_ammo || GetNotLoadedAmmo();
}

void CWeaponManager::DrawCrosshair(int)
{
    CWeaponComponent *weapon;
    float scale;
    int timeDelta;
    float posY;
    float posX;
    PlayerComponent *playerComp;
    unsigned int color;
    float minScale;
    float maxScale;
    bool showAimCrosshair;
    bool isMoving;
    int crosshairType;
    IComponent *wMinComponent;
    CWeaponComponent *wMin;
    CGameObject *curObj;
    CWeaponComponent *wMax;
    CWeaponComponent *wShrink;
    CTargetableComponent *targetable;
    CTargetableComponent *targetComp;
    float lowerBound;

    weapon = m_unk_34 ? static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e)) : 0;
    if (weapon->m_componentWeapon->m_unk_4 == 5 && FlashManager::GetInstance()->GetHud()) {
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())
            ->SetCrosshairType(static_cast<CrosshairManager::ECrosshairType>(4));
        return;
    }

    if (!CBulletTime::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10, "../../src/Game/Gameplay/BulletTime.h");
    }
    timeDelta = CBulletTime::Singleton->GetTimeDelta();

    posY = m_unk_1E4.m_value.Y;
    posX = m_unk_1E4.m_value.X;
    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())
        ->SetCrosshairPosition(static_cast<int>(posX), static_cast<int>(posY));

    static_cast<glitch::scene::CCameraSceneNode *>(CLevel::GetLevel()->m_gameCamera->m_unk_20C)->getFOV();
    m_unk_214 = false;

    playerComp = CLevel::GetLevel()->GetPlayerComponent();
    showAimCrosshair = playerComp->IsAiming() && !playerComp->IsCrouching();
    isMoving = playerComp->m_unk_1D4;

    if (CLevel::GetLevel()->m_gameCamera->GetCameraState() == 3 ||
        playerComp->m_playerAnimationComponent->m_unk_1A0 == 7) {
        color = 0xffffffff;
        crosshairType = 4;
    } else if (showAimCrosshair) {
        if (m_unk_104.m_unk_0) {
            color = 0xffff0000;
            crosshairType = (m_unk_104.m_unk_48 == 1) ? 3 : 1;
        } else {
            color = 0xffffffff;
            crosshairType = 1;
            if (m_unk_4C.m_unk_0) {
                targetable = m_unk_4C.m_unk_0->m_targetableComponent;
                color = targetable->IsNonHumanEnemy() ? 0xffff0000 : 0xffffffff;
                targetComp = static_cast<CTargetableComponent *>(m_unk_4C.m_unk_0->GetComponent(0x12));
                crosshairType = targetComp->IsFriendly() ? 2 : 1;
            }
        }
    } else {
        color = 0xffffffff;
        crosshairType = 0;
    }

    if (m_unk_34) {
        wMinComponent = m_unk_34->GetComponent(0x1e);
        curObj = m_unk_34;
    } else {
        wMinComponent = 0;
        curObj = 0;
    }
    wMin = static_cast<CWeaponComponent *>(wMinComponent);
    minScale = wMin->m_componentWeapon->m_unk_30;

    wMax = curObj ? static_cast<CWeaponComponent *>(curObj->GetComponent(0x1e)) : 0;
    maxScale = wMax->m_componentWeapon->m_unk_34;

    if (isMoving) {
        minScale *= 1.4f;
    }

    if (!CBulletTime::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10, "../../src/Game/Gameplay/BulletTime.h");
    }
    if (CBulletTime::Singleton->IsActive()) {
        minScale *= 0.8f;
    }

    scale = m_unk_220;
    wShrink = m_unk_34 ? static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e)) : 0;
    scale = (static_cast<float>(timeDelta) * wShrink->m_componentWeapon->m_unk_3C) / -1000.0f + scale;
    m_unk_220 = scale;

    lowerBound = (maxScale < minScale) ? maxScale : minScale;
    if (scale > maxScale) {
        m_unk_220 = maxScale;
    } else if (scale < lowerBound) {
        m_unk_220 = lowerBound;
    }

    if (FlashManager::GetInstance()->GetHud()) {
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())
            ->SetCrosshairType(static_cast<CrosshairManager::ECrosshairType>(crosshairType));
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())
            ->SetCrosshairColorTransform(color, 0);
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())
            ->SetCrosshairScale(m_unk_220);
    }
}

void CWeaponManager::Update(int deltaTime)
{
    GetCurrentWeaponComponent()->Update(deltaTime);
    InitNodes();
    m_unk_21C += deltaTime;

    glitch::scene::ISceneNode *camera = CLevel::GetLevel()->m_gameCamera->m_unk_20C;
    camera->updateAbsolutePosition(false);
    camera->onRegisterSceneNode();
    GetCurrentWeaponComponent()->GetMuzzleNode()->updateAbsolutePosition(false);

    m_unk_216 = m_unk_104.m_unk_0 != NULL;
    AcquireTarget(0.0f);
    if (!m_unk_215 && !m_unk_216 && m_unk_104.m_unk_0)
        m_unk_215 = true;

    if (m_unk_38 && m_unk_38 != m_unk_34) {
        if (!CLevel::GetLevel()->GetPlayerComponent()->IsChangingWeapons() || CLevel::GetLevel()->GetPlayerComponent()->m_unk_490) {
            CLevel::GetLevel()->GetPlayerComponent()->StartChangingWeapons();
            if (VoxSoundManager::GetInstance()->SoundIs3D(SOUND_SWITCH_WEAPON)) {
                if (VoxSoundManager::GetInstance()->IsPlaying(SOUND_SWITCH_WEAPON))
                    VoxSoundManager::GetInstance()->Stop(SOUND_SWITCH_WEAPON, 0);
                VoxSoundManager::GetInstance()->Play(SOUND_SWITCH_WEAPON, CLevel::GetLevel()->GetPlayer()->m_unk_58, 0, false);
            } else {
                if (VoxSoundManager::GetInstance()->IsPlaying(SOUND_SWITCH_WEAPON))
                    VoxSoundManager::GetInstance()->Stop(SOUND_SWITCH_WEAPON, 0);
                VoxSoundManager::GetInstance()->Play(SOUND_SWITCH_WEAPON, glitch::core::vector3df(), 0, false);
            }
        }
    }

    if (!GetLoadedAmmo() && GetNotLoadedAmmo()) {
        if (!m_unk_218)
            RequestReloadWeapon();
        m_unk_224 += deltaTime;
        const int animationTime = CLevel::GetLevel()->GetPlayerComponent()->CurrentWeaponShotgun() ? 2000 : 100;
        if (m_unk_224 > GetWeaponReloadTime() + animationTime) {
            m_unk_218 = false;
            CLevel::GetLevel()->GetPlayerComponent()->m_unk_1D6 = false;
            ReloadCurrentWeapon(0);
        }
    } else {
        m_unk_224 = 0;
    }

    if (m_unk_238 && FlashManager::GetInstance() && HUD && HUD->GetWeaponSwitcher()) {
        const int weaponId = GetCurrentWeaponComponent()->GetWeaponID();
        static_cast<WeaponSwitcher *>(HUD->GetWeaponSwitcher())->SwitchTo(weaponId);
        static_cast<WeaponSwitcher *>(HUD->GetWeaponSwitcher())->UpdateInstantly();
        m_unk_238 = false;
    }

    if (!m_unk_218) {
        const int currentGroup = CLevel::GetLevel()->GetPlayerComponent()->m_playerAnimationComponent->m_unk_1A0;
        const int animationGroup = GetWeaponAnimationGroup();
        if (currentGroup != animationGroup && currentGroup != 7)
            CLevel::GetLevel()->GetPlayerComponent()->m_playerAnimationComponent->SetCurrentWeaponAnimationGroup(animationGroup);
    }

    if (GetLoadedAmmo() < 0)
        GetCurrentWeaponComponent()->SetAmmo(0);
    for (int i = 0; i != AMMO_TYPE_COUNT; ++i) {
        if (m_unk_0[i] < 0)
            m_unk_0[i] = 0;
    }
}

void CWeaponManager::AcquireTarget(float radius)
{
    CLevel::GetLevel()->GetPlayerComponent()->m_unk_414 = false;
    const bool isWideSearch = radius > 0.001f;
    if (!isWideSearch) {
        const int screenWidth = g_ScreenW;
        const int screenHeight = g_ScreenH;
        m_unk_C4 = g_sceneManager->m_sceneCollisionManager->getRayFromScreenCoordinates(
            glitch::core::position2d<int>(screenWidth / 2, screenHeight / 2), static_cast<glitch::scene::ICameraSceneNode *>(CLevel::GetLevel()->m_gameCamera->m_unk_20C));
        const float range = GetCurrentWeaponComponent()->m_componentWeapon->m_unk_4 == WEAPON_TYPE_SNIPER ? SNIPER_RANGE : WEAPON_RANGE;
        glitch::core::vector3df direction = m_unk_C4.end - m_unk_C4.start;
        direction.normalize();
        direction *= range;
        m_unk_C4.end = m_unk_C4.start + direction;
        m_unk_DC = CZonesManager::GetInstance()->m_unk_0;

        // the ray of the camera starts at the plane of the player
        CGameObject *player = CLevel::GetLevel()->GetPlayer();
        const glitch::core::plane3df plane(player->m_unk_58, player->m_unk_A8);
        glitch::core::vector3df intersection;
        if (plane.getIntersectionWithLimitedLine(m_unk_C4.start, m_unk_C4.end, intersection)) {
            m_unk_DC = m_unk_DC->CheckChangedZone(m_unk_C4.start, intersection, NULL);
            m_unk_C4.start = intersection;
        }
        GetAimRay(m_unk_A8, m_unk_C0);
    }

    if (!MpManager::GetInstance()->IsMultiplayerGame() && !CLevel::GetLevel()->GetPlayerComponent()->IsAiming())
        m_unk_4C.Reset();
    else if (isWideSearch)
        AcquireTarget(m_unk_A8, m_unk_104, m_unk_160, radius, m_unk_C0);
    else
        AcquireTarget(m_unk_C4, m_unk_4C, m_unk_160, radius, m_unk_DC);

    m_unk_1BC = m_unk_C4;
    if (m_unk_4C.m_unk_0) {
        const glitch::core::vector3df aimDirection = (m_unk_A8.end - m_unk_A8.start).normalize();
        if (aimDirection.dotProduct((m_unk_4C.m_unk_8 - m_unk_A8.start).normalize()) < 0.5f)
            m_unk_4C.Reset();
        if (m_unk_4C.m_unk_0) {
            const MpPlayer *player = MpManager::GetInstance()->GetMpPlayer(m_unk_4C.m_unk_0);
            const CActorsCollisionComponent *collision = m_unk_4C.m_unk_0->m_actorsCollisionComponent;
            const bool isFriendly = m_unk_4C.m_unk_0->m_targetableComponent->IsFriendly();
            const bool isNonHuman = m_unk_4C.m_unk_0->m_targetableComponent->IsNonHumanEnemy();
            if (isFriendly)
                CLevel::GetLevel()->GetPlayerComponent()->m_unk_414 = true;
            if ((collision || player) && !isFriendly && !isNonHuman) {
                m_unk_104 = m_unk_4C;
                m_unk_1BC.end = m_unk_104.m_unk_8;
            }
        }
    }

    if (m_unk_104.m_unk_0 && !CLevel::GetLevel()->GetPlayerComponent()->IsAiming() && !MpManager::GetInstance()->IsMultiplayerGame())
        ReleaseTarget();
    if (!isWideSearch) {
        if (!m_unk_4C.m_unk_0 && m_unk_104.m_unk_0 && m_unk_104.m_unk_0->IsDead()) {
            if (m_unk_216)
                m_unk_215 = false;
            ReleaseTarget();
        }
        m_unk_1D4 = m_unk_4C.m_unk_0 != NULL;
    }

    if (!m_unk_4C.m_unk_0 && m_unk_104.m_unk_0) {
        Capsule ray;
        ray.SetLine(m_unk_1BC);
        ray.m_unk_18 = 0.0f;
        m_unk_104.m_unk_0->CheckCollisionWithRay(ray, m_unk_104, true);
        m_unk_1BC.end = m_unk_104.m_unk_2C;
    }
    if (!m_unk_4C.m_unk_0 && m_unk_104.m_unk_0) {
        Capsule ray;
        ray.m_unk_18 = CBulletTime::GetInstance()->IsActive() ? LOCK_RADIUS_BULLET_TIME : LOCK_RADIUS;
        ray.SetLine(m_unk_C4);
        TTarget target;
        if (!m_unk_104.m_unk_0->CheckCollisionWithRay(ray, target, false))
            ReleaseTarget();
    }
    if (!m_unk_4C.m_unk_0 && m_unk_104.m_unk_0) {
        if (CLevel::GetLevel()->VisibilityCheck(glitch::core::vector3df(m_unk_1BC.start), m_unk_DC, glitch::core::vector3df(m_unk_1BC.end), m_unk_104.m_unk_0->m_unk_CC, true, true))
            ReleaseTarget();
    }
    if (!m_unk_4C.m_unk_0 && m_unk_104.m_unk_0) {
        const glitch::core::vector3df aimDirection = (m_unk_A8.end - m_unk_A8.start).normalize();
        if (aimDirection.dotProduct((m_unk_104.m_unk_8 - m_unk_A8.start).normalize()) < 0.5f)
            ReleaseTarget();
    }

    if (AimAssist())
        m_unk_1D8 = m_unk_1BC.end;
    else
        m_unk_1D8 = m_unk_C4.end;

    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    PlayerComponent *playerComponent = CLevel::GetLevel()->GetPlayerComponent();
    if (m_unk_104.m_unk_0 && playerComponent->m_unk_11C > 1 && AimAssist()) {
        glitch::core::vector3df offset = m_unk_104.m_unk_20 - player->m_unk_58;
        const float distance = offset.getLength();
        float shoulderAngle = 0.0f;
        if (distance > 0.0f)
            shoulderAngle = 1750.0f / distance;
        {
            const float limit = Application::GetInstance()->m_unk_74 * AIM_ASSIST_SPEED;
            const float yaw = static_cast<float>(-90.0 - glitch::core::vector2df(offset.X, offset.Y).getAngle());
            const float minimum = -limit;
            float angle = yaw + shoulderAngle - playerComponent->GetAimYaw();
            while (angle >= 180.0f)
                angle -= 360.0f;
            while (angle < -180.0f)
                angle += 360.0f;
            playerComponent->RotateAimYawOffset(std::min(limit, std::max(angle, minimum)));
        }
        {
            const float limit = Application::GetInstance()->m_unk_74 * AIM_ASSIST_SPEED;
            offset.Z -= player->GetHeight();
            if (m_unk_104.m_unk_48 != 1)
                offset.Z += 20.0f;
            const float pitch = static_cast<float>(atan2(static_cast<double>(offset.Z), static_cast<double>(sqrtf(offset.X * offset.X + offset.Y * offset.Y))) * RADIANS_TO_DEGREES);
            const float minimum = -limit;
            float angle = pitch - playerComponent->GetAimPitch();
            while (angle >= 180.0f)
                angle -= 360.0f;
            while (angle < -180.0f)
                angle += 360.0f;
            playerComponent->RotAimPitch(std::min(limit, std::max(angle, minimum)));
        }
    }

    int x;
    int y;
    CLevel::GetLevel()->GetScreenCoordinatesFrom3DPosition(m_unk_1D8, x, y);
    const glitch::core::vector2df screenPosition(static_cast<float>(x), static_cast<float>(y));
    if (!isWideSearch) {
        if (m_unk_104.m_unk_0)
            m_unk_1E4.smooth(screenPosition, Application::GetInstance()->m_unk_70, 0.5f, 500);
        else
            m_unk_1E4.smooth(screenPosition, Application::GetInstance()->m_unk_70, 0.6f, 500);
    }

    if (!m_unk_4C.m_unk_0 && !m_unk_104.m_unk_0 && radius == 0.0f) {
        if (CLevel::GetLevel()->GetPlayerComponent()->ControlMovementActive())
            m_unk_215 = true;
        else if (!m_unk_215)
            return;
        if (AimAssist() && CLevel::GetLevel()->GetPlayerComponent()->IsAiming())
            AcquireTarget(CBulletTime::GetInstance()->IsActive() ? LOCK_RADIUS_BULLET_TIME : LOCK_RADIUS);
    }
}

void CWeaponManager::AutoTurnPlayerToEnemy()
{
    if (!AimAssist())
        return;

    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    glitch::core::vector3df targetPosition;
    int targetDistance;
    if (m_unk_104.m_unk_0) {
        CGameObject *target = m_unk_104.m_unk_0;
        CSoldierAIComponent *soldier = static_cast<CSoldierAIComponent *>(target->GetComponent(COMPONENT_SOLDIER_AI));
        if (soldier)
            targetPosition = soldier->m_unk_58->getAbsolutePosition();
        else
            targetPosition = target->m_unk_58 + glitch::core::vector3df(0.0f, 0.0f, target->GetHeight() * 0.8f);
        targetDistance = 10;
    } else {
        CZonesManager *zones = CZonesManager::GetInstance();
        CGameObject *target = NULL;
        targetDistance = INT_MAX;
        targetPosition.set(0.0f, 0.0f, 0.0f);
        for (std::vector<CZone *>::iterator it = zones->m_unk_24.begin(); it != zones->m_unk_24.end(); ++it) {
            CZone *zone = *it;
            if (zone->m_unk_8C <= 0)
                continue;
            for (std::vector<CGameObject *>::iterator object = zone->m_unk_54.begin(); object != zone->m_unk_54.end(); ++object) {
                CGameObject *enemy = *object;
                if (enemy == player || !enemy->IsVisible() || enemy->IsDead())
                    continue;

                glitch::core::vector3df position;
                if (MpManager::GetInstance()->IsMultiplayerGame() && MpManager::GetInstance()->m_unk_1C) {
                    const MpPlayer *ownPlayer = MpManager::GetInstance()->GetMpPlayer(CLevel::GetLevel()->GetPlayer());
                    const MpPlayer *otherPlayer = MpManager::GetInstance()->GetMpPlayer(enemy);
                    if (!otherPlayer || !otherPlayer->m_gameObject->m_unk_13C)
                        continue;
                    if (MpManager::GetInstance()->IsTeamGame() && ownPlayer->m_unk_18 == otherPlayer->m_unk_18)
                        continue;
                    position = enemy->m_unk_58 + glitch::core::vector3df(0.0f, 0.0f, enemy->GetHeight() * 0.8f);
                } else {
                    CSoldierAIComponent *soldier = static_cast<CSoldierAIComponent *>(enemy->GetComponent(COMPONENT_SOLDIER_AI));
                    if (!soldier || !soldier->IsEnemy(m_unk_3C->GetTeam()))
                        continue;
                    position = soldier->m_unk_58->getAbsolutePosition();
                }
                const glitch::core::vector3df aimDirection = (m_unk_A8.end - m_unk_A8.start).normalize();
                if (aimDirection.dotProduct((position - m_unk_A8.start).normalize()) < 0.5f)
                    continue;

                int x = 0;
                int y = 0;
                if (!CLevel::GetLevel()->GetScreenCoordinatesFrom3DPosition(position, x, y))
                    continue;
                if (x < 40 || y < 10 || x > g_ScreenW - 40 || y > g_ScreenH - 10)
                    continue;
                const int distance = (x - 240) * (x - 240) + (y - 160) * (y - 160);
                if (distance >= targetDistance)
                    continue;
                const glitch::core::vector3df eyes = player->m_unk_58 + glitch::core::vector3df(0.0f, 0.0f, player->GetHeight());
                if (CLevel::GetLevel()->VisibilityCheck(eyes, player->m_unk_CC, glitch::core::vector3df(position), enemy->m_unk_CC, true, true)) {
                    targetPosition = position;
                    target = enemy;
                    targetDistance = distance;
                }
            }
        }
        if (!target)
            return;
    }

    PlayerComponent *playerComponent = CLevel::GetLevel()->GetPlayerComponent();
    player = CLevel::GetLevel()->GetPlayer();
    const glitch::core::vector3df position(targetPosition.X, targetPosition.Y, targetPosition.Z - player->GetHeight());
    const float distance = sqrtf(static_cast<float>(targetDistance));
    const glitch::core::vector2df direction(position.X - player->m_unk_58.X, position.Y - player->m_unk_58.Y);
    float angle = static_cast<float>(-90.0 - direction.getAngle()) - player->m_unk_64.Z;
    while (angle >= 180.0f)
        angle -= 360.0f;
    while (angle < -180.0f)
        angle += 360.0f;
    playerComponent->RotateCameraTo(angle, distance / 660.0f);
    playerComponent->PitchTo(position, static_cast<int>(distance / 1.6f));
}

bool CWeaponManager::AimAssist() const
{
    if (!CGameSettings::Singleton)
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
    if (!CGameSettings::Singleton->m_unk_1F)
        return false;

    CWeaponComponent *weapon = 0;
    if (m_unk_34)
        weapon = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
    if (weapon->m_componentWeapon->m_unk_4 == 5)
        return false;

    if (!MpManager::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                    "../../src/MultiplayerManager/MpManager.h");
    }
    if (!MpManager::Singleton->IsMultiplayerGame())
        return true;

    if (!MpManager::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                    "../../src/MultiplayerManager/MpManager.h");
    }
    return MpManager::Singleton->m_unk_1C != 0;
}

void CWeaponManager::InitMPWeapons(bool fullAmmo, bool)
{
    m_unk_239 = false;
    ClearAllWeapons();
    for (int slot = 0; slot < 2; ++slot) {
        const int weaponId = (&MpProfile::GetInstance()->m_unk_14)[slot];
        if (weaponId > 0) {
            PickUpWeapon(weaponId, false);
        } else if (slot == 0) {
            MpProfile::GetInstance()->m_unk_14 = WEAPON_DEFAULT_PRIMARY_MP;
            PickUpWeapon(MpProfile::GetInstance()->m_unk_14, false);
        } else {
            MpProfile::GetInstance()->m_unk_18 = WEAPON_DEFAULT;
            PickUpWeapon(MpProfile::GetInstance()->m_unk_18, false);
        }
    }

    HUD->SniperZoomOut();
    HUD->EnableSniperMode(false);
    m_unk_38 = NULL;
    m_unk_34 = m_unk_28.back();
    m_unk_34->SetVisible(true);
    AttachCurrentWeaponToPlayer();
    CGameProgress::GetInstance()->m_upgradesManager.m_bulletsManager->GetPremiumAmmoCountForWeapon(0x33bd);
    RestoreLoadedAmmoFromAllWeapons();

    if (fullAmmo) {
        memset(m_unk_0, 0, sizeof(m_unk_0));
        for (int i = 0; i != m_unk_28.size(); ++i) {
            CWeaponComponent *weapon = GetWeaponComponent(i);
            if (HasLimitedMpAmmo(weapon->GetWeaponID())) {
                const int amount = std::min(30, weapon->GetClipSize());
                const int premiumAmmo = CGameProgress::GetInstance()->m_upgradesManager.m_bulletsManager->GetPremiumAmmoCountForWeapon(weapon->GetWeaponID());
                if (premiumAmmo > amount)
                    m_unk_0[weapon->m_componentWeapon->m_unk_48] = 0;
                else
                    m_unk_0[weapon->m_componentWeapon->m_unk_48] = amount - premiumAmmo;
            } else {
                m_unk_0[weapon->m_componentWeapon->m_unk_48] = weapon->GetClipSize() * 4;
            }
        }
    } else {
        memset(m_unk_0, 0, sizeof(m_unk_0));
        for (int i = 0; i != m_unk_28.size(); ++i) {
            CWeaponComponent *weapon = GetWeaponComponent(i);
            if (HasLimitedMpAmmo(weapon->GetWeaponID())) {
                const int amount = std::min(30, weapon->GetClipSize());
                const int premiumAmmo = CGameProgress::GetInstance()->m_upgradesManager.m_bulletsManager->GetPremiumAmmoCountForWeapon(weapon->GetWeaponID());
                if (premiumAmmo > amount)
                    m_unk_0[weapon->m_componentWeapon->m_unk_48] = 0;
                else
                    m_unk_0[weapon->m_componentWeapon->m_unk_48] = amount - premiumAmmo;
            } else {
                m_unk_0[weapon->m_componentWeapon->m_unk_48] = weapon->GetClipSize() * 2;
            }
        }
    }
    for (std::vector<CGameObject *>::iterator it = m_unk_28.begin(); it != m_unk_28.end(); ++it)
        ReloadWeapon(*it);

    CLevel::GetLevel()->GetPlayer()->m_playerAnimationComponent->SetCurrentWeaponAnimationGroup(
        CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent()->m_componentWeapon->m_unk_8);
    const int weaponId = m_unk_34->m_unk_7C;
    MpManager::GetInstance()->MP_AddSwapWeaponMessage(MpManager::GetInstance()->m_unk_4, weaponId);

    if (HUD) {
        static_cast<WeaponSwitcher *>(HUD->GetWeaponSwitcher())->UpdateInstantly();
        const bool isSniper = GetCurrentWeaponComponent()->m_componentWeapon->m_unk_4 == WEAPON_TYPE_SNIPER;
        HUD->EnableSniperMode(isSniper);
    }
}

void CWeaponManager::InitNodes()
{
    if (!m_unk_3C || m_unk_40)
        return;

    m_unk_40 = m_unk_3C->GetSceneNode()->getSceneNodeFromUID("Bip01_Prop1-node");
    m_unk_44 = m_unk_3C->GetSceneNode()->getSceneNodeFromUID("Bip01_Prop2-node");
    if (CLevel::GetLevel()->GetPlayer()->m_playerAnimationComponent->m_unk_1A0 != 7) {
        const int animationGroup = GetCurrentWeaponComponent()->m_componentWeapon->m_unk_8;
        CLevel::GetLevel()->GetPlayer()->m_playerAnimationComponent->SetCurrentWeaponAnimationGroup(animationGroup);
    }
    if (m_unk_40)
        m_unk_40->getParent()->getUID();
    AttachCurrentWeaponToPlayer();
}

void CWeaponManager::SaveLoad(CMemoryStream *stream)
{
    ClearAllWeapons();
    int count = 0;
    stream->Read(count);
    for (int i = 0; i != count; ++i) {
        int weaponId = 0;
        int ammo = 0;
        stream->Read(weaponId);
        stream->Read(ammo);
        PickUpWeapon(weaponId, false);
        CWeaponComponent *weapon = static_cast<CWeaponComponent *>(m_unk_28.back()->GetComponent(COMPONENT_WEAPON));
        const int type = weapon->m_componentWeapon->m_unk_48;
        if (CGameProgress::GetInstance()->m_upgradesManager.m_bulletsManager->HasExplosiveBullets(type))
            m_unk_0[type] += ammo;
        else
            weapon->SetAmmo(ammo);
    }
    if (CGameProgress::GetInstance()->m_upgradesManager.IsItemUnlocked(UPGRADE_EXTRA_WEAPON, 0))
        PickUpWeapon(EXTRA_WEAPON_ID, false);

    int currentType = 0;
    stream->Read(currentType);
    m_unk_34 = GetWeaponObjectFromType(currentType);
    if (!m_unk_34)
        m_unk_34 = m_unk_28.front();
    AttachCurrentWeaponToPlayer();
    m_unk_34->SetVisible(true);
    m_unk_217 = false;

    if (HUD) {
        static_cast<WeaponSwitcher *>(HUD->GetWeaponSwitcher())->UpdateInstantly();
        const int weaponId = GetCurrentWeaponID();
        static_cast<WeaponSwitcher *>(HUD->GetWeaponSwitcher())->SwitchTo(weaponId);
        const bool isSniper = GetCurrentWeaponComponent()->m_componentWeapon->m_unk_4 == WEAPON_TYPE_SNIPER;
        HUD->EnableSniperMode(isSniper);
    }
    const int animationGroup = GetCurrentWeaponComponent()->m_componentWeapon->m_unk_8;
    CLevel::GetLevel()->GetPlayer()->m_playerAnimationComponent->SetCurrentWeaponAnimationGroup(animationGroup);

    for (int i = 0; i != AMMO_TYPE_COUNT; ++i)
        stream->Read(m_unk_0[i]);
}

void CWeaponManager::SwitchWeapon()
{
    if (m_unk_38)
        ChangeCurrentWeapon(m_unk_38);
}

void CWeaponManager::ChangeCurrentWeapon(CGameObject *weapon)
{
    m_unk_34->SetVisible(false);
    if (m_unk_34 && m_unk_34->GetComponent(COMPONENT_WEAPON)) {
        if (GetCurrentWeaponComponent()->ShootSoundLoops())
            GetCurrentWeaponComponent()->StopPlayingShootSound(true);
    }
    if (GetCurrentWeaponComponent()->m_componentWeapon->m_unk_4 == WEAPON_TYPE_SNIPER)
        HUD->SniperZoomOut();

    m_unk_34 = weapon;
    if (weapon && weapon->GetComponent(COMPONENT_WEAPON)) {
        if (GetCurrentWeaponComponent()->ShootSoundLoops())
            GetCurrentWeaponComponent()->StopPlayingShootSound(true);
    }

    const int weaponId = GetCurrentWeaponComponent()->GetWeaponID();
    static_cast<WeaponSwitcher *>(HUD->GetWeaponSwitcher())->SwitchTo(weaponId);
    const bool isSniper = GetCurrentWeaponComponent()->m_componentWeapon->m_unk_4 == WEAPON_TYPE_SNIPER;
    HUD->EnableSniperMode(isSniper);
    AttachCurrentWeaponToPlayer();
    m_unk_34->SetVisible(true);
    m_unk_217 = false;
}

void CWeaponManager::OnLevelStart()
{
    m_unk_239 = false;
    ClearAllWeapons();
    memset(m_unk_0, 0, sizeof(m_unk_0));

    static_cast<WeaponSwitcher *>(static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())->Init(this);

    if (!MpManager::GetInstance()->IsMultiplayerGame())
    {
        std::vector<int> weaponIds;
        for (std::vector<CContainerWeapon>::iterator weapon = CLevel::GetLevel()->m_componentLevelProperties->m_unk_38.begin();
             weapon != CLevel::GetLevel()->m_componentLevelProperties->m_unk_38.end(); ++weapon)
            weaponIds.push_back(weapon->m_unk_0);

        if (CGameProgress::GetInstance()->m_upgradesManager.IsItemUnlocked(UPGRADE_EXTRA_WEAPON, 0))
            weaponIds.push_back(EXTRA_WEAPON_ID);
        InitWeapons(weaponIds);

        std::vector<std::pair<int, int> > ammo;
        for (unsigned int i = 0; i != CLevel::GetLevel()->m_componentLevelProperties->m_unk_44[0].m_unk_0.size(); ++i)
        {
            const int count = CLevel::GetLevel()->m_componentLevelProperties->m_unk_44[0].m_unk_0[i].m_unk_4;
            const int category = CLevel::GetLevel()->m_componentLevelProperties->m_unk_44[0].m_unk_0[i].m_unk_0;
            std::pair<int, int> entry;
            entry.second = count;
            entry.first = category;
            ammo.push_back(entry);
        }
        InitAmmo(ammo);

        if (FlashManager::GetInstance() && static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud()) && static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())
            static_cast<WeaponSwitcher *>(static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())->UpdateInstantly();
    }

    m_unk_21C = 0;
    m_unk_220 = 1.0f;
    m_unk_1E4.m_value = glitch::core::vector2df(static_cast<float>(g_ScreenW / 2), static_cast<float>(g_ScreenH / 2));
    m_unk_1E4.m_samples.clear();
    m_unk_239 = false;
}

void CWeaponManager::InitWeapons(const std::vector<int> &weaponIds)
{
    m_unk_239 = false;
    for (std::vector<int>::const_iterator it = weaponIds.begin(); it != weaponIds.end(); ++it)
        PickUpWeapon(*it, false);

    if (m_unk_28.empty() && MpManager::GetInstance() && !MpManager::Singleton->IsMultiplayerGame()) {
        PickUpWeapon(WEAPON_DEFAULT, false);
        m_unk_0[1] += 20;
    }
    m_unk_34 = m_unk_28.front();
    m_unk_38 = NULL;
    for (std::vector<CGameObject *>::iterator it = m_unk_28.begin(); it != m_unk_28.end(); ++it) {
        if (*it == m_unk_34)
            (*it)->SetVisible(true);
        else
            (*it)->SetVisible(false);
    }
    if (FlashManager::GetInstance() && HUD && HUD->GetWeaponSwitcher())
        static_cast<WeaponSwitcher *>(HUD->GetWeaponSwitcher())->UpdateInstantly();
}

void CWeaponManager::WeaponsCheat()
{
    ClearAllWeapons();
    PickUpWeapon(WEAPON_DEFAULT, false);
    PickUpWeapon(0x13a3, false);
    PickUpWeapon(0x2382, false);
    PickUpWeapon(0x23a0, false);
    PickUpWeapon(EXTRA_WEAPON_ID, false);

    for (int i = 0; i != AMMO_TYPE_COUNT; ++i)
        m_unk_0[i] += 100;
    for (std::vector<CGameObject *>::iterator it = m_unk_28.begin(); it != m_unk_28.end(); ++it)
        ReloadWeapon(*it);
    m_unk_34 = m_unk_28.front();
    m_unk_38 = NULL;
    m_unk_238 = true;
}

void CWeaponManager::AddWeaponsAndAmmoFromWeaponsState(WeaponsState state)
{
    for (std::vector<int>::const_iterator it = state.m_unk_0.begin(); it != state.m_unk_0.end(); ++it)
        PickUpWeapon(*it, false);

    for (int i = 0; i != AMMO_TYPE_COUNT; ++i)
        m_unk_0[i] += state.m_unk_C[i];
}

void CWeaponManager::PickUpWeapon(int weaponId, bool dropCurrent)
{
    if (GetWeaponObjectFromID(weaponId))
        return;

    CGameObject *newWeapon = NULL;
    newWeapon = CLevel::GetLevel()->m_gameObjectManager->CreateObjectFromLibrary(weaponId, NULL, NULL);
    if (!newWeapon)
        return;

    CWeaponComponent *newComponent = GetWeaponOf(newWeapon);
    newComponent->Init();
    ReloadWeapon(newWeapon);

    CGameObject *currentWeapon = GetWeaponObjectFromType(newComponent->m_componentWeapon->m_unk_4);
    if (currentWeapon)
    {
        CWeaponComponent *currentComponent = GetWeaponOf(currentWeapon);
        if (dropCurrent)
        {
            const int pickupId = currentComponent->m_componentWeapon->m_unk_60;
            CGameObject *pickup = CLevel::GetLevel()->GetElementById(pickupId, true, true);
            if (!pickup)
                return;
            pickup->Init(NULL);
            static_cast<CPickableComponent *>(pickup->GetComponent(COMPONENT_PICKABLE))->m_unk_24 = 0;
            pickup->SetPosition(CLevel::GetLevel()->GetPlayer()->m_unk_58);
            pickup->SetRotation(glitch::core::vector3df(0.0f, 0.0f, static_cast<float>(random(0, 360))));
        }
        RestoreLoadedAmmo(currentComponent);
        ReplaceWeapon(currentWeapon, newWeapon);
    }
    else if (m_unk_28.empty() ||
             GetWeaponOf(m_unk_28.back())->m_componentWeapon->m_unk_4 < newComponent->m_componentWeapon->m_unk_4)
    {
        m_unk_28.push_back(newWeapon);
    }
    else
    {
        // the weapons are sorted by their type
        for (std::vector<CGameObject *>::iterator position = m_unk_28.begin(); position != m_unk_28.end(); ++position)
        {
            if (GetWeaponOf(*position)->m_componentWeapon->m_unk_4 > newComponent->m_componentWeapon->m_unk_4)
            {
                m_unk_28.insert(position, newWeapon);
                break;
            }
        }
    }
    if (FlashManager::GetInstance() && static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud()) && static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())
        static_cast<WeaponSwitcher *>(static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())->UpdateInstantly();
}

void CWeaponManager::PickUpWeaponMP(int weaponId)
{
    if (GetWeaponObjectFromID(weaponId))
        return;
    CGameObject *newWeapon = CLevel::GetLevel()->m_gameObjectManager->CreateObjectFromLibrary(weaponId, NULL, NULL);
    if (!newWeapon)
        return;
    static_cast<CWeaponComponent *>(newWeapon->GetComponent(COMPONENT_WEAPON))->Init();
    ReloadWeapon(newWeapon);

    // a player carries one pistol and one large weapon
    const bool isLargeWeapon = weaponId != WEAPON_DEFAULT && weaponId != 0x239e && weaponId != 0x23c4 && weaponId != 0x13a1
        && weaponId != 0x238e && weaponId != 0x23c2 && weaponId != 0x238f && weaponId != 0x23c3;
    const int count = m_unk_28.size();
    for (int i = 0; i != count; ++i) {
        const int type = m_unk_28[i]->m_unk_7C;
        if ((isLargeWeapon && type != WEAPON_DEFAULT && type != 0x239e && type != 0x23c4 && type != 0x13a1 && type != 0x238e && type != 0x23c2 && type != 0x238f && type != 0x23c3)
            || (!isLargeWeapon && (type == WEAPON_DEFAULT || type == 0x239e || type == 0x23c4 || type == 0x13a1 || type == 0x238e || type == 0x23c2 || type == 0x238f || type == 0x23c3))) {
            RestoreLoadedAmmo(static_cast<CWeaponComponent *>(m_unk_28[i]->GetComponent(COMPONENT_WEAPON)));
            ReplaceWeapon(m_unk_28[i], newWeapon);
            if (GetCurrentWeaponComponent()->GetWeaponID() == weaponId) {
                if (CLevel::GetLevel()->m_unk_71)
                    HUD->SniperZoomOut();
                const bool isSniper = GetCurrentWeaponComponent()->m_componentWeapon->m_unk_4 == WEAPON_TYPE_SNIPER;
                HUD->EnableSniperMode(isSniper);
                MpManager::GetInstance()->MP_AddSwapWeaponMessage(MpManager::GetInstance()->m_unk_4, weaponId);
            }
            if (FlashManager::GetInstance() && HUD && HUD->GetWeaponSwitcher())
        static_cast<WeaponSwitcher *>(HUD->GetWeaponSwitcher())->UpdateInstantly();
            return;
        }
    }
}

void CWeaponManager::ReplaceWeapon(CGameObject *oldWeapon, CGameObject *newWeapon)
{
    std::vector<CGameObject *>::iterator it = std::find(m_unk_28.begin(), m_unk_28.end(), oldWeapon);
    if (it == m_unk_28.end())
        return;
    if (m_unk_34 == *it) {
        m_unk_34 = newWeapon;
        newWeapon->SetVisible(true);
        AttachCurrentWeaponToPlayer();
    }
    CWeaponComponent *weapon = static_cast<CWeaponComponent *>((*it)->GetComponent(COMPONENT_WEAPON));
    if (weapon && weapon->ShootSoundLoops())
        weapon->StopPlayingShootSound(true);
    if (*it) {
        delete *it;
        *it = NULL;
    }
    *it = newWeapon;
    m_unk_38 = m_unk_34;
}

void CWeaponManager::AttachCurrentWeaponToPlayer()
{
    if (!m_unk_34)
        return;

    CWeaponComponent *weapon = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
    if (!weapon || !m_unk_40)
        return;

    m_unk_40->addChild(weapon->m_unk_34);
    if (weapon->m_componentWeapon->m_unk_C && m_unk_44)
        m_unk_44->addChild(weapon->m_unk_38);
}

void CWeaponManager::SetWeaponVisible(bool visible)
{
    IComponent *component = 0;
    if (m_unk_34)
        component = m_unk_34->GetComponent(0x1e);
    component->SetVisible(visible);
}

int CWeaponManager::GetLoadedAmmo() const
{
    return GetCurrentWeaponComponent()->m_ammo;
}

void CWeaponManager::ShootOnce()
{
    if (!GetCurrentWeaponComponent()->m_ammo) {
        if (!HasAnyAmmo())
            RequestWeaponChangeWhenOutOfAmmo();
        else if (GetNotLoadedAmmo())
            RequestReloadWeapon();
        return;
    }
    Shoot();
}

void CWeaponManager::RequestReloadWeapon()
{
    CWeaponComponent *weapon = GetCurrentWeaponComponent();
    if (weapon->m_ammo >= weapon->GetClipSize() || !GetNotLoadedAmmo())
        return;
    if (GetCurrentWeaponComponent()->m_componentWeapon->m_unk_4 == WEAPON_TYPE_SNIPER)
        HUD->SniperZoomOut();
    CLevel::GetLevel()->GetPlayerComponent()->RequestReloadAnimation(true);
    if (!m_unk_218)
        weapon->PlayReloadSound();
    m_unk_48 = false;
    m_unk_218 = true;
    StopShooting(false);
}

int CWeaponManager::GetNotLoadedAmmo() const
{
    const int premiumAmmo = CGameProgress::GetInstance()->m_upgradesManager.m_bulletsManager->GetPremiumAmmoCountForWeapon(GetCurrentWeaponComponent()->GetWeaponID());
    if (CGameSettings::GetInstance()->m_unk_15 && !MpManager::GetInstance()->IsMultiplayerGame())
        return UNLIMITED_AMMO;

    CBulletsManager *bullets = CGameProgress::GetInstance()->m_upgradesManager.m_bulletsManager;
    const int type = GetCurrentWeaponComponent()->m_componentWeapon->m_unk_48;
    if (bullets->HasExplosiveBullets(type)) {
        int ammo = bullets->GetExplosiveBulletCount(type) - GetLoadedAmmo();
        if (ammo < 0) {
            GetCurrentWeaponComponent()->SetAmmo(ammo + GetLoadedAmmo());
            ammo = 0;
        }
        return ammo;
    }
    return m_unk_0[type] + premiumAmmo;
}

void CWeaponManager::SetNotLoadedAmmo(int amount)
{
    m_unk_0[GetCurrentWeaponComponent()->m_componentWeapon->m_unk_48] = amount;
}

void CWeaponManager::ShowLeftWeapon(bool isVisible)
{
    if (GetCurrentWeaponComponent()->m_componentWeapon->m_unk_C)
        GetCurrentWeaponComponent()->ShowLeftWeapon(isVisible);
}

void CWeaponManager::Shoot()
{
    if (!m_unk_214 && GetCurrentWeaponComponent()->m_ammo) {
        CGameObject *player = CLevel::GetLevel()->GetPlayer();
        CLevel::GetLevel()->GetPlayerComponent();
        glitch::core::line3df ray(m_unk_A8.start, m_unk_1BC.end);
        CZone *zone = m_unk_C0;
        if (!m_unk_4C.m_unk_0) {
            glitch::core::vector3df position;
            glitch::core::triangle3df triangle;
            ECollisionTypes type;
            if (CLevel::GetLevel()->CollisionCheck(glitch::core::vector3df(m_unk_C4.start), CLevel::GetLevel()->GetZonesManager()->m_unk_0, glitch::core::vector3df(m_unk_C4.end), position, triangle, type, true))
                ray.end = position;
        }

        const float range = GetCurrentWeaponComponent()->m_componentWeapon->m_unk_4 == WEAPON_TYPE_SNIPER ? SNIPER_RANGE : WEAPON_RANGE;
        glitch::core::vector3df direction = ray.end - ray.start;
        direction.normalize();
        direction *= range;
        ray.end = ray.start + direction;
        GetCurrentWeaponComponent()->m_gameObject = player;
        GetCurrentWeaponComponent()->Shoot(ray, zone);
        m_unk_21C %= GetCurrentWeaponComponent()->GetFireRate(CBulletTime::GetInstance()->IsActive());
        m_unk_220 += GetCurrentWeaponComponent()->m_componentWeapon->m_unk_38;
    }
}

void CWeaponManager::GetAimRay(glitch::core::line3df &ray, CZone *&zone)
{
    const float range = GetCurrentWeaponComponent()->m_componentWeapon->m_unk_4 == WEAPON_TYPE_SNIPER ? SNIPER_RANGE : WEAPON_RANGE;
    ray.start = GetCurrentWeaponComponent()->GetMuzzleNode()->getAbsolutePosition();
    ray.end = ray.start + CLevel::GetLevel()->GetPlayerComponent()->GetAimVector() * range;

    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    glitch::core::vector3df direction = ray.end - ray.start;
    direction.normalize();
    const glitch::core::vector2df horizontal(direction.X, direction.Y);
    const glitch::core::vector2df playerPosition(player->m_unk_58.X, player->m_unk_58.Y);
    const float radius = player->GetRadius();
    const glitch::core::vector2df offset = glitch::core::vector2df(ray.start.X, ray.start.Y) - playerPosition;
    const float distance = std::max(0.0f, offset.getLength() - radius + 5.0f);
    ray.start -= direction * distance * (1.0f / horizontal.getLength());

    player = CLevel::GetLevel()->GetPlayer();
    zone = player->m_unk_CC->CheckChangedZone(player->m_unk_58 + glitch::core::vector3df(0.0f, 0.0f, 10.0f), ray.start, NULL);
}

void CWeaponManager::InitAmmo(std::vector<std::pair<int, int> > ammo)
{
    for (std::vector<std::pair<int, int> >::iterator it = ammo.begin(); it != ammo.end(); ++it)
        m_unk_0[it->first] += it->second;

    if (!MpManager::GetInstance()->IsMultiplayerGame()) {
        for (int i = 0; i != m_unk_28.size(); ++i) {
            CWeaponComponent *weapon = GetWeaponComponent(i);
            const int minimum = weapon->GetClipSize() * 2;
            if (m_unk_0[weapon->m_componentWeapon->m_unk_48] < minimum)
                m_unk_0[weapon->m_componentWeapon->m_unk_48] = minimum;
        }
    }
    for (std::vector<CGameObject *>::iterator it = m_unk_28.begin(); it != m_unk_28.end(); ++it)
        ReloadWeapon(*it);
}

void CWeaponManager::ReloadWeapon(CGameObject *weapon)
{
    if (m_unk_34 && m_unk_34->GetComponent(COMPONENT_WEAPON)) {
        if (GetCurrentWeaponComponent()->ShootSoundLoops())
            GetCurrentWeaponComponent()->StopPlayingShootSound(true);
    }
    CGameObject *current = m_unk_34;
    m_unk_34 = weapon;
    ReloadCurrentWeapon(0);
    m_unk_34 = current;
}

void CWeaponManager::ReloadCurrentWeapon(int amount)
{
    CWeaponComponent *weapon = GetCurrentWeaponComponent();
    const int type = weapon->m_componentWeapon->m_unk_48;
    int needed = weapon->GetClipSize() - weapon->m_ammo;
    CBulletsManager *bullets = CGameProgress::GetInstance()->m_upgradesManager.m_bulletsManager;
    const int explosiveBullets = bullets->GetExplosiveBulletCount(type);
    int premiumAmmo = bullets->GetPremiumAmmoCountForWeapon(GetCurrentWeaponID());
    m_unk_218 = false;

    if (CGameSettings::GetInstance()->m_unk_15 && !MpManager::GetInstance()->IsMultiplayerGame()) {
        if (!amount)
            amount = needed + weapon->m_ammo;
        weapon->SetAmmo(amount);
        return;
    }
    if (explosiveBullets > 0) {
        if (amount && amount + weapon->m_ammo <= weapon->GetClipSize())
            needed = amount;
        if (explosiveBullets - GetLoadedAmmo() < needed)
            needed = explosiveBullets - GetLoadedAmmo();
        weapon->SetAmmo(needed + weapon->m_ammo);
    } else if (premiumAmmo > 0) {
        if (amount && amount + weapon->m_ammo <= weapon->GetClipSize())
            needed = amount;
        if (needed > 0) {
            if (premiumAmmo > needed)
                premiumAmmo = needed;
            m_unk_0[type] -= needed - premiumAmmo;
            int missing = 0;
            if (m_unk_0[type] < 0) {
                missing = -m_unk_0[type];
                m_unk_0[type] = 0;
            }
            weapon->SetAmmo(needed + weapon->m_ammo - missing);
            weapon->SetPremiumAmmo(premiumAmmo);
            bullets->UsePremiumAmmoForWeapon(GetCurrentWeaponID(), premiumAmmo);
        }
    } else {
        if (amount && amount + weapon->m_ammo <= weapon->GetClipSize())
            needed = amount;
        m_unk_0[type] -= needed;
        int missing = 0;
        if (m_unk_0[type] < 0) {
            missing = -m_unk_0[type];
            m_unk_0[type] = 0;
        }
        weapon->SetAmmo(needed + weapon->m_ammo - missing);
    }
}

int CWeaponManager::GetCurrentWeaponFireRate(bool isBulletTime) const
{
    return GetCurrentWeaponComponent()->GetFireRate(isBulletTime);
}

bool CWeaponManager::RequestWeaponChangeWhenOutOfAmmo()
{
    int type = GetCurrentWeaponType();
    while (++type != WEAPON_TYPE_COUNT) {
        CWeaponComponent *weapon = GetWeaponComponentFromType(type);
        if (weapon && (weapon->m_ammo || m_unk_0[weapon->m_componentWeapon->m_unk_48] > 0)) {
            if (CLevel::GetLevel()->GetPlayerComponent()->m_unk_180 != PLAYER_STATE_SWITCHING_WEAPON) {
                m_unk_38 = GetWeaponObjectFromType(type);
                CLevel::GetLevel()->GetPlayerComponent()->StartChangingWeapons();
                m_unk_217 = true;
            }
            return true;
        }
    }
    for (type = 1; type != GetCurrentWeaponType(); ++type) {
        if (GetWeaponObjectFromType(type)) {
            if (CLevel::GetLevel()->GetPlayerComponent()->m_unk_180 != PLAYER_STATE_SWITCHING_WEAPON) {
                m_unk_38 = GetWeaponObjectFromType(type);
                CLevel::GetLevel()->GetPlayerComponent()->StartChangingWeapons();
                m_unk_217 = true;
            }
            return true;
        }
    }
    return false;
}

int CWeaponManager::GetCurrentWeaponType() const
{
    return GetCurrentWeaponComponent()->m_componentWeapon->m_unk_4;
}

int CWeaponManager::GetCurrentWeaponID() const
{
    return GetCurrentWeaponComponent()->GetWeaponID();
}

void CWeaponManager::RequestSwitchWeaponToType(int type)
{
    CWeaponComponent *weapon = GetWeaponComponentFromType(type);
    if (weapon)
        RequestSwitchWeapon(weapon->GetWeaponID());
}

void CWeaponManager::RequestSwitchWeapon(int weaponId)
{
    if (CLevel::GetLevel()->GetPlayerComponent()->m_unk_180 == PLAYER_STATE_SWITCHING_WEAPON) {
        static_cast<WeaponSwitcher *>(HUD->GetWeaponSwitcher())->UpdateInstantly();
        return;
    }
    m_unk_38 = GetWeaponObjectFromID(weaponId);
    if (GetCurrentWeaponComponent()->m_componentWeapon->m_unk_4 == WEAPON_TYPE_SNIPER) {
        if (CLevel::GetLevel() && CLevel::GetLevel()->GetPlayer() && !CLevel::GetLevel()->m_unk_71)
            CLevel::GetLevel()->GetPlayer()->SetVisible(true);
    }
}

int CWeaponManager::GetWeaponReloadTime()
{
    const bool isBulletTime = CBulletTime::GetInstance()->IsActive();
    CWeaponComponent *weapon = GetCurrentWeaponComponent();
    return isBulletTime ? weapon->m_componentWeapon->m_unk_24 : weapon->m_componentWeapon->m_unk_20;
}

float CWeaponManager::GetPlayerRunSpeedFactor() const
{
    const bool isBulletTime = CBulletTime::GetInstance()->IsActive();
    CWeaponComponent *weapon = GetCurrentWeaponComponent();
    return isBulletTime ? weapon->m_componentWeapon->m_unk_2C : weapon->m_componentWeapon->m_unk_28;
}

int CWeaponManager::GetWeaponAnimationGroup() const
{
    return GetCurrentWeaponComponent()->m_componentWeapon->m_unk_8;
}

void CWeaponManager::StopShooting(bool stopNow)
{
    if (GetCurrentWeaponComponent()->ShootSoundLoops())
        GetCurrentWeaponComponent()->StopPlayingShootSound(stopNow);
}

bool CWeaponManager::CurrentWeaponIsSniper() const
{
    return GetCurrentWeaponComponent()->m_componentWeapon->m_unk_4 == WEAPON_TYPE_SNIPER;
}

void CWeaponManager::SaveSave(CMemoryStream *stream)
{
    stream->Write(static_cast<int>(m_unk_28.size()));
    for (std::vector<CGameObject *>::iterator it = m_unk_28.begin(); it != m_unk_28.end(); ++it) {
        CWeaponComponent *weapon = static_cast<CWeaponComponent *>((*it)->GetComponent(COMPONENT_WEAPON));
        stream->Write(weapon->GetWeaponID());
        const int type = weapon->m_componentWeapon->m_unk_48;
        if (CGameProgress::GetInstance()->m_upgradesManager.m_bulletsManager->HasExplosiveBullets(type))
            stream->Write(0);
        else
            stream->Write(weapon->m_ammo);
    }
    stream->Write(GetCurrentWeaponComponent()->m_componentWeapon->m_unk_4);
    for (int i = 0; i != AMMO_TYPE_COUNT; ++i)
        stream->Write(m_unk_0[i]);
}

bool CWeaponManager::IsShooting() const
{
    return GetCurrentWeaponComponent()->IsShooting();
}

void CWeaponManager::PlayPumpSound()
{
    GetCurrentWeaponComponent()->PlayPumpSound();
}

bool CWeaponManager::AcquireTarget(glitch::core::line3df &ray, TTarget &target, TTarget &friendTarget, float radius, CZone *zone)
{
    target.Reset();
    friendTarget.Reset();

    Capsule capsule;
    capsule.SetLine(ray);
    capsule.m_unk_18 = radius;
    CLevel::GetLevel()->GetPlayerComponent();
    bool isHit = false;
    if (MpManager::GetInstance()->IsMultiplayerGame()) {
        const int team = MpManager::GetInstance()->GetMpPlayer(CLevel::GetLevel()->GetPlayer())->m_unk_18;
        CGameObject *player = CLevel::GetLevel()->GetPlayer();
        if (CLevel::GetLevel()->GetTargetHitByRay(target, friendTarget, capsule, player, true, team))
            isHit = target.m_unk_0 != NULL;
    } else {
        CGameObject *player = CLevel::GetLevel()->GetPlayer();
        if (CLevel::GetLevel()->GetTargetHitByRay(target, friendTarget, capsule, player, true, 0))
            isHit = target.m_unk_0 != NULL;
    }

    if (radius > 0.001f && isHit) {
        if (target.m_unk_0->m_targetableComponent->IsFriendly() || target.m_unk_0->m_targetableComponent->IsNonHumanEnemy()) {
            target.Reset();
            isHit = false;
        }
    }
    if (!isHit)
        return isHit;

    ray.end = target.m_unk_8;
    // the target must not hide itself
    CCollisionComponent *collision = static_cast<CCollisionComponent *>(target.m_unk_0->GetComponent(COMPONENT_COLLISION));
    if (collision) {
        if (collision->m_unk_50)
            collision->m_unk_50 = false;
        else
            collision = NULL;
    }
    glitch::core::vector3df position;
    glitch::core::triangle3df triangle;
    ECollisionTypes type;
    if (CLevel::GetLevel()->CollisionCheck(ray.start, zone, ray.end, position, triangle, type, true)
        && (ray.start - position).getLengthSQ() < target.m_unk_4) {
        target.m_unk_0 = NULL;
        ray.end = position;
    }
    if (collision)
        collision->m_unk_50 = true;
    return isHit;
}

void CWeaponManager::ClearAllWeapons()
{
    RestoreLoadedAmmoFromAllWeapons();
    StopAllWeaponSounds();
    for (std::vector<CGameObject *>::iterator it = m_unk_28.begin(); it != m_unk_28.end(); ++it) {
        (*it)->SetVisible(false);
        if (*it) {
            delete *it;
            *it = 0;
        }
    }
    m_unk_28.clear();
    m_unk_34 = 0;
    m_unk_38 = 0;
    m_unk_40 = 0;
    m_unk_44 = 0;
}

void CWeaponManager::RestoreLoadedAmmoFromAllWeapons()
{
    for (int i = 0; i != m_unk_28.size(); ++i)
    {
        CWeaponComponent *weapon = GetWeaponComponent(i);
        if (CGameProgress::GetInstance()->m_upgradesManager.m_bulletsManager->HasExplosiveBullets(weapon->m_componentWeapon->m_unk_48))
            continue;
        const int type = weapon->m_componentWeapon->m_unk_48;
        m_unk_0[type] = m_unk_0[type] + weapon->m_ammo - weapon->GetPremiumAmmo();
        const int premiumAmmo = weapon->GetPremiumAmmo();
        const int weaponId = weapon->GetWeaponID();
        CGameProgress::GetInstance()->m_upgradesManager.m_bulletsManager->UsePremiumAmmoForWeapon(weaponId, -premiumAmmo);
        weapon->SetAmmo(0);
        weapon->SetPremiumAmmo(0);
    }
}

int CWeaponManager::PickupAmmo(int type, int amount)
{
    m_unk_0[type] += amount;
    CGameProgress::GetInstance()->m_trophyManager.OnAmmoPickup(m_unk_0[type]);
    return amount;
}

void CWeaponManager::RestoreLoadedAmmo(CWeaponComponent *weapon)
{
    if (CGameProgress::GetInstance()->m_upgradesManager.m_bulletsManager->HasExplosiveBullets(weapon->m_componentWeapon->m_unk_48))
        return;
    const int type = weapon->m_componentWeapon->m_unk_48;
    m_unk_0[type] = m_unk_0[type] + weapon->m_ammo - weapon->GetPremiumAmmo();
    const int premiumAmmo = weapon->GetPremiumAmmo();
    const int weaponId = weapon->GetWeaponID();
    CGameProgress::GetInstance()->m_upgradesManager.m_bulletsManager->UsePremiumAmmoForWeapon(weaponId, -premiumAmmo);
    weapon->SetAmmo(0);
    weapon->SetPremiumAmmo(0);
}

CWeaponManager::~CWeaponManager()
{
}

void CWeaponManager::WeaponsState::Load(CMemoryStream *stream)
{
    Reset();
    int count = 0;
    stream->Read(count);
    m_unk_0.resize(count, 0);
    for (int i = 0; i != count; ++i)
        stream->Read(m_unk_0[i]);
    for (int i = 0; i != AMMO_TYPE_COUNT; ++i)
        stream->Read(m_unk_C[i]);
}

CWeaponManager::WeaponsState CWeaponManager::GetCurrentWeaponsState()
{
    WeaponsState state;
    for (std::vector<CGameObject *>::iterator it = m_unk_28.begin(); it != m_unk_28.end(); ++it) {
        CWeaponComponent *weapon = static_cast<CWeaponComponent *>((*it)->GetComponent(COMPONENT_WEAPON));
        state.m_unk_0.push_back(weapon->GetWeaponID());
        state.m_unk_C[weapon->m_componentWeapon->m_unk_48] += weapon->m_ammo;
    }
    for (int i = 0; i != AMMO_TYPE_COUNT; ++i)
        state.m_unk_C[i] += m_unk_0[i];
    return state;
}

CWeaponManager::CWeaponManager()
    : m_unk_34(NULL)
    , m_unk_40(NULL)
    , m_unk_44(NULL)
    , m_unk_C0(NULL)
    , m_unk_DC(NULL)
    , m_unk_214(false)
    , m_unk_215(false)
    , m_unk_217(false)
    , m_unk_218(false)
    , m_unk_21C(0)
    , m_unk_220(1.0f)
    , m_unk_224(0)
    , m_unk_228(0)
    , m_unk_22C(0)
    , m_unk_230(0)
    , m_unk_234(0)
{
    memset(m_unk_0, 0, sizeof(m_unk_0));
}

glitch::core::stringc CWeaponManager::GetWeaponFlashIconFromID(int weaponId)
{
    for (int type = 0; type < WEAPON_TYPE_COUNT; ++type)
    {
        CWeaponComponent *weapon = static_cast<CWeaponComponent *>(GetWeaponComponentFromType(type));
        if (weapon)
            if (weapon->GetWeaponID() == weaponId)
                return weapon->m_componentWeapon->m_unk_68;
    }
    return "";
}

std::vector<int> CWeaponManager::GetWeaponIDs()
{
    std::vector<int> ids;
    for (int type = 1; type < 7; ++type) {
        IComponent *component = GetWeaponComponentFromType(type);
        if (component)
            ids.push_back(static_cast<CWeaponComponent *>(component)->GetWeaponID());
    }
    return ids;
}

void CWeaponManager::WeaponsState::Save(CMemoryStream *stream)
{
    stream->Write(static_cast<int>(m_unk_0.size()));
    for (std::vector<int>::iterator it = m_unk_0.begin(); it != m_unk_0.end(); ++it)
        stream->Write(*it);
    for (int i = 0; i != AMMO_TYPE_COUNT; ++i)
        stream->Write(m_unk_C[i]);
}

bool CWeaponManager::NextWeaponIsSniper() const
{
    if (m_unk_38) {
        CWeaponComponent *component = static_cast<CWeaponComponent *>(m_unk_38->GetComponent(0x1e));
        if (component)
            return component->m_componentWeapon->m_unk_4 == 5;
    }
    return false;
}

int CWeaponManager::GetCurrentWeaponIndex() const
{
    const int count = m_unk_28.size();
    for (int i = 0; i != count; ++i) {
        if (m_unk_34 == m_unk_28[i])
            return i;
    }
    return -1;
}

int CWeaponManager::GetWeaponCount() const
{
    return m_unk_28.size();
}

CGameObject *CWeaponManager::GetWeaponObjectFromID(int id)
{
    for (int type = 0; type < 7; ++type) {
        CGameObject *weapon = GetWeaponObjectFromType(type);
        if (!weapon)
            continue;
        CWeaponComponent *component = static_cast<CWeaponComponent *>(weapon->GetComponent(0x1e));
        if (component && component->GetWeaponID() == id)
            return weapon;
    }
    return 0;
}

void CWeaponManager::StopAllWeaponSounds()
{
    for (std::vector<CGameObject *>::iterator it = m_unk_28.begin(); it != m_unk_28.end(); ++it) {
        CWeaponComponent *component = static_cast<CWeaponComponent *>((*it)->GetComponent(0x1e));
        if (component && component->ShootSoundLoops())
            component->StopPlayingShootSound(true);
    }
}

CWeaponComponent *CWeaponManager::GetCurrentWeaponComponent() const
{
    return m_unk_34 ? static_cast<CWeaponComponent *>(m_unk_34->GetComponent(COMPONENT_WEAPON)) : NULL;
}

CWeaponComponent *CWeaponManager::GetWeaponComponent(int index) const
{
    return static_cast<CWeaponComponent *>(m_unk_28[index]->GetComponent(0x1e));
}

CWeaponComponent *CWeaponManager::GetWeaponComponentFromType(int type)
{
    for (std::vector<CGameObject *>::iterator it = m_unk_28.begin(), end = m_unk_28.end(); it != end; ++it) {
        CWeaponComponent *weapon = static_cast<CWeaponComponent *>((*it)->GetComponent(COMPONENT_WEAPON));
        if (weapon && weapon->m_componentWeapon->m_unk_4 == type)
            return weapon;
    }
    return NULL;
}

CGameObject *CWeaponManager::GetWeaponObjectFromType(int type)
{
    for (std::vector<CGameObject *>::iterator it = m_unk_28.begin(), end = m_unk_28.end(); it != end; ++it) {
        CWeaponComponent *weapon = static_cast<CWeaponComponent *>((*it)->GetComponent(COMPONENT_WEAPON));
        if (weapon && weapon->m_componentWeapon->m_unk_4 == type)
            return *it;
    }
    return NULL;
}

void CWeaponManager::WeaponsState::Reset()
{
    m_unk_0.clear();
    for (int i = 0; i != AMMO_TYPE_COUNT; ++i)
        m_unk_C[i] = 0;
}

void CWeaponManager::SetNotLoadedAmmo(int type, int amount)
{
    m_unk_0[type] = amount;
}

int CWeaponManager::GetNotLoadedAmmo(int type) const
{
    return m_unk_0[type];
}

void CWeaponManager::SetPlayerObject(CGameObject *player)
{
    m_unk_3C = player;
}
