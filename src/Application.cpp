// Application.cpp
#define SOURCE_ROOT "/Developer/Gameloft/9mm/trunk/prj/MacOsx/"

#define APPLICATION_CPP SOURCE_ROOT "../../src/Application.cpp"
#define MEMORY_STREAM_H "../../src/IO/Memory/MemoryStream.h"
#include "game/Application.h"
#include "game/AccelerometerMacOSX.h"
#include "game/C9mmSceneManager.h"
#include "game/CCollisionManager.h"
#include "game/CCustomFileSystem.h"
#include "game/CCustomResFactory.h"
#include "game/CEffectsManager.h"
#include "game/CFpsParticleSystemSceneNode.h"
#include "game/CGameCamera.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CGesture.h"
#include "game/CLevel.h"
#include "game/CMemoryStream.h"
#include "game/CMinigameControls.h"
#include "game/CSprite.h"
#include "game/CSpriteManager.h"
#include "game/CStrings.h"
#include "game/CZonesManager.h"
#include "game/Comms.h"
#include "game/FlashManager.h"
#include "game/GS_InGameConnectionLost.h"
#include "game/GS_MainMenuLoading.h"
#include "game/GlobalEventManager.h"
#include "game/GyroscopeMacOSX.h"
#include "game/IUpdatable.h"
#include "game/LevelInfo.h"
#include "game/MpManager.h"
#include "game/MpProfile.h"
#include "game/PlayerComponent.h"
#include "game/StoreKitConnector.h"
#include "game/TouchScreenMacOSX.h"
#include "game/TrackingLog.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerManager.h"
#include "game/gxGameState.h"
#include "glitch/IDevice.h"
#include "glitch/CTimer.h"
#include "glitch/collada/CResFileManager.h"
#include "glitch/core/rect.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"
#include "glitch/io/IWriteFile.h"
#include "glitch/os/Printer.h"
#include "glitch/os/Timer.h"
#include "glitch/scene/ICameraSceneNode.h"
#include "glitch/ISharedMemoryBlockHeader.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/C2DDriver.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include <cstdio>
#include <cstring>
#include <string>
#include <sys/time.h>

namespace glitch {

inline void intrusive_ptr_release(const ISharedMemoryBlockHeader<video::CMaterial> *block)
{
    block->drop();
}

}

struct SLevelInfoMP {
    const char *m_mapPath;
};

extern "C" int IOPSGetBatteryWarningLevel();
extern "C" const unsigned char *glGetString(unsigned int name);
extern glitch::IDevice *g_device;
extern C9mmSceneManager *g_sceneManager;
extern CCustomResFactory g_customResFactory;
extern volatile bool g_bInterruptReceived_Pause;
extern int g_ScreenW;
extern int g_ScreenH;
char Application::VERSION[16];
bool g_appleUserInfoSent = false;
int previousTime = 0;
std::string s_strDebugs;
std::string s_strDebugs2;
static Application *app;

