#include "glitch/ps/PSConstants.h"

#include "game/GS_IngameLoading.h"

#include "Menus/HudState.h"
#include "game/Application.h"
#include "game/CArmorManager.h"
#include "game/CCameraShaker.h"
#include "game/CGameCamera.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include "game/CSpawnPointObject.h"
#include "game/CLuaScriptManager.h"
#include "game/CPlayerBaseComponent.h"
#include "game/CTrophyManager.h"
#include "game/CWeaponManager.h"
#include "game/FlashEventManager.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "game/GS_Test.h"
#include "game/GlobalEventManager.h"
#include "game/LoadingFX.h"
#include "game/MpManager.h"
#include "game/PlayerComponent.h"
#include "game/VoxSoundManager.h"
#include "game/gxStateStack.h"
#include "glitch/CTimer.h"
#include "glitch/IDevice.h"
#include "glitch/core/rect.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/SColor.h"

#include <algorithm>
#include <cstdio>

extern glitch::IDevice *g_device;
extern int g_ScreenW;
extern int g_ScreenH;
float GetDeviceScaleFactor();
unsigned int GetCurrentGameResolution();
bool Is1024x768Res();

enum
{
    LAST_LOADING_PICTURE = 12,
    FADE_TIME = 500,
    STATE_GAME = 1,
    BUTTON_15 = 15
};

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

bool GS_IngameLoading::isKindOf(int kind)
{
    return kind == 7;
}

GS_IngameLoading::GS_IngameLoading(bool enabled)
{
    m_unk_14 = -1;
    m_level = 0;
    m_unk_1C = enabled;
    m_unk_20 = 0;
    m_loadingFX = 0;
}

void GS_IngameLoading::Update()
{
    if (m_loadingFX && m_loadingFX->GetRoot()) {
        m_loadingFX->Update(Application::GetInstance()->m_unk_74, false);
    }

    int previousTime = m_unk_20;
    m_unk_20 += Application::GetInstance()->m_unk_74;
    if (m_unk_20 < FADE_TIME)
        return;

    if (previousTime < FADE_TIME) {
        m_level->GetPlayerComponent()->BeforeReload();
    }

    if (m_level->IsReloading()) {
        if (!m_level->ReloadStep())
            return;
    }

    if (m_unk_1C) {
        CGameProgress::GetInstance()->m_trophyManager.OnSpLevelRestart();
        if (CGameProgress::GetInstance()->m_upgradesManager.m_armorManager->IsArmorActive()) {
            CGameProgress::GetInstance()->m_upgradesManager.m_armorManager->DestroyArmor();
        }
        CGameProgress::GetInstance()->m_upgradesManager.m_armorManager->ActivateArmor(true);

        VoxSoundManager::GetInstance()->StopAllSounds(100);

        if (CLevel::GetLevel() && CLevel::GetLevel()->GetPlayerBaseComponent()) {
            static_cast<CPlayerBaseComponent *>(CLevel::GetLevel()->GetPlayerBaseComponent())->ResetFootsteps();
        }

        GlobalEventManager::GetInstance()->ClearEventsFromQueue();

        m_level->m_weaponManager->OnLevelStart();

        if (!MpManager::GetInstance()->IsMultiplayerGame()) {
            CGameProgress::GetInstance()->AddLevelWeapons();
        }

        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowDialog("");
        CCameraShaker::GetInstance()->Reset();
        m_level->StopPostEffect(false, -1);
        m_level->GetPlayerComponent()->m_gameCamera->ActivateFromCurrentCamera();
        m_level->GetPlayerComponent()->m_gameCamera->SwitchToPlayerCamera();

        m_level->m_unk_84 = m_unk_14;
        if (m_unk_14 != -1) {
            CSpawnPointObject::startPointSet[0] = true;
        }
        m_level->InitRespawnStep();

        glitch::CTimer *timer = g_device->m_timer;
        Application::GetInstance()->m_unk_78 = timer->getRealTime();

        while (!Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_GAME)) {
            Application::GetInstance()->m_gxStateStack.PopState();
        }

        static_cast<GS_Test *>(Application::GetInstance()->m_gxStateStack.CurrentState())->m_level->RespawnInit();

        FlashManager::GetInstance()->SetVisible(true);
        CLevel::GetLevel()->GetPlayerComponent()->ForceReleaseButtons();
        GetFlashEventManager()->ClearAllEvents();
    } else {
        Application::GetInstance()->m_gxStateStack.PopState();
        FlashManager::GetInstance()->SetVisible(true);
        CLevel::GetLevel()->GetPlayerComponent()->ForceReleaseButtons();
        GetFlashEventManager()->ClearAllEvents();

        if (FlashManager::GetInstance() && FlashManager::GetInstance()->GetHud()) {
            FlashEventableObject *button = static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetButton(BUTTON_15);
            if (button && button->m_unk_4 == FlashEventableObject::E_STATE_2) {
                button->SetState(0);
            }
        }
    }
}

