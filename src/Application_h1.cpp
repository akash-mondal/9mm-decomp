// Application_h1.cpp
#define SOURCE_ROOT "/Developer/Gameloft/9mm/trunk/prj/MacOsx/"
#include "game/Application.h"
#include "game/CCollisionManager.h"
#include "game/CCustomFileSystem.h"
#include "game/CEffectsManager.h"
#include "game/CGameCamera.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/Comms.h"
#include "game/FlashManager.h"
#include "game/IUpdatable.h"
#include "game/MpManager.h"
#include "game/PlayerComponent.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerManager.h"
#include "game/gxGameState.h"
#include "glitch/IDevice.h"
#include "glitch/scene/ICameraSceneNode.h"
#include "glitch/video/IVideoDriver.h"
#include "functions.h"

#include <cstdio>
#include <cstring>
#include <string>

extern "C" int IOPSGetBatteryWarningLevel();

extern glitch::IDevice *g_device;
extern std::string s_strDebugs;
extern std::string s_strDebugs2;

namespace {

enum {
    STATE_PLAYING = 1,
    STATE_LOADING = 7,
    STATE_MISSION_FAILED = 0x23
};

enum {
    LANGUAGE_NOT_SET = -1,
    LANGUAGE_ENGLISH,
    LANGUAGE_FRENCH,
    LANGUAGE_GERMAN,
    LANGUAGE_ITALIAN,
    LANGUAGE_SPANISH,
    LANGUAGE_JAPANESE,
    LANGUAGE_KOREAN,
    LANGUAGE_CHINESE,
    LANGUAGE_PORTUGUESE
};

const int BATTERY_WARNING_FINAL = 3;
const float RADIANS_TO_DEGREES = 57.29578f;

inline void AddArchive(const char *name)
{
    static_cast<CCustomFileSystem *>(g_device->m_fileSystem)->addCustomPakArchive(name, true, true);
}

inline bool IsLanguage(const char *language, const char *code)
{
    return strncmp(language, code, 2) == 0;
}

// takes the language of the system when the player has not chosen one
inline void InitLanguage(Application *application)
{
    if (application->m_unk_88 != LANGUAGE_NOT_SET)
        return;

    char language[16];
    GetDeviceLanguage(language);
    if (IsLanguage(language, "en"))
        application->m_unk_88 = LANGUAGE_ENGLISH;
    else if (IsLanguage(language, "de"))
        application->m_unk_88 = LANGUAGE_GERMAN;
    else if (IsLanguage(language, "fr"))
        application->m_unk_88 = LANGUAGE_FRENCH;
    else if (IsLanguage(language, "it"))
        application->m_unk_88 = LANGUAGE_ITALIAN;
    else if (IsLanguage(language, "es"))
        application->m_unk_88 = LANGUAGE_SPANISH;
    else if (IsLanguage(language, "ja"))
        application->m_unk_88 = LANGUAGE_JAPANESE;
    else if (IsLanguage(language, "ko"))
        application->m_unk_88 = LANGUAGE_KOREAN;
    else if (IsLanguage(language, "zh"))
        application->m_unk_88 = LANGUAGE_CHINESE;
    else if (IsLanguage(language, "pt"))
        application->m_unk_88 = LANGUAGE_PORTUGUESE;
}

}