namespace {

enum {
    STATE_LOGO = 0,
    STATE_PLAYING = 1,
    STATE_CUT_SCENE = 2,
    STATE_LOADING = 7,
    STATE_CONNECTION_LOST = 0x16,
    STATE_GAMELOFT_LIVE = 0x17,
    STATE_MISSION_FAILED = 0x23,
    STATE_INGAME_MENU = 0x24,
    STATE_IGP = 0x29,
    STATE_MAIN_MENU = 0x2B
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
    LANGUAGE_PORTUGUESE,
    LANGUAGE_RUSSIAN,
    LANGUAGE_COUNT
};

enum {
    TRACK_APPLICATION_STARTED = 0xA76,
    TRACK_APPLICATION_RESUMED = 0xA77
};

enum { PLAYER_STATE_CINEMATIC_SKIP = 6, PLAYER_STATE_DEAD = 3 };

const int SAVE_VERSION = 0x23;
const int MEMORY_STREAM_SIZE = 0x4000;
const int MULTIPLAYER_LEVEL_COUNT = 4;
const unsigned int GL_RENDERER_NAME = 0x1F01;
const int BATTERY_WARNING_FINAL = 3;
const float RADIANS_TO_DEGREES = glitch::core::RADTODEG;

inline bool AddArchive(const char *name)
{
    return static_cast<CCustomFileSystem *>(g_device->m_fileSystem.get())->addCustomPakArchive(name, true, true);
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

inline glitch::io::IFileSystem *GetFileSystem()
{
    return g_device->m_fileSystem.get();
}

inline void UpdateObject(IUpdatable *object, int time)
{
    object->update(time);
}

inline void Rewind(CMemoryStream *stream)
{
    if (stream->m_unk_8 < 0)
        printf("assert %s failed(%d) %s\n", "pos <= m_length", 25, MEMORY_STREAM_H);
    stream->m_unk_C = 0;
}

inline void Clear(CMemoryStream *stream)
{
    Rewind(stream);
    stream->m_unk_8 = 0;
}

inline void AddUpdatable(std::list<IUpdatable *> &updatables, IUpdatable *object)
{
    if (object)
        updatables.push_back(object);
}

}

const char *Application::GetLanguageCode(int value)
{
    switch (value) {
    case 1:
        return "fr";
    case 2:
        return "de";
    case 3:
        return "it";
    case 4:
        return "es";
    case 5:
        return "ja";
    case 6:
        return "ko";
    case 7:
        return "zh";
    case 8:
        return "pt";
    default:
        return "en";
    }
}

const char *Application::GetLanguageShortName(int value)
{
    switch (value) {
    case 1:
        return "FR";
    case 2:
        return "DE";
    case 3:
        return "IT";
    case 4:
        return "SP";
    case 5:
        return "JP";
    case 6:
        return "KR";
    case 7:
        return "CN";
    case 8:
        return "BR";
    default:
        return "EN";
    }
}

void Application::InitWin32(glitch::IDevice *device)
{
    glitch::os::Printer::setLogLevel(static_cast<glitch::ELOG_LEVEL>(3));
    Init(device);
}

void Application::Init(glitch::IDevice *device)
{
    new TouchScreenMacOSX(glitch::core::rect<short>(0, 0, g_ScreenW, g_ScreenH));
    new AccelerometerMacOSX;
    new GyroscopeMacOSX;

    glitch::collada::CResFileManager::Inst->m_unk_2B = false;
    glitch::collada::CResFileManager::Inst->m_unk_28 = true;
    glitch::collada::CResFileManager::Inst->m_unk_24 = &g_customResFactory;
    device->m_nullDriver->m_textureManager->m_unk_78 = CCustomResFactory::skipTopMipmaps;

    m_gxStateStack.m_unk_34 = -1;
    for (int i = 0; i < 12; ++i)
        m_gxStateStack.m_states[i] = 0;

    m_unk_48 = new CStrings;
    m_unk_4C = new CStrings;
    m_unk_44 = m_unk_48;
    new CSpriteManager;
    m_unk_78 = g_device->m_timer->getRealTime();
    AddUpdatable(m_unk_3C, TouchScreenMacOSX::GetInstance());
    new GlobalEventManager;
    AddUpdatable(m_unk_3C, GlobalEventManager::GetInstance());

    m_unk_50 = 60;
    m_unk_54 = 16;
    m_unk_B7 = true;
    const char *renderer = reinterpret_cast<const char *>(glGetString(GL_RENDERER_NAME));
    if (renderer) {
        std::string name(renderer);
        if (name.find("X1600") != std::string::npos)
            m_unk_B7 = false;
    }

    new CEffectsManager;
    new MpManager;
    new MpProfile;
    new XPlayerManager;

    if (static_cast<CCustomFileSystem *>(g_device->m_fileSystem.get())->addCustomPakArchive("sprites.gla", true, true)
        && static_cast<CCustomFileSystem *>(g_device->m_fileSystem.get())->addCustomPakArchive("strings.gla", true, true)) {
        static_cast<CCustomFileSystem *>(g_device->m_fileSystem.get())->addCustomPakArchive("effects.gla", true, true);
        device->m_c2DDriver->init();
        static_cast<CCustomFileSystem *>(g_device->m_fileSystem.get())->addCustomPakArchive("menu_hud.gla", true, true);
    
        m_gxStateStack.PushState(new GS_MainMenuLoading(false));
        new CGameSettings;
        new CGameProgress;
        new TrackingLog;
        new VoxSoundManager;
        TrackingLog::GetInstance()->AddEntry(TRACK_APPLICATION_STARTED, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1);
        CGameSettings::GetInstance()->Load();
        CGameProgress::GetInstance()->Load();
        TrackingLog::GetInstance()->LoadLog();
        FlashManager::GetInstance()->Init();
        AddUpdatable(m_unk_3C, FlashManager::GetInstance());
        new CGesture;
        new CMinigameControls;
    }
}

void Application::Update()
{
    previousTime = 0;
    if (S_GetTime() - previousTime > 30000) {
        previousTime = S_GetTime();
        UpdateSystem();
    }
    if (!m_unk_B5)
        m_unk_B5 = true;

    mouseEvaluate();
    GamepadCursorControlEvaluate();
    ++m_unk_6C;
    m_unk_8C = false;

    if (m_unk_58) {
        m_unk_78 = g_device->m_timer->getRealTime();
        bool multiplayer = MpManager::GetInstance() && MpManager::GetInstance()->IsMultiplayerGame();
        if (m_unk_59 && !multiplayer) {
            GS_InGameConnectionLost *state = new GS_InGameConnectionLost;
            state->SetModalType(STATE_CONNECTION_LOST);
            m_gxStateStack.PushState(state);
        } else {
            gxGameState *state = m_gxStateStack.CurrentState();
            if (state && state->isKindOf(STATE_PLAYING))
                CLevel::GetLevel()->OpenIngameMenu();
        }
        m_unk_58 = false;
        m_unk_59 = false;
    }

    if (m_unk_B6) {
        gxGameState *state = m_gxStateStack.CurrentState();
        if (state && state->isKindOf(STATE_PLAYING)) {
            CLevel::GetLevel()->OpenIngameMenu();
            m_unk_B6 = false;
        }
    }

    int time = g_device->m_timer->getRealTime();
    m_unk_74 = time - m_unk_78;
    m_unk_70 += m_unk_74;
    m_unk_78 = time;
    _Update(m_unk_74);

    if (m_unk_7C == 1 && !m_gxStateStack.CurrentState()->isKindOf(STATE_GAMELOFT_LIVE)
        && !m_gxStateStack.CurrentState()->isKindOf(STATE_CONNECTION_LOST)
        && !m_gxStateStack.CurrentState()->isKindOf(STATE_LOADING)
        && !m_gxStateStack.CurrentState()->isKindOf(STATE_IGP)
        && !m_gxStateStack.CurrentState()->isKindOf(STATE_LOGO))
        GLLGoOnline();

    if (!g_appleUserInfoSent && (XPlayerManager::GetInstance()->IsAvailable() || XPlayerManager::GetInstance()->IsLessThanMinVersion())) {
        const char *version = XPlayerManager::GetInstance()->GetGameVersion();
        const char *minVersion = XPlayerManager::GetInstance()->GetGameMinVersion();
        const char *latestVersion = XPlayerManager::GetInstance()->GetGameLatestVersion();
        printf("Version = %s Min = %s Latest = %s\n", version, minVersion, latestVersion);
        if (strcmp(version, latestVersion) < 0)
            CGameSettings::GetInstance()->m_unk_11 = true;
        g_appleUserInfoSent = true;
    }

    static unsigned int s_retryTimer = 0;
    if (glitch::os::Timer::getRealTime() - s_retryTimer > 3000) {
        s_retryTimer = glitch::os::Timer::getRealTime();
        StoreKitConnector::RetryRequestingProductData();
    }

    gxGameState *state = m_gxStateStack.CurrentState();
    if (state) {
        if (state->isKindOf(STATE_PLAYING)) {
            CFpsParticleSystemSceneNode::m_bInterrupt = false;
            if (CLevel::GetLevel()->m_unk_CC) {
                // plays the rest of the skipped cut scene in large steps
                m_unk_74 = 200;
                while (CLevel::GetLevel()->GetPlayerComponent()->m_unk_180 == PLAYER_STATE_CINEMATIC_SKIP
                       && m_gxStateStack.CurrentState()->isKindOf(STATE_PLAYING)) {
                    state->Update();
                    g_sceneManager->update(Application::GetInstance()->m_unk_74, false);
                }
                CLevel::GetLevel()->m_gameCamera->Update(0);
                CZone *zone = CLevel::GetLevel()->GetPlayer()->m_unk_CC;
                CZonesManager *zones = CLevel::GetLevel()->GetZonesManager();
                zones->m_unk_0 = zone;
                zones->m_unk_10 = false;
                CLevel::GetLevel()->m_unk_CC = false;
                state->ResetControls();
                m_gxStateStack.ResetTouch();
                Application::GetInstance()->m_unk_AC = false;
            }
        } else {
            CFpsParticleSystemSceneNode::m_bInterrupt = true;
        }

        state->Update();
        if (state != m_gxStateStack.CurrentState()) {
            m_unk_8C = true;
            return;
        }
        if (!state->isKindOf(STATE_CONNECTION_LOST))
            _Draw();
    }

    glitch::video::IVideoDriver *driver = g_device->m_nullDriver;
    if (m_unk_AF) {
        if (driver->getFPS() > 25)
            m_unk_AF = false;
    } else if (driver->getFPS() < 15) {
        m_unk_AF = true;
    }
}

void Application::_Update(int time)
{
    for (std::list<IUpdatable *>::iterator it = m_unk_3C.begin(); it != m_unk_3C.end(); ++it)
        UpdateObject(*it, time);

    if (MpManager::GetInstance()->GetComms())
        MpManager::GetInstance()->GetComms()->update();

    if (XPlayerManager::GetInstance())
        XPlayerManager::Singleton->Update();

    if (CLevel::s_bDebugInfo) {
        glitch::video::IVideoDriver *driver = g_device->m_nullDriver;
        const unsigned int textureBindings = driver->getTextureBindingCount();
        const unsigned int drawCalls = driver->getDrawCallCount();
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

void Application::mouseEvaluate()
{
    if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_PLAYING) && FlashManager::GetInstance()->GetCurrentMenuName() == "Hud"
        && CLevel::GetLevel()->GetPlayerComponent()->m_unk_180 != PLAYER_STATE_DEAD) {
        if (CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic()) {
            Application::GetInstance()->m_unk_98 = false;
            Application::GetInstance()->m_unk_99 = true;
        } else if (!g_bInterruptReceived_Pause) {
            Application::GetInstance()->m_unk_98 = true;
        }
    } else if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_LOADING) || Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_MAIN_MENU) || Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_INGAME_MENU)) {
        Application::GetInstance()->m_unk_99 = true;
    } else {
        Application::GetInstance()->m_unk_98 = false;
    }
}

