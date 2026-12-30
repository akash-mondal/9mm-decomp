#include "game/GS_IngameLoading.h"
#include "game/Application.h"
#include "game/CArmorManager.h"
#include "game/CCameraShaker.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include "game/CLuaScriptManager.h"
#include "game/CTrophyManager.h"
#include "game/CWeaponManager.h"
#include "game/EventManager.h"
#include "game/FlashEventableObject.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/LoadingFX.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/IDevice.h"
#include "glitch/core/rect.h"
#include "glitch/video/SColor.h"
#include <stdio.h>

extern int g_ScreenW;
extern int g_ScreenH;
extern float GetDeviceScaleFactor();
extern unsigned int GetCurrentGameResolution();
extern bool Is1024x768Res();
extern bool g_00514754;
extern EventManager* g_005146e0;

struct DeviceEx : glitch::IDevice {
    char pad_24[0x10];
    void* m_fileSystem; // +0x34
};

extern DeviceEx* g_device;

struct CGameCamera {
    void ActivateFromCurrentCamera();
    void SwitchToPlayerCamera();
};

struct PlayerComponent {
    void BeforeReload();
    void ForceReleaseButtons();
    char pad_0[0x1C];
    CGameCamera* m_gameCamera;
};

struct CPlayerBaseComponent {
    void ResetFootsteps();
};

namespace Menus {
struct HudState {
    void ShowDialog(const char*);
    FlashEventableObject* GetButton(int);
};
}

static inline bool FileExists(const char* path)
{
    void* fs = g_device->m_fileSystem;
    typedef bool (*ExistFn)(void*, const char*);
    ExistFn fn = (*reinterpret_cast<ExistFn**>(fs))[0x44 / 4];
    return fn(fs, path);
}

static inline CGameProgress* GetGameProgress()
{
    if (!CGameProgress::Singleton[0]) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27, "../../src/GameProgress.h");
    }
    return CGameProgress::Singleton[0];
}

void GS_IngameLoading::Render()
{
    unsigned int alpha = 0xffffffff;
    if (m_unk_20 < 500) {
        if (GetParent(0)) {
            GetParent(0)->Render();
        }
        alpha = static_cast<unsigned int>((m_unk_20 * 255) / 500) & 0xff;
    }

    void* driver = g_device->m_nullDriver;
    typedef void (*DriverFn)(void*);
    DriverFn beginScene = (*reinterpret_cast<DriverFn**>(driver))[0x14 / 4];
    DriverFn endScene = (*reinterpret_cast<DriverFn**>(driver))[0x18 / 4];
    beginScene(driver);

    glitch::core::recti rect;
    rect.m_unk_0 = 0;
    rect.m_unk_4 = 0;
    rect.m_unk_8 = g_ScreenW;
    rect.m_unk_C = g_ScreenH;

    glitch::video::SColor color;
    color.c[0] = 0;
    color.c[1] = 0;
    color.c[2] = 0;
    color.c[3] = static_cast<unsigned char>(alpha);
    Application::GetInstance()->DrawRectangle(color, rect);
    endScene(driver);

    if (m_unk_20 >= 500 && m_loadingFX && m_loadingFX->GetRoot()) {
        int h = g_ScreenH;
        float scaleH = GetDeviceScaleFactor();
        int w = g_ScreenW;
        float scaleW = GetDeviceScaleFactor();
        m_loadingFX->SetViewport(0, 0, static_cast<int>(static_cast<float>(w) * scaleW),
            static_cast<int>(static_cast<float>(h) * scaleH));
        m_loadingFX->Render();
    }
}

bool GS_IngameLoading::Create()
{
    FlashManager::GetInstance()->SetVisible(false);
    CLevel* level = CLevel::GetLevel();
    m_level = level;

    int levelIdx = Application::GetInstance()->GetLevelIndexSP(level->m_unk_6C.c_str());
    int imgIdx = levelIdx + 1;
    if (imgIdx > 12) {
        imgIdx = 12;
    }

    char texName[32];
    sprintf(texName, "loading%02d.tga", imgIdx);
    FlashManager::GetInstance();
    reinterpret_cast<std::string*>(&FlashManager::s_loadingTexture)->assign(texName);

    const char* swfName;
    if (Is1024x768Res() && FileExists("ingame_loading_iPad.swf")) {
        swfName = "ingame_loading_iPad.swf";
    } else {
        swfName = "ingame_loading.swf";
    }

    if (FileExists("ingame_loading_Mac_169.swf")) {
        unsigned int res = GetCurrentGameResolution();
        float aspect = static_cast<float>(static_cast<int>(res >> 16)) /
            static_cast<float>(static_cast<int>(res & 0xffff));
        if (aspect == (4.0f / 3.0f)) {
            if (FileExists("ingame_loading_Mac_43.swf")) {
                swfName = "ingame_loading_Mac_43.swf";
            } else {
                swfName = "ingame_loading_Mac_169.swf";
            }
        } else if (aspect == 1.5f) {
            if (FileExists("ingame_loading_Mac_32.swf")) {
                swfName = "ingame_loading_Mac_32.swf";
            } else {
                swfName = "ingame_loading_Mac_169.swf";
            }
        } else if (aspect == 1.25f) {
            if (FileExists("ingame_loading_Mac_108.swf")) {
                swfName = "ingame_loading_Mac_108.swf";
            } else {
                swfName = "ingame_loading_Mac_169.swf";
            }
        } else if (aspect == 1.6f && FileExists("ingame_loading_Mac_85.swf")) {
            swfName = "ingame_loading_Mac_85.swf";
        } else {
            swfName = "ingame_loading_Mac_169.swf";
        }
    }

    m_loadingFX = new LoadingFX();
    m_loadingFX->m_initializationParameters.m_unk_0 = reinterpret_cast<int>(g_device->m_nullDriver);
    m_loadingFX->m_initializationParameters.m_unk_4 =
        reinterpret_cast<glitch::video::ITexture*(*)(const char*, int&, int&)>(FlashManager::TextureLoaderCallback);
    m_loadingFX->m_initializationParameters.m_unk_8 = 0;
    m_loadingFX->m_initializationParameters.m_unk_C = 0;
    m_loadingFX->m_initializationParameters.m_unk_10 = 0;
    m_loadingFX->m_initializationParameters.m_unk_14 = 0;
    m_loadingFX->m_initializationParameters.m_unk_18 = 0;
    m_loadingFX->m_initializationParameters.m_unk_1C = true;
    m_loadingFX->m_initializationParameters.m_unk_20 = 1.0f;
    m_loadingFX->Load(swfName, 0);

    if (m_unk_1C) {
        if (!CLuaScriptManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 163,
                "../../src/Gameplay/Core/Scripts/LuaScript.h");
        }
        CLuaScriptManager::Singleton->Init();
    }

    if (m_level->IsReloading()) {
        m_level->ReloadInit();
    }

    m_unk_20 = 0;
    return true;
}

