#include "game/CWeaponManager.h"
#include "Menus/HudState.h"
#include "game/CBulletTime.h"
#include "game/CComponentWeapon.h"
#include "game/CGameCamera.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CTargetableComponent.h"
#include "game/CWeaponComponent.h"
#include "game/CrosshairManager.h"
#include "game/FlashManager.h"
#include "game/PlayerAnimationComponent.h"
#include "game/PlayerComponent.h"
#include "glitch/scene/CCameraSceneNode.h"
#include <cstdio>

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