void Application::GamepadCursorControlEvaluate()
{
    bool minigame = CMinigameControls::GetInstance() && CMinigameControls::GetInstance()->started()
        && (CMinigameControls::GetInstance()->m_unk_4C == 0 || CMinigameControls::GetInstance()->m_unk_4C == 1);

    if (Application::GetInstance()->CanUseGamepad() && Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_PLAYING)
        && FlashManager::GetInstance()->GetCurrentMenuName() == "Hud" && minigame)
        FlashManager::GetInstance()->SetGamepadMouseControl(true);
    else
        FlashManager::GetInstance()->SetGamepadMouseControl(false);
}

void Application::PlayTitleMusic()
{
    if (!VoxSoundManager::GetInstance()->IsPlaying("m_title"))
        VoxSoundManager::GetInstance()->Play("m_title", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
}

void Application::StopTitleMusic(int time)
{
    VoxSoundManager::GetInstance()->Stop("m_title", 2000);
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

void Application::Suspend()
{
    m_unk_50 = 12;
    m_unk_54 = 83;
    m_unk_B4 = !m_unk_B5;
    m_unk_58 = true;
    FlashManager::GetInstance()->SetInterrupted(true);
    if (TouchScreenMacOSX::GetInstance())
        TouchScreenMacOSX::GetInstance()->OnInterrupt();

    if (Application::GetInstance() && VoxSoundManager::GetInstance())
        VoxSoundManager::GetInstance()->SetMasterVolume(0.0f, 0.0f);

    if (Application::GetInstance() && (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_CUT_SCENE) || !Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_PLAYING)) && !Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_LOGO)) {
        if (VoxSoundManager::GetInstance())
            VoxSoundManager::GetInstance()->PauseAllSounds();
    }

    if (Application::GetInstance() && (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_LOADING) || Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_MAIN_MENU) || Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_INGAME_MENU))) {
        if (Application::GetInstance() && VoxSoundManager::GetInstance())
            VoxSoundManager::GetInstance()->PauseAllSounds();
    }

    if (Application::GetInstance() && Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_LOADING))
        m_unk_B6 = true;
}

