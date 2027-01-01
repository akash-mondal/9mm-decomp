#include "glitch/ps/PSConstants.h"
#include "Menus/HudState.h"
#include "game/Application.h"
#include "game/C9mmSceneManager.h"
#include "game/CAIController.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CLuaScriptManager.h"
#include "game/CZonesManager.h"
#include "game/FlashManager.h"
#include "game/PlayerComponent.h"
#include "game/QuickTapMinigame.h"
#include "game/VoxSoundManager.h"
#include <stdio.h>

extern C9mmSceneManager *g_sceneManager;

static inline Menus::HudState *getHud()
{
    return static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud());
}

void CLevel::InitRespawnStep()
{
    EndCinematicEffect(0);
}

void CLevel::RespawnInit()
{
    m_unk_120 = 0;
    m_unk_54 = 0;
    m_unk_19C = false;
    GetZonesManager()->Reset();

    if (CLuaScriptManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3, "../../src/Gameplay/Core/Scripts/LuaScript.h");
    CLuaScriptManager::Singleton->Init();

    Reset();

    if (CAIController::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x27, "../../src/Gameplay/Core/AI/AIController.h");
    CAIController::Singleton->Reset();

    if (CZonesManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56, "../../src/Gameplay/Core/Zones/ZonesManager.h");
    CZonesManager::Singleton->Init();

    GetPlayer()->ResetObject();
    GetPlayer()->Init(0);
    Application::GetInstance()->Load();
    g_sceneManager->switchToNormalCamera();

    if (!CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic())
    {
        ShowAllControls(true);
        getHud()->ShowCrosshair(true);
        FlashManager::GetInstance()->SetButtonVisible(0xb, false);
        m_unk_52 = false;
        EndCinematicEffect(0);
        FlashManager::GetInstance()->SetButtonVisible(10, false);
    }

    if (VoxSoundManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
    if (!VoxSoundManager::Singleton->m_unk_B1)
        VoxSoundManager::Singleton->ResumeAllSounds();

    if (QuickTapMinigame::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x12, "../../src/Game/Gameplay/QuickTapMinigame.h");
    QuickTapMinigame::Singleton->Reset();
}
