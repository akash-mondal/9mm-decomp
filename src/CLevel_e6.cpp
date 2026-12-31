#include "game/CLevel.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/CNullDriver.h"
#include "game/CGameObject.h"
#include "game/CZonesManager.h"
#include "game/C9mmSceneManager.h"
#include "game/CBulletTime.h"
#include "game/CWeaponManager.h"
#include "game/FlashManager.h"
#include "Menus/HudState.h"

void CLevel::RenderActiveCollisions()
{
    if (s_bDebugCol) {
        m_collisionManager->DrawActiveZoneTriangles();
    }
}

void CLevel::InitRespawnStep()
{
    EndCinematicEffect(0);
}

void CLevel::Render()
{
    glitch::video::CNullDriver *nullDriver = g_device->m_nullDriver;
    UpdateSceneManager();
    UpdatePVS();
    g_sceneManager->drawAll(0);
    RenderDebug();
    nullDriver->beginScene2D();
    Render2D();
    nullDriver->endScene2D();
}

void CLevel::RenderDebug()
{
    int number;
    CZonesManager **zonesManager;
    int i = 0;
    if (s_bDebugEntities) {
        for (; number = GetNoPlayers(), (zonesManager = static_cast<CZonesManager **>(&CZonesManager::Singleton), i < number); i = i + 1) {
            CGameObject *gameObject = GetPlayerWithIndex(i);
            gameObject->Draw();
        }
        if (!CZonesManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56, "../../src/Gameplay/Core/Zones/ZonesManager.h");
        }
        (*zonesManager)->Draw();
    }
}

void CLevel::UpdateSceneManager()
{
    const float deltaTime = CBulletTime::GetInstance()->GetTimeDelta();
    g_sceneManager->update(deltaTime, false);
}

void CLevel::Render2DInterface(int deltaTime)
{
    if (FlashManager::GetInstance()->GetHud() && !static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->m_unk_B91)
        GetLevel()->m_weaponManager->DrawCrosshair(deltaTime);
}