void Application::Resume()
{
    m_unk_50 = 60;
    m_unk_54 = 16;
    m_unk_B4 = false;
    TrackingLog::GetInstance()->AddEntry(TRACK_APPLICATION_RESUMED, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1);
    m_gxStateStack.CurrentState();
    FlashManager::GetInstance()->SetInterrupted(false);
    Application::GetInstance();
    CGameSettings::GetInstance();

    if (Application::GetInstance() && VoxSoundManager::GetInstance())
        VoxSoundManager::GetInstance()->SetMasterVolume(CGameSettings::GetInstance()->m_unk_3C, 0.0f);

    if (Application::GetInstance() && !Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_CUT_SCENE) && !Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_PLAYING) && !Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_LOGO)) {
        if (VoxSoundManager::GetInstance())
            VoxSoundManager::GetInstance()->ResumeAllSounds();
    }

    if (Application::GetInstance() && Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_LOADING))
        m_unk_B6 = false;
}

void Application::LoadStrings(const char *name)
{
    int language = m_unk_88;
    if (language == LANGUAGE_NOT_SET)
        language = LANGUAGE_ENGLISH;
    const char *suffixes[LANGUAGE_COUNT] = { "_EN", "_FR", "_DE", "_IT", "_SP", "_JP", "_KR", "_CN", "_BR", "_RU" };
    if (language < LANGUAGE_ENGLISH || language >= LANGUAGE_COUNT)
        printf("assert %s failed(%d) %s\n", "loadLanguage >= LANG_EN && loadLanguage < LANG_COUNT", 888, APPLICATION_CPP);

    glitch::core::stringc path(name);
    path += suffixes[language];
    path += ".bin";
    glitch::io::IReadFile *stringFile = g_device->m_fileSystem->createAndOpenFile(path.c_str());
    if (!stringFile) {
        printf("assert %s failed(%d) %s\n", "false", 900, APPLICATION_CPP);
        return;
    }

    path = name;
    path += suffixes[language];
    path += ".off";
    glitch::io::IReadFile *offsetFile = g_device->m_fileSystem->createAndOpenFile(path.c_str());
    if (!offsetFile) {
        printf("assert %s failed(%d) %s\n", "false", 911, APPLICATION_CPP);
        return;
    }
    if (m_unk_44->LoadStringPack(stringFile, offsetFile)) {
        printf("assert %s failed(%d) %s\n", "false", 918, APPLICATION_CPP);
        return;
    }

    path = name;
    path += "_VOICE.bin";
    glitch::io::IReadFile *voiceFile = g_device->m_fileSystem->createAndOpenFile(path.c_str());
    if (!voiceFile) {
        printf("assert %s failed(%d) %s\n", "false", 929, APPLICATION_CPP);
        return;
    }

    path = name;
    path += "_VOICE.off";
    glitch::io::IReadFile *voiceOffsetFile = g_device->m_fileSystem->createAndOpenFile(path.c_str());
    if (m_unk_44->LoadVoicePack(voiceFile, voiceOffsetFile)) {
        printf("assert %s failed(%d) %s\n", "false", 946, APPLICATION_CPP);
        return;
    }

    path = name;
    glitch::io::IReadFile *mapFile = g_device->m_fileSystem->createAndOpenFile((path + "_map.bin").c_str());
    if (!mapFile) {
        (path + "_map.bin").c_str();
        printf("assert %s failed(%d) %s\n", "false", 956, APPLICATION_CPP);
        return;
    }
    if (m_unk_44->LoadStringMap(mapFile)) {
        printf("assert %s failed(%d) %s\n", "false", 963, APPLICATION_CPP);
        return;
    }

    stringFile->drop();
    offsetFile->drop();
    mapFile->drop();
    voiceFile->drop();
    voiceOffsetFile->drop();
}

