#include "glitch/ps/PSConstants.h"
#include "game/GS_Loading.h"
#include "functions.h"
#include "globals.h"
#include "game/Application.h"
#include "game/C9mmSceneManager.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/CLobbySkin.h"
#include "game/CSpawnPointObject.h"
#include "game/CStrings.h"
#include "game/Comms.h"
#include "game/DeviceDetails.h"
#include "game/EvJoystick.h"
#include "game/EvTouchScreenPress.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GS_MainMenuLoading.h"
#include "game/GS_Test.h"
#include "game/GlobalEventManager.h"
#include "game/LevelInfo.h"
#include "game/LoadingFX.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerManager.h"
#include "glitch/IDevice.h"
#include "glitch/CTimer.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/scene/ICameraSceneNode.h"
#include "glitch/video/CNullDriver.h"
#include <algorithm>
#include <stdio.h>
#include <string.h>

struct SLevelInfoMP {
    const char *m_mapPath;
    const char *m_name;
    int m_nameId;
    int m_unk_C;
    int m_unk_10;
};

void OnArmorEquipped(int);

extern "C" bool MP_IsWLanEnabled();

namespace {

enum LoadingStep
{
    STEP_SHOW_TEXTS,
    STEP_CREATE_LEVEL
};

enum StringId
{
    STR_LOADING = 3,
    STR_DEATHMATCH = 605,
    STR_TEAM_DEATHMATCH = 606,
    STR_TIME_LIMIT = 738,
    STR_SCORE_LIMIT = 739,
    STR_PLAYERS = 740,
    STR_TAP_TO_CONTINUE = 1067,
    STR_NO_LIMIT = 1186,
    STR_NO_REWARD = 1290,
    STR_MINUTES = 1327
};

const int LEVEL_PARK = 3;
const int CONNECTION_LOST = -2;
const int CLIENT_SYNC_TIMEOUT = 30000;
const int NUMBER_SIZE = 31;

}

static inline const char *GetString(int id)
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    return strings->m_unk_0 + strings->m_unk_4[id];
}

static inline void UseMenuStrings()
{
    Application *application = Application::GetInstance();
    application->m_unk_44 = application->m_unk_48;
}

static inline void UseLevelStrings()
{
    Application *application = Application::GetInstance();
    application->m_unk_44 = application->m_unk_4C;
}

bool GS_Loading::isKindOf(int value)
{
    return value == 7;
}

GS_Loading::GS_Loading()
    : m_unk_18("")
    , m_unk_1C(-1)
    , m_unk_20("")
    , m_unk_24(-1)
    , m_loadingFX(0)
    , m_unk_34("txt")
    , m_unk_38("txt_title")
    , m_unk_3C("txt_situation")
    , m_unk_40("txt_objective")
    , m_gs_Test(0)
    , m_unk_48(0)
    , m_unk_4C(0)
    , m_unk_50(-1)
    , m_unk_54(0)
    , m_unk_58(false)
    , m_unk_59(false)
{
}

GS_Loading::~GS_Loading()
{
    GlobalEventManager::GetInstance()->detach(5, this);
    GlobalEventManager::GetInstance()->detach(0, this);
    GlobalEventManager::GetInstance()->detach(4, this);

    if (m_loadingFX) {
        m_loadingFX->Unload();
        RenderFX::ClearFonts(0);
        RenderFX::ClearGlyphTextureCaches(0);
        g_device->m_nullDriver->removeUnused();
        if (m_loadingFX) {
            delete m_loadingFX;
            m_loadingFX = 0;
        }
    }
}