void GS_IngameLoading::Update()
{
    if (m_unk_20 >= 500 && m_loadingFX && m_loadingFX->GetRoot()) {
        m_loadingFX->Update(Application::GetInstance()->m_unk_74, false);
    }

    int prevTime = m_unk_20;
    m_unk_20 = prevTime + Application::GetInstance()->m_unk_74;
    if (m_unk_20 < 500) {
        return;
    }

    CLevel* level = m_level;
    if (prevTime <= 499) {
        level->GetPlayerComponent()->BeforeReload();
    }

    if (level->IsReloading() && !level->ReloadStep()) {
        return;
    }

    if (m_unk_1C) {
        GetGameProgress()->m_trophyManager.OnSpLevelRestart();
        CArmorManager* armor = GetGameProgress()->m_upgradesManager.m_armorManager;
        if (armor->IsArmorActive()) {
            GetGameProgress()->m_upgradesManager.m_armorManager->DestroyArmor();
        }
        GetGameProgress()->m_upgradesManager.m_armorManager->ActivateArmor(true);

        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->StopAllSounds(100);

        if (CLevel::GetLevel() && CLevel::GetLevel()->GetPlayerBaseComponent()) {
            reinterpret_cast<CPlayerBaseComponent*>(CLevel::GetLevel()->GetPlayerBaseComponent())->ResetFootsteps();
        }

        if (!g_005146e0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 107,
                "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        g_005146e0->ClearEventsFromQueue();

        m_level->m_weaponManager->OnLevelStart();

        if (!MpManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 110, "../../src/MultiplayerManager/MpManager.h");
        }
        if (!MpManager::Singleton->IsMultiplayerGame()) {
            GetGameProgress()->AddLevelWeapons();
        }

        reinterpret_cast<Menus::HudState*>(FlashManager::GetInstance()->GetHud())->ShowDialog("");
        CCameraShaker::GetInstance()->Reset();
        level->StopPostEffect(false, -1);
        level->GetPlayerComponent()->m_gameCamera->ActivateFromCurrentCamera();
        level->GetPlayerComponent()->m_gameCamera->SwitchToPlayerCamera();

        m_level->m_unk_84 = m_unk_14;
        if (m_unk_14 != -1) {
            g_00514754 = true;
        }
        level->InitRespawnStep();

        void* timer = g_device->m_timer;
        typedef int (*GetTimeFn)(void*);
        GetTimeFn getTime = (*reinterpret_cast<GetTimeFn**>(timer))[0xC / 4];
        Application::GetInstance()->m_unk_78 = getTime(timer);

        while (!reinterpret_cast<gxGameState*>(Application::GetInstance()->m_gxStateStack.CurrentState())->isKindOf(1)) {
            Application::GetInstance()->m_gxStateStack.PopState();
        }

        gxGameState* cur = reinterpret_cast<gxGameState*>(Application::GetInstance()->m_gxStateStack.CurrentState());
        static_cast<GS_IngameLoading*>(cur)->m_level->RespawnInit();

        FlashManager::GetInstance()->SetVisible(true);
        CLevel::GetLevel()->GetPlayerComponent()->ForceReleaseButtons();
        FlashManager::GetInstance()->GetEvManager()->ClearAllEvents();
        return;
    }

    Application::GetInstance()->m_gxStateStack.PopState();
    FlashManager::GetInstance()->SetVisible(true);
    CLevel::GetLevel()->GetPlayerComponent()->ForceReleaseButtons();
    FlashManager::GetInstance()->GetEvManager()->ClearAllEvents();

    if (FlashManager::GetInstance() && FlashManager::GetInstance()->GetHud()) {
        FlashEventableObject* btn =
            reinterpret_cast<Menus::HudState*>(FlashManager::GetInstance()->GetHud())->GetButton(15);
        if (btn && btn->m_unk_4 == FlashEventableObject::E_STATE_2) {
            btn->SetState(0);
        }
    }
}
