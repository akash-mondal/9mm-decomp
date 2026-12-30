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
    CWeaponComponent *weapon = m_unk_34 ? static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e)) : 0;
    if (weapon->m_componentWeapon->m_unk_4 == 5 && FlashManager::GetInstance()->GetHud()) {
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())
            ->SetCrosshairType(static_cast<CrosshairManager::ECrosshairType>(4));
        return;
    }

    if (!CBulletTime::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10, "../../src/Game/Gameplay/BulletTime.h");
    }
    int timeDelta = CBulletTime::Singleton->GetTimeDelta();

    float posY = m_unk_1E4.m_value.Y;
    float posX = m_unk_1E4.m_value.X;
    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())
        ->SetCrosshairPosition(static_cast<int>(posX), static_cast<int>(posY));

    static_cast<glitch::scene::CCameraSceneNode *>(CLevel::GetLevel()->m_gameCamera->m_unk_20C)->getFOV();
    m_unk_214 = false;

    PlayerComponent *playerComp = CLevel::GetLevel()->GetPlayerComponent();
    bool showAimCrosshair = playerComp->IsAiming() && !playerComp->IsCrouching();
    bool isMoving = playerComp->m_unk_1D4;

    unsigned int color = 0xffffffff;
    int crosshairType = 0;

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
                CTargetableComponent *targetable = m_unk_4C.m_unk_0->m_targetableComponent;
                color = targetable->IsNonHumanEnemy() ? 0xffff0000 : 0xffffffff;
                CTargetableComponent *targetComp = static_cast<CTargetableComponent *>(m_unk_4C.m_unk_0->GetComponent(0x12));
                crosshairType = targetComp->IsFriendly() ? 2 : 1;
            }
        }
    }

    CWeaponComponent *wMin = 0;
    CGameObject *curObj = 0;
    if (m_unk_34) {
        wMin = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
        curObj = m_unk_34;
    }
    float minScale = wMin->m_componentWeapon->m_unk_30;

    CWeaponComponent *wMax = curObj ? static_cast<CWeaponComponent *>(curObj->GetComponent(0x1e)) : 0;
    float maxScale = wMax->m_componentWeapon->m_unk_34;

    if (isMoving) {
        minScale *= 1.4f;
    }

    if (!CBulletTime::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10, "../../src/Game/Gameplay/BulletTime.h");
    }
    if (CBulletTime::Singleton->IsActive()) {
        minScale *= 0.8f;
    }

    CWeaponComponent *wShrink = m_unk_34 ? static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e)) : 0;
    float scale = (static_cast<float>(timeDelta) * wShrink->m_componentWeapon->m_unk_3C) / -1000.0f + m_unk_220;
    m_unk_220 = scale;

    float lowerBound = (maxScale < minScale) ? maxScale : minScale;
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