void Application::_Update(int time)
{
    for (std::list<IUpdatable *>::iterator it = m_unk_3C.begin(); it != m_unk_3C.end(); ++it)
        (*it)->update(time);

    if (MpManager::GetInstance()->GetComms())
        MpManager::GetInstance()->GetComms()->update();

    if (XPlayerManager::GetInstance())
        XPlayerManager::Singleton->Update();

    if (CLevel::s_bDebugInfo) {
        glitch::video::IVideoDriver *driver = g_device->m_nullDriver;
        const int textureBindings = driver->getTextureBindingCount();
        const int drawCalls = driver->getDrawCallCount();
        const int drawCalls2D = driver->getDrawCall2DCount();

        float fov = 0.0f;
        if (CLevel::GetLevel()) {
            PlayerComponent *player = CLevel::GetLevel()->GetPlayerComponent();
            if (player) {
                fov = static_cast<glitch::scene::ICameraSceneNode *>(player->m_gameCamera->m_unk_20C)->getFOV() * RADIANS_TO_DEGREES * 480.0f / 320.0f;
                static_cast<glitch::scene::ICameraSceneNode *>(player->m_gameCamera->m_unk_20C)->getNearValue();
                static_cast<glitch::scene::ICameraSceneNode *>(player->m_gameCamera->m_unk_20C)->getFarValue();
            }
        }

        s_strDebugs.clear();
        s_strDebugs2.clear();

        char text[64];
        snprintf(text, sizeof(text), " FPS:%d", driver->getFPS());
        s_strDebugs += text;
        snprintf(text, sizeof(text), " T:%d", driver->getPrimitiveCountDrawn(0));
        s_strDebugs += text;
        snprintf(text, sizeof(text), " B:%d", textureBindings);
        s_strDebugs += text;
        snprintf(text, sizeof(text), " D:%d/%d", drawCalls, drawCalls2D);
        s_strDebugs += text;
        snprintf(text, sizeof(text), " FOV:%.0f", fov);
        s_strDebugs += text;
        if (CLevel::GetLevel() && CLevel::GetLevel()->m_collisionManager) {
            snprintf(text, sizeof(text), " C:%d/%d/%d", CLevel::GetLevel()->m_collisionManager->GetActiveZoneTriangleCount(),
                     CLevel::s_iDebugInfoCollTris0, CLevel::s_iDebugInfoCollTris1);
            s_strDebugs += text;
        }

        snprintf(text, sizeof(text), " E:%d", CLevel::s_iDebugInfoActiveEnemies);
        s_strDebugs2 += text;
        s_strDebugs2 += " Z: ";
        for (int i = 0; i < CLevel::s_iDebugInfoActiveZones.size(); ++i) {
            snprintf(text, sizeof(text), "%d ", CLevel::s_iDebugInfoActiveZones[i]);
            s_strDebugs2 += text;
        }
        s_strDebugs2 += " MZ: ";
        for (unsigned int i = 0; i < CLevel::s_iDebugInfoActiveMetaZones.size(); ++i) {
            snprintf(text, sizeof(text), "%d ", CLevel::s_iDebugInfoActiveMetaZones[i]);
            s_strDebugs2 += text;
        }

        FlashManager::GetInstance()->m_unk_AC = s_strDebugs;
        FlashManager::GetInstance()->m_unk_B0 = s_strDebugs2;
    }

    if (IOPSGetBatteryWarningLevel() == BATTERY_WARNING_FINAL) {
        // opens the menu once, only while the game is running
        if (FlashManager::GetInstance()->GetCurrentMenuName() != "MainMenu"
            && FlashManager::GetInstance()->GetCurrentMenuName() != "MainMenuFirstTime"
            && FlashManager::GetInstance()->GetCurrentMenuName() != "MainMenuFlashScreen"
            && !Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_LOADING)
            && !Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_MISSION_FAILED)) {
            if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_PLAYING)
                && FlashManager::GetInstance()->GetCurrentMenuName() == "Hud" && !m_unk_AD) {
                m_unk_AD = true;
                CLevel::GetLevel()->OpenIngameMenu();
            }
        }
    } else {
        m_unk_AD = false;
    }
}

void Application::InitFromLogo()
{
    VoxSoundManager::GetInstance()->Init();
    VoxSoundManager::GetInstance()->SetSFXVolume(CGameSettings::GetInstance()->m_unk_34, 0.0f);
    VoxSoundManager::GetInstance()->SetVFXVolume(CGameSettings::GetInstance()->m_unk_40, 0.0f);
    VoxSoundManager::GetInstance()->SetMusicVolume(CGameSettings::GetInstance()->m_unk_38, 0.0f);
    VoxSoundManager::GetInstance()->SetMasterVolume(CGameSettings::GetInstance()->m_unk_3C, 0.0f);

    AddArchive("location_main_menu.gla");
    AddArchive("location_001_latino.gla");
    AddArchive("location_002_nightclub.gla");
    AddArchive("location_003_poorurban.gla");
    AddArchive("location_004_urban_street.gla");
    AddArchive("location_005_policestation.gla");
    AddArchive("location_006_diner.gla");
    AddArchive("location_007_latinodistrict.gla");
    AddArchive("location_011_mexico_jungle.gla");
    AddArchive("location_012_final_battle.gla");
    AddArchive("location_009_policestation_boss.gla");
    AddArchive("weapons.gla");
    AddArchive("levels.gla");
    AddArchive("actors.gla");
    AddArchive("entities.gla");
    AddArchive("particlesystems.gla");
    AddArchive("automat.gla");

    CEffectsManager::GetInstance()->Deserialize("effects.bin");
    InitLanguage(Application::GetInstance());
    LoadStrings("MAIN");
    CGameProgress::GetInstance()->m_upgradesManager.Init();
}