void Application::SelfDestroy()
{
    Application *application = GetInstance();
    application->Quit();
    delete application;
}

void Application::Quit()
{
    SaveOnExit();
    g_device->setEventReceiver(0);
    MpManager::GetInstance()->MP_EndCommunication();
}

void Application::SaveOnExit()
{
    if (CGameSettings::Singleton)
        CGameSettings::Singleton->Save();
    if (CGameProgress::Singleton[0])
        CGameProgress::Singleton[0]->Save();
    if (TrackingLog::Singleton[0])
        TrackingLog::Singleton[0]->SaveLog();
}

void Application::SetGamepadId(long id)
{
    m_unk_B0 = id;
    if (id == -1)
        CGameSettings::GetInstance()->m_unk_78 = -1;
    else
        CGameSettings::GetInstance()->InitGamepad();
}

bool Application::CanUseGamepad()
{
    return m_unk_B0 != -1 && CGameSettings::GetInstance()->IsGamepadMapped(m_unk_B0) && CGameSettings::GetInstance()->m_unk_75;
}

Application *Application::CreateInstance()
{
    if (!app)
        app = new Application;
    return app;
}

void Application::PostInit()
{
    CSprite::ResetClip();
    MpProfile::GetInstance()->LoadProfile();
    MpProfile *profile = MpProfile::GetInstance();
    CGameProgress::GetInstance()->m_trophyManager.LoadMp(profile->m_unk_30, profile->m_unk_38, profile->m_unk_34, profile->m_unk_2C, profile->m_unk_24);
}