void GS_Loading::Update()
{
    if (m_loadingFX && m_loadingFX->GetRoot())
        m_loadingFX->Update(Application::GetInstance()->m_unk_74, false);

    if (MpManager::GetInstance()->IsMultiplayerGame()) {
        int error = 0;
        if (MpManager::GetInstance()->IsOnline())
            error = XPlayerManager::GetInstance()->m_unk_4->m_unk_148;
        if ((MpManager::GetInstance()->IsWiFi() || MpManager::GetInstance()->IsOnline()) && !MP_IsWLanEnabled())
            error = CONNECTION_LOST;

        if (error == 0x4050 || error == 0x29 || error == 0x28 || error == 0x32 || error == CONNECTION_LOST) {
            Disconnect(error);
            HandleDisconnect();
            return;
        }

        if (!MpManager::GetInstance()->IsServer() && !MpManager::GetInstance()->GetComms()->IsDeviceConnected(0))
            Disconnect(CONNECTION_LOST);
    }

    if (m_unk_4C) {
        HandleDisconnect();
        return;
    }

    if (m_unk_2C == STEP_SHOW_TEXTS) {
        FlashManager::GetInstance()->SetInternalState(2);
        if (!MpManager::GetInstance()->IsMultiplayerGame() && m_unk_50 == LEVEL_PARK) {
            Application::GetInstance()->StopTitleMusic(500);
            VoxSoundManager::GetInstance()->Play("vfx_park_loading", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        } else {
            Application::GetInstance()->StopTitleMusic(2500);
        }

        if (m_loadingFX && m_loadingFX->GetRoot()) {
            char text[1024];
            UseMenuStrings();
            GXCharToChar(text, GetString(STR_LOADING), false);
            m_loadingFX->SetText(m_unk_34.c_str(), text, true);

            if (MpManager::GetInstance()->IsMultiplayerGame()) {
                GXCharToChar(text, GetString(GetLevelInfoMP(m_unk_50)->m_nameId), false);
                m_loadingFX->SetText(m_unk_38.c_str(), text, true);
                GXCharToChar(text, GetString(GetLevelInfoMP(m_unk_50)->m_unk_C), true);
                m_loadingFX->SetText(m_unk_3C.c_str(), "", true);
                GXCharToChar(text, GetString(GetLevelInfoMP(m_unk_50)->m_unk_10), false);
                m_loadingFX->SetText(m_unk_40.c_str(), text, true);
            } else {
                float scale = 1.0f;
                if ((m_unk_50 == LEVEL_PARK || m_unk_50 == 0) && Application::GetInstance()->m_unk_88 == 9)
                    scale = 0.88f;
                GXCharToChar(text, GetString(GetLevelInfoSP(m_unk_50)->m_nameId), false);
                m_loadingFX->SetText(m_unk_38.c_str(), text, true);
                GXCharToChar(text, GetString(GetLevelInfoSP(m_unk_50)->m_unk_C), true);
                m_loadingFX->SetText(m_unk_3C.c_str(), text, true, scale);
                GXCharToChar(text, GetString(GetLevelInfoSP(m_unk_50)->m_unk_10), false);
                m_loadingFX->SetText(m_unk_40.c_str(), text, true);
            }
        }
        ++m_unk_2C;
        return;
    }

    if (m_unk_2C == STEP_CREATE_LEVEL) {
        UseLevelStrings();
        const char *strings = m_unk_20.c_str();
        Application::GetInstance()->LoadStrings(strings);
        UseMenuStrings();

        m_level = new CLevel(false);
        FlashManager::GetInstance()->SetInternalState(1);
        FlashManager::GetInstance()->PushMenu("Hud", false);
        FlashManager::GetInstance()->SetVisible(false);
        m_level->m_unk_84 = m_unk_24;
        if (m_unk_24 != -1)
            CSpawnPointObject::startPointSet[0] = true;
        g_sceneManager->setActiveCamera(
            static_cast<glitch::scene::ICameraSceneNode *>(g_sceneManager->addSceneNode("camera", 0)));
        m_unk_28 = m_level->InitLoading(m_unk_18.c_str());
        UseLevelStrings();
        UseMenuStrings();
        ++m_unk_2C;
    }

    if (m_unk_54 > 0)
        m_unk_54 -= Application::GetInstance()->m_unk_74;

    if (!m_unk_58) {
        if (m_level->LoadStep())
            return;

        if (!m_gs_Test) {
            m_gs_Test = new GS_Test();
            m_gs_Test->m_level = m_level;
        }
        m_gs_Test->m_level->Init();
        m_unk_58 = true;

        bool isMultiplayer = MpManager::GetInstance()->IsMultiplayerGame();
        if (isMultiplayer)
            m_unk_59 = true;
        if (m_unk_50)
            m_unk_54 = 1500;

        char text[1024];
        GXCharToChar(text, GetString(STR_TAP_TO_CONTINUE), false);
        m_loadingFX->SetText("txt_continue", text, true);
        m_loadingFX->SetVisible("txt", isMultiplayer);
        m_loadingFX->SetVisible("circle", isMultiplayer);
        m_loadingFX->SetVisible("txt_continue", !isMultiplayer);
        m_loadingFX->SetVisible("splatter_anim", true);
        m_level->LoadPVS();
        return;
    }

    if (!m_unk_59 || m_unk_54 > 0)
        return;

    if (MpManager::GetInstance()->IsMultiplayerGame())
        MpManager::GetInstance()->MP_HandleIncomingMessages();

    if (MpManager::GetInstance()->IsMultiplayerGame()) {
        if (!MpManager::GetInstance()->IsServer()) {
            if (!MpManager::GetInstance()->MP_ClientSync()) {
                m_unk_48 += Application::GetInstance()->m_unk_74;
                if (m_unk_48 > CLIENT_SYNC_TIMEOUT) {
                    Disconnect(CONNECTION_LOST);
                    HandleDisconnect();
                }
                return;
            }
            MpManager::GetInstance()->MP_ClientAddRequestRespawnMessage();
        }

        g_sceneManager->switchToNormalCamera();
        CGameProgress::GetInstance()->m_trophyManager.OnMpMatchStarted();
        Menus::OnArmorEquipped(4);

        if (MpManager::GetInstance()->IsServer() && MpManager::GetInstance()->IsBluetooth()) {
            for (int i = 0; i < 30; ++i) {
                if (MpManager::GetInstance()->GetComms()->IsDeviceConnected(i)) {
                    char *device = reinterpret_cast<char *>(MpManager::GetInstance()->GetComms()->m_unk_5C[i]);
                    MpManager::GetInstance()->MP_ModifyPlayerDetailsWithDevice(device, i);
                    MpManager::GetInstance()->MP_ServerSendGameInfo(i);
                    MpManager::GetInstance()->MP_ServerSendPlayerInfo(i, false);
                }
            }
        }
    }

    glitch::CTimer *timer = g_device->m_timer;
    Application::GetInstance()->m_unk_78 = timer->getRealTime();

    if (m_loadingFX) {
        m_loadingFX->Unload();
        RenderFX::ClearFonts(0);
        RenderFX::ClearGlyphTextureCaches(0);
        if (m_loadingFX) {
            delete m_loadingFX;
            m_loadingFX = 0;
        }
    }

    FlashManager::GetInstance()->SetVisible(true);
    m_gs_Test->ResetControls();
    Application::GetInstance()->m_gxStateStack.ResetTouch();
    GS_Test *state = m_gs_Test;
    Application::GetInstance()->m_gxStateStack.ClearStateStack();
    Application::GetInstance()->m_gxStateStack.PushState(state);
    FlashManager::GetInstance()->GetEvManager()->ClearAllEvents();

    if (!MpManager::GetInstance()->IsMultiplayerGame() && m_unk_50 == LEVEL_PARK)
        VoxSoundManager::GetInstance()->Stop("vfx_park_loading", 0);
    VoxSoundManager::GetInstance()->Play("sfx_start_game", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
}

void GS_Loading::Disconnect(int error)
{
    MpManager::GetInstance()->MP_EndCommunication();
    m_unk_4C = error;
}

int GS_Loading::Create()
{
    bool isMultiplayer = MpManager::GetInstance()->IsMultiplayerGame();
    m_unk_2C = STEP_SHOW_TEXTS;
    m_unk_58 = false;
    m_unk_48 = 0;
    FlashManager::GetInstance()->SetVisible(false);

    GlobalEventManager::GetInstance()->attach(5, this);
    GlobalEventManager::GetInstance()->attach(0, this);
    GlobalEventManager::GetInstance()->attach(4, this);

    if (isMultiplayer) {
        const char *level = m_unk_18.c_str();
        m_unk_50 = Application::GetInstance()->GetLevelIndexMP(level);
        m_unk_1C = GetLevelInfoMP(m_unk_50)->m_nameId;
        m_unk_20 = GetLevelInfoMP(m_unk_50)->m_name;
    } else {
        const char *level = m_unk_18.c_str();
        m_unk_50 = Application::GetInstance()->GetLevelIndexSP(level);
        m_unk_1C = GetLevelInfoSP(m_unk_50)->m_nameId;
        m_unk_20 = GetLevelInfoSP(m_unk_50)->m_name;
    }

    if (m_unk_50 < 0) {
        m_unk_50 = 0;
        m_unk_20 = GetLevelInfoSP(0)->m_nameId;
        m_unk_20 = GetLevelInfoSP(0)->m_name;
    }

    CGameSettings::GetInstance()->m_unk_10 = m_unk_50 != LEVEL_PARK && m_unk_50 > 0;

    char texture[64];
    if (isMultiplayer)
        sprintf(texture, "loadingMP%02d.tga", m_unk_50 + 1);
    else
        sprintf(texture, "loading%02d.tga", std::min(m_unk_50 + 1, 12));
    FlashManager::GetInstance()->s_loadingTexture = texture;

    const char *fileName = "loading.swf";
    if (Is1024x768Res() && g_device->m_fileSystem->existFile("loading_iPad.swf"))
        fileName = "loading_iPad.swf";
    if (g_device->m_fileSystem->existFile("loading_Mac.swf"))
        fileName = "loading_Mac.swf";

    m_loadingFX = new LoadingFX();
    RenderFX::InitializationParameters &parameters = m_loadingFX->m_initializationParameters;
    glitch::video::CNullDriver *driver = g_device->m_nullDriver;
    parameters.m_unk_20 = 1.0f;
    parameters.m_unk_1C = true;
    parameters.m_unk_18 = 0;
    parameters.m_unk_14 = 0;
    parameters.m_unk_10 = 512;
    parameters.m_unk_C = 512;
    parameters.m_unk_8 = 0;
    parameters.m_unk_4 = FlashManager::TextureLoaderCallback;
    parameters.m_unk_0 = reinterpret_cast<int>(driver);
    m_loadingFX->Load(fileName, 0);
    m_loadingFX->SetVisible("txt_continue", false);
    m_loadingFX->SetVisible("splatter_anim", false);

    if (!isMultiplayer) {
        m_loadingFX->SetVisible("mp_texts", false);
        return 1;
    }

    m_loadingFX->SetVisible("mp_texts", true);

    char text[1024];
    strcpy(text, reinterpret_cast<const char *>(MpManager::GetInstance()->m_comms->m_unk_5C[0]));
    m_loadingFX->SetText("txt_mphostname", text, false);

    if (MpManager::GetInstance()->m_unk_C == 1)
        GXCharToChar(text, GetString(STR_TEAM_DEATHMATCH), false);
    else
        GXCharToChar(text, GetString(STR_DEATHMATCH), false);
    m_loadingFX->SetText("txt_mpgametype", text, false);

    GXCharToChar(text, GetString(STR_TIME_LIMIT), false);
    m_loadingFX->SetText("txt_mptimelimit", text, false);
    int timeLimit = MpManager::GetInstance()->m_unk_10;
    if (timeLimit) {
        FormatNumber(text, timeLimit, NUMBER_SIZE, true);
        char minutes[512];
        GXCharToChar(minutes, GetString(STR_MINUTES), false);
        strcat(text, " ");
        strcat(text, minutes);
    } else {
        GXCharToChar(text, GetString(STR_NO_LIMIT), false);
    }
    m_loadingFX->SetText("txt_mptimelimit_data", text, false);

    GXCharToChar(text, GetString(STR_SCORE_LIMIT), false);
    m_loadingFX->SetText("txt_mpscorelimit", text, false);
    int scoreLimit = MpManager::GetInstance()->m_unk_14;
    if (scoreLimit)
        FormatNumber(text, scoreLimit, NUMBER_SIZE, true);
    else
        GXCharToChar(text, GetString(STR_NO_LIMIT), false);
    m_loadingFX->SetText("txt_mpscorelimit_data", text, false);

    GXCharToChar(text, GetString(STR_PLAYERS), false);
    m_loadingFX->SetText("txt_mpplayersnum", text, false);

    MpManager *manager = MpManager::GetInstance();
    int playerCount = manager->m_comms->m_unk_5C[0]->m_unk_14_text[1];
    if (manager->IsLocal())
        ++playerCount;
    FormatNumber(text, playerCount, NUMBER_SIZE, true);
    strcat(text, "/");

    char maxPlayers[32];
    MpManager::GetInstance();
    FormatNumber(maxPlayers,
        MpManager::GetInstance()->IsOnline() ? MpManager::GetInstance()->m_comms->m_unk_5C[0]->m_unk_14_text[2]
                                             : MpManager::GetInstance()->m_unk_18,
        NUMBER_SIZE, true);
    strcat(text, maxPlayers);
    m_loadingFX->SetText("txt_mpplayersnum_data", text, false);
    m_loadingFX->SetVisible("txt_mpadvanced", false);

    if (MpManager::GetInstance()->IsLocal() || MpManager::GetInstance()->m_unk_28)
        GXCharToChar(text, GetString(STR_NO_REWARD), false);
    else
        text[0] = 0;
    m_loadingFX->SetText("txt_mpnoreward", text, false);
    return 1;
}

void GS_Loading::HandleDisconnect()
{
    MpManager::GetInstance()->m_unk_4DC = m_unk_4C;
    if (m_unk_4C) {
        CGameSettings::GetInstance()->m_unk_68 = 0;
        MpManager::GetInstance()->m_unk_0 = 0;
    }

    Application::GetInstance()->m_gxStateStack.ClearStateStack();
    GS_MainMenuLoading *state = new GS_MainMenuLoading(false);
    Application::GetInstance()->m_gxStateStack.PushState(state);
    Application::GetInstance()->m_gxStateStack.ResetTouch();
}

void GS_Loading::onEvent(const IEvent *event, const EventManager *)
{
    enum { BUTTON_UP = 20, BUTTON_DOWN, BUTTON_LEFT, BUTTON_RIGHT };

    if (event->m_unk_4 == EVENT_TOUCH_PRESS) {
        if (m_unk_58 && !static_cast<const EvTouchScreenPress *>(event)->m_isPressed)
            m_unk_59 = true;
    } else if (event->m_unk_4 == EVENT_KEYBOARD) {
        if (m_unk_58 && !static_cast<const EvKeyboard *>(event)->m_pressed)
            m_unk_59 = true;
    } else if (event->m_unk_4 == EVENT_JOYSTICK && Application::GetInstance()->CanUseGamepad()) {
        const EvJoystick *joystick = static_cast<const EvJoystick *>(event);
        const int button = CGameSettings::GetInstance()->GetBtnIDfromCurrentGamepad(joystick->m_control);
        if (m_unk_58 && joystick->m_value == 1.0f) {
            if (button == BUTTON_UP)
                return;
            if (button == BUTTON_DOWN)
                return;
            if (button == BUTTON_LEFT)
                return;
            if (button == BUTTON_RIGHT)
                return;
            m_unk_59 = true;
        }
    }
}

void GS_Loading::Release()
{
    CGameSettings *gameSettings = CGameSettings::GetInstance();
    gameSettings->m_unk_10 = 0;
    g_device->m_nullDriver->removeUnused();
}

void GS_Loading::Render()
{
    if (!m_loadingFX || !m_loadingFX->GetRoot())
        return;

    float height = static_cast<float>(g_ScreenH);
    float heightScale = GetDeviceScaleFactor();
    float width = static_cast<float>(g_ScreenW);
    float widthScale = GetDeviceScaleFactor();
    m_loadingFX->SetViewport(0, 0,
        static_cast<int>(width * widthScale),
        static_cast<int>(height * heightScale));
    m_loadingFX->Render();
}

void GS_Loading::Resume()
{
}