int GS_IngameLoading::Create()
{
    FlashManager::GetInstance()->SetVisible(false);
    m_level = CLevel::GetLevel();

    int level = Application::GetInstance()->GetLevelIndexSP(m_level->m_unk_6C.c_str());
    char texture[32];
    sprintf(texture, "loading%02d.tga", std::min(level + 1, static_cast<int>(LAST_LOADING_PICTURE)));
    FlashManager::GetInstance()->s_loadingTexture = texture;

    const char *fileName;
    if (Is1024x768Res() && g_device->m_fileSystem->existFile("ingame_loading_iPad.swf"))
        fileName = "ingame_loading_iPad.swf";
    else
        fileName = "ingame_loading.swf";

    if (g_device->m_fileSystem->existFile("ingame_loading_Mac_169.swf")) {
        unsigned int resolution = GetCurrentGameResolution();
        int width = resolution >> 16;
        int height = resolution & 0xffff;
        float aspect = static_cast<float>(width) / static_cast<float>(height);

        fileName = "ingame_loading_Mac_169.swf";
        if (aspect == 4.0f / 3.0f && g_device->m_fileSystem->existFile("ingame_loading_Mac_43.swf"))
            fileName = "ingame_loading_Mac_43.swf";
        if (aspect == 1.5f && g_device->m_fileSystem->existFile("ingame_loading_Mac_32.swf"))
            fileName = "ingame_loading_Mac_32.swf";
        if (aspect == 1.25f && g_device->m_fileSystem->existFile("ingame_loading_Mac_108.swf"))
            fileName = "ingame_loading_Mac_108.swf";
        if (aspect == 1.6f && g_device->m_fileSystem->existFile("ingame_loading_Mac_85.swf"))
            fileName = "ingame_loading_Mac_85.swf";
    }

    m_loadingFX = new LoadingFX();
    RenderFX::InitializationParameters &parameters = m_loadingFX->m_initializationParameters;
    glitch::video::CNullDriver *driver = g_device->m_nullDriver;
    parameters.m_unk_20 = 1.0f;
    parameters.m_unk_1C = true;
    parameters.m_unk_18 = 0;
    parameters.m_unk_14 = 0;
    parameters.m_unk_10 = 0;
    parameters.m_unk_C = 0;
    parameters.m_unk_8 = 0;
    parameters.m_unk_4 = FlashManager::TextureLoaderCallback;
    parameters.m_unk_0 = reinterpret_cast<int>(driver);
    m_loadingFX->Load(fileName, 0);

    if (m_unk_1C)
        CLuaScriptManager::GetInstance()->Init();
    if (m_level->IsReloading())
        m_level->ReloadInit();

    m_unk_20 = 0;
    return 1;
}

void GS_IngameLoading::Release()
{
    if (!m_loadingFX)
        return;

    m_loadingFX->Unload();
    RenderFX::ClearFonts(NULL);
    RenderFX::ClearGlyphTextureCaches(NULL);
    g_device->m_nullDriver->removeUnused();
    if (m_loadingFX) {
        delete m_loadingFX;
        m_loadingFX = NULL;
    }
}

void GS_IngameLoading::Render()
{
    unsigned char alpha = 255;
    if (m_unk_20 < FADE_TIME) {
        if (GetParent(0))
            GetParent(0)->Render();
        alpha = m_unk_20 * 255 / FADE_TIME;
    }

    glitch::video::CNullDriver *driver = g_device->m_nullDriver;
    driver->beginScene2D();
    glitch::core::rect<int> screen(0, 0, g_ScreenW, g_ScreenH);
    Application *app = Application::GetInstance();
    app->DrawRectangle(glitch::video::SColor(alpha, 0, 0, 0), screen);
    driver->endScene2D();

    if (m_unk_20 >= FADE_TIME && m_loadingFX && m_loadingFX->GetRoot()) {
        float height = static_cast<float>(g_ScreenH);
        float heightScale = GetDeviceScaleFactor();
        float width = static_cast<float>(g_ScreenW);
        float widthScale = GetDeviceScaleFactor();
        m_loadingFX->SetViewport(0, 0, static_cast<int>(width * widthScale), static_cast<int>(height * heightScale));
        m_loadingFX->Render();
    }
}

GS_IngameLoading::~GS_IngameLoading()
{
}

void GS_IngameLoading::onEvent(const IEvent *, const EventManager *)
{
}

void GS_IngameLoading::Resume()
{
}