bool Application::ExistsSave()
{
    return CGameProgress::GetInstance()->m_unk_0 >= 0;
}

Application::~Application()
{
    if (m_unk_84) {
        delete m_unk_84;
        m_unk_84 = 0;
    }
}

bool Application::Save(const char *name)
{
    return SaveCheckPoint();
}

bool Application::SaveCheckPoint()
{
    Clear(m_memoryStream);
    int version = SAVE_VERSION;
    m_memoryStream->WriteData(&version, sizeof(version));

    CLevel *level = CLevel::GetLevel();
    bool saved = true;
    if (level)
        saved = level->Save(m_memoryStream);

    if (!CLevel::m_bNoSaveToDisk) {
        glitch::io::IWriteFile *file = g_device->m_fileSystem->createAndWriteFile("game_save.sav");
        if (!file)
            return false;
        file->write(m_memoryStream->m_unk_0, m_memoryStream->m_unk_8);
        file->drop();
    }
    return saved;
}

bool Application::Load()
{
    if (ExistsCheckPointSave())
        return LoadCheckPoint();
    return false;
}

bool Application::LoadCheckPoint()
{
    m_unk_60 = true;
    if (!CLevel::m_bNoSaveToDisk) {
        glitch::io::IReadFile *file = g_device->m_fileSystem->createAndOpenFile("game_save.sav");
        if (!file) {
            m_unk_60 = false;
            return false;
        }
        int size = file->getSize();
        void *data = m_memoryStream->GetData(size);
        file->read(data, size);
        file->drop();
    }

    Rewind(m_memoryStream);
    int version;
    m_memoryStream->ReadData(&version, sizeof(version));
    if (version != SAVE_VERSION) {
        if (!CLevel::m_bNoSaveToDisk)
            DeleteSaveGame();
        m_unk_60 = false;
        return false;
    }

    CLevel *level = CLevel::GetLevel();
    bool loaded = true;
    if (level)
        loaded = level->Load(m_memoryStream);
    m_unk_60 = false;
    return loaded;
}

bool Application::ExistsCheckPointSave()
{
    if (!CLevel::m_bNoSaveToDisk) {
        if (g_device->m_fileSystem->existFile("game_save.sav")) {
            glitch::io::IReadFile *file = g_device->m_fileSystem->createAndOpenFile("game_save.sav");
            if (file) {
                int version;
                file->read(&version, sizeof(version));
                file->drop();
                if (version == SAVE_VERSION)
                    return true;
                DeleteSaveGame();
            }
        }
        return false;
    }
    return m_memoryStream->m_unk_8 > 0;
}

