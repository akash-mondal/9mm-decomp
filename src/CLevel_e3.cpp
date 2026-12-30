#include "game/CLevel.h"
#include "game/CGameObject.h"
#include "game/CZone.h"
#include "functions.h"
#include "globals.h"
#include "game/IComponent.h"
#include "game/FlashManager.h"
#include "Menus/HudState.h"
#include "game/CCollisionManager.h"
#include "game/Application.h"
#include "game/FlashEventableObject.h"
#include "game/GS_MissionFailed.h"

CGameObject *CLevel::FindObjectInRoom(int value, CZone *zone)
{
    return zone->FindObject(value);
}

IComponent *CLevel::GetPlayerBaseComponent()
{
    CGameObject *gameObject = m_player;
    if (gameObject) {
        return gameObject->GetComponent(0x1d);
    }
    return 0;
}

void CLevel::HideFingerSlideTrace()
{
    m_fingerSlideTrace.Reset();
}

void CLevel::ShowAllControls(bool enabled)
{
    FlashManager *flashManager;
    if (enabled) {
        flashManager = FlashManager::GetInstance();
        static_cast<Menus::HudState *>(flashManager->GetHud())->ShowAll();
        return;
    }
    flashManager = FlashManager::GetInstance();
    static_cast<Menus::HudState *>(flashManager->GetHud())->HideAll();
}

void CLevel::StartFade(int value, int value2)
{
    m_unk_A8 = value;
    m_unk_A4 = value2;
    m_unk_A0 = value2;
    m_fingerSlideTrace.SetFadingOut(1);
}

bool CLevel::RayCollision(const glitch::core::vector3df &vector3df2, const glitch::core::vector3df &vector3df3, glitch::core::vector3df &vector3df4, glitch::core::triangle3df &triangle3df2, ECollisionTypes &eCollisionTypes, bool enabled, bool enabled2)
{
    CCollisionManager *collisionManager = m_collisionManager;
    return collisionManager->CollideRayWithWorld(vector3df2, vector3df3, vector3df4, triangle3df2, eCollisionTypes, enabled, enabled2);
}

void CLevel::StopPostEffect(bool enabled, int value)
{
    if (m_postEffects && (value == -1 || m_unk_17C == value)) {
        m_unk_184 = 0;
        m_unk_188 = 0;
        m_unk_17C = -1;
        m_postEffects->DesactivateEffect();
    }
}

void CLevel::FailLevel()
{
    if (FlashManager::GetInstance()) {
        FlashManager *flashManager = FlashManager::GetInstance();
        if (flashManager->GetHud()) {
            FlashManager *flashManager2 = FlashManager::GetInstance();
            FlashEventableObject *flashEventableObject = static_cast<Menus::HudState *>(flashManager2->GetHud())->GetButton(2);
            if (flashEventableObject) {
                flashEventableObject->SetState(4);
            }
        }
    }
    GS_MissionFailed *gS_MissionFailed = new GS_MissionFailed;
    Application::GetInstance()->m_gxStateStack.PushState(gS_MissionFailed);
}

glitch::core::recti CLevel::GetDownScaleViewport()
{
    float amount = GetDeviceScaleFactor();
    amount = amount * m_downScale;
    int number = g_ScreenH;
    int number2 = g_ScreenW;
    return glitch::core::recti(0, 0, static_cast<int>(static_cast<float>(number2) * amount), static_cast<int>(static_cast<float>(number) * amount));
}
