#include "Menus/HudState.h"
#include "game/Application.h"
#include "game/C9mmSceneManager.h"
#include "game/CAIController.h"
#include "game/CBulletTime.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include "game/CLuaScriptManager.h"
#include "game/CMemoryStream.h"
#include "game/CPVSCellSpace.h"
#include "game/CTrophyManager.h"
#include "game/CWeaponManager.h"
#include "game/CZonesManager.h"
#include "game/FingerSlideTrace.h"
#include "game/FlashManager.h"
#include "game/GS_FlashMainMenu.h"
#include "game/PlayerComponent.h"
#include "game/QuickTapMinigame.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/rect.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/SColor.h"
#include <cmath>
#include <cstdio>
#include "functions.h"
#include "globals.h"
#include "glitch/video/CNullDriver.h"

struct SceneMgrCamLike
{
    char pad_0[0xe4];
    void *activeCam;
};
extern int g_ScreenW;
extern int g_ScreenH;
extern C9mmSceneManager *g_sceneManager;
extern float GetDeviceScaleFactor();
struct ViewportInfoLike
{
    char pad_0[0xc];
    int width;
    int height;
};
struct VideoDriverHolderLike
{
    char pad_0[0xa4];
    ViewportInfoLike **viewportPtr;
};
struct FileSystemPVSLike
{
    void *vtable;
};
struct DevicePVSLike
{
    char pad_0[0x10];
    VideoDriverHolderLike *videoDriver;
    char pad_14[0x20];
    FileSystemPVSLike *fileSystem;
};

static inline glitch::video::SColor makeSColor(unsigned int argb)
{
    glitch::video::SColor col;
    col.Red = static_cast<unsigned char>(argb & 0xff);
    col.Green = static_cast<unsigned char>((argb >> 8) & 0xff);
    col.Blue = static_cast<unsigned char>((argb >> 16) & 0xff);
    col.Alpha = static_cast<unsigned char>((argb >> 24) & 0xff);
    return col;
}
static inline Menus::HudState *getHud()
{
    return static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud());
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

void CLevel::InitRespawnStep()
{
    EndCinematicEffect(0);
}
