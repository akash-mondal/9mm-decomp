#include "game/CLevel.h"
#include "functions.h"
#include "globals.h"
#include "glitch/video/CNullDriver.h"
#include "game/CGameObject.h"
#include "game/CZonesManager.h"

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

bool CLevel::ReloadDone()
{
    if (m_instance) {
        return static_cast<bool>(m_instance->m_isReloading ^ 1);
    }
    return 1;
}

bool CLevel::LoadStep()
{
    int i = 0;
    while (i != 0x1e) {
        if (!LoadNextObject()) {
            ObjectLoadingFinished();
            return 0;
        }
        i += 1;
    }
    return 1;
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