bool Application::DeleteSaveGame()
{
    if (CLevel::m_bNoSaveToDisk) {
        Clear(m_memoryStream);
        return true;
    }
    char path[512];
    GetSaveFilePath(path, "game_save.sav");
    return remove(path) == 0;
}

void Application::DrawRectangle(glitch::video::SColor color, const glitch::core::recti &rect)
{
    glitch::video::IVideoDriver *driver = g_device->m_nullDriver;
    glitch::video::SColor colors[4] = { color, color, color, color };
    glitch::video::C2DDriver::set2DTexture(driver, 0, false);
    glitch::core::recti area(rect.UpperLeftCorner.X * GetDeviceScaleFactor(), rect.UpperLeftCorner.Y * GetDeviceScaleFactor(),
                             rect.LowerRightCorner.X * GetDeviceScaleFactor(), rect.LowerRightCorner.Y * GetDeviceScaleFactor());
    glitch::video::C2DDriver::draw2DRectangle(driver, area, area, colors, 0);
}

bool Application::LoadInterfaceData()
{
    glitch::io::IReadFile *file = g_device->m_fileSystem->createAndOpenFile("interface.sav");
    if (!file)
        return false;

    bool loaded = CLevel::GetLevel()->LoadInterface(file);
    file->drop();
    if (!loaded)
        DeleteInterfaceSave();
    return loaded;
}

Application *Application::GetInstance()
{
    if (!app)
        app = new Application;
    return app;
}

Application::Application()
    : m_unk_44(0)
    , m_unk_48(0)
    , m_unk_4C(0)
    , m_unk_58(false)
    , m_unk_59(false)
    , m_unk_61(false)
    , m_unk_6C(0)
    , m_unk_70(0)
    , m_unk_74(0)
    , m_unk_8C(false)
    , m_unk_90("localhost")
    , m_unk_94(3000)
    , m_unk_AF(false)
    , m_unk_B7(true)
{
    m_memoryStream = new CMemoryStream(MEMORY_STREAM_SIZE);
    m_unk_60 = false;
    m_unk_7C = 0;
    m_unk_80 = 0;
    m_unk_84 = 0;
    m_unk_88 = LANGUAGE_NOT_SET;
}

void Application::UnloadLevelStrings()
{
    if (m_unk_4C)
        m_unk_4C->FreeMemory();
}

void Application::_Draw()
{
    glitch::video::IVideoDriver *driver = g_device->m_nullDriver;
    gxGameState *state = m_gxStateStack.CurrentState();

    driver->setClearColor(glitch::video::SColor(255, 0, 0, 0));
    driver->beginScene();
    driver->clearBuffers(3);
    if (state)
        state->Render();
    FlashManager::GetInstance()->Draw();
    driver->endScene();
    driver->swapBuffers(0);
}

int Application::GetLevelIndexSP(const char *name)
{
    for (int i = 0; i != 12; ++i) {
        if (!strcmp(name, GetLevelInfoSP(i)->m_mapPath))
            return i;
    }
    return -1;
}

int Application::GetLevelIndexMP(const char *name)
{
    for (int i = 0; i != MULTIPLAYER_LEVEL_COUNT; ++i) {
        if (!strcmp(name, GetLevelInfoMP(i)->m_mapPath))
            return i;
    }
    return -1;
}

bool Application::DeleteInterfaceSave()
{
    char path[512];
    GetSaveFilePath(path, "interface.sav");
    return remove(path) == 0;
}

void Application::SetVersion(char *version)
{
    memcpy(VERSION, version, sizeof(VERSION));
}

void Application::GetVersion(char *version)
{
    memcpy(version, VERSION, sizeof(VERSION));
}

int S_GetTime()
{
    timeval now;
    gettimeofday(&now, 0);
    static int startSeconds = now.tv_sec;
    return (now.tv_sec - startSeconds) * 1000 + now.tv_usec / 1000;
}

void Application::UpdateLeftHanded()
{
}

void Application::SetOrientation(glitch::video::E_ORIENTATION orientation)
{
}
