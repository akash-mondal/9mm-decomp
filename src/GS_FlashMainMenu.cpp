#include "glitch/ps/PSConstants.h"
#include "game/GS_FlashMainMenu.h"
#include "functions.h"
#include "globals.h"
#include "Menus/MainMenuConfirm.h"
#include "game/Application.h"
#include "game/C9mmSceneManager.h"
#include "game/CGLLive.h"
#include "game/CGameObject.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/CLobbyParameterAndQuery.h"
#include "game/CLobbySkin.h"
#include "game/COnline.h"
#include "game/CSpawnPointObject.h"
#include "game/FlashManager.h"
#include "game/GLXPlayerLogin.h"
#include "game/MpManager.h"
#include "game/TrackingLog.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerLeaderBoard.h"
#include "game/XPlayerManager.h"
#include "game/_ROOM_INFO.h"
#include "glitch/IDevice.h"
#include "glitch/scene/ICameraSceneNode.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/CNullDriver.h"
#include <stdio.h>

extern "C" bool MP_IsWLanEnabled();
extern "C" void XP_API_MEMSET(void *, int, unsigned int);

enum ConfirmAction
{
    CONFIRM_KICKED = 0x17,
    CONFIRM_CONNECTION_LOST = 0x18,
    CONFIRM_NO_WIFI = 0x1d
};

const int DEBUG_ONLINE = 8;
const int DISCONNECT_KICKED = 0x4050;

bool GS_FlashMainMenu::s_showSplash = true;
bool GS_FlashMainMenu::s_showIntro = false;
bool GS_FlashMainMenu::s_showCredits = false;
bool GS_FlashMainMenu::s_showDisplay = false;

bool GS_FlashMainMenu::isKindOf(int kind)
{
    return kind == 3;
}

int GS_FlashMainMenu::Create()
{
    const glitch::video::E_ORIENTATION orientation = CGameSettings::GetInstance()->m_unk_0;
    if (m_unk_1D) {
        Application::GetInstance()->SetOrientation(orientation);
        FlashManager::GetInstance()->SetInternalState(0);
    }

    if (CGameSettings::GetInstance()->m_unk_8 == 0)
        TrackingLog::GetInstance()->SendData();

    if (s_showIntro) {
        s_showIntro = false;
        FlashManager::GetInstance()->PushMenu("MainMenuFlashScreen", false);
        CGameSettings::GetInstance()->m_unk_8 = 1;
        if (Application::GetInstance()->m_unk_88 == -1)
            FlashManager::GetInstance()->PushMenu("LanguageSelectMenu", false);
    } else if (s_showCredits) {
        s_showCredits = false;
        FlashManager::GetInstance()->PushMenu("MainMenu", false);
        FlashManager::GetInstance()->PushMenu("MainMenuCredits", false);
    } else if (s_showDisplay) {
        FlashManager::GetInstance()->PushMenu("MainMenu", false);
        FlashManager::GetInstance()->PushMenu("OptionsMenu", false);
        FlashManager::GetInstance()->PushMenu("MainMenuDisplay", false);
        s_showDisplay = false;
    } else {
        int startMenu = CGameSettings::GetInstance()->m_unk_8;
        if (startMenu == 0) {
            FlashManager::GetInstance()->PushMenu("MainMenu", false);
            if (Application::GetInstance()->GetInstance()->m_unk_7C == 2) {
                if (!MP_IsWLanEnabled()) {
                    FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
                    FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_NO_WIFI);
                    FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
                    Application::GetInstance()->GetInstance()->m_unk_7C = 0;
                } else {
                    FlashManager::GetInstance()->PushMenu("MultiplayerMenu", false);
                    FlashManager::GetInstance()->PushMenu("OnlineLogin", false);
                }
            } else {
                MpManager *manager = MpManager::GetInstance();
                if (manager->m_unk_4DB) {
                    manager->m_unk_4DB = false;
                    FlashManager::GetInstance()->PushMenu("MultiplayerMenu", false);
                    FlashManager::GetInstance()->PushMenu("OnlineLogin", false);
                } else {
                    int lastMenu = CGameSettings::GetInstance()->m_unk_68;
                    if (lastMenu != 0) {
                        if (lastMenu == 1) {
                            FLASH_DBG(DEBUG_ONLINE, "BACK TO ONLINE");
                            FlashManager::GetInstance()->PushMenu("OnlineLogin", false);
                            MpManager::GetInstance()->m_unk_0 = 1;
                            FlashManager::GetInstance()->PushMenu("OnlineGameMenu", false);
                            FlashManager::GetInstance()->PushMenu("OnlineAdvancedMenu", false);
                        } else if (lastMenu == 2) {
                            FLASH_DBG(DEBUG_ONLINE, "BACK TO ONLINE");
                            FlashManager::GetInstance()->PushMenu("OnlineLogin", false);
                            MpManager::GetInstance()->m_unk_0 = 1;
                            FlashManager::GetInstance()->PushMenu("OnlineGameMenu", false);
                            FlashManager::GetInstance()->PushMenu("OnlineAdvancedMenu", false);
                            FlashManager::GetInstance()->PushMenu("OnlineServerList", false);
                        } else if (lastMenu == 3) {
                            MpManager::GetInstance()->MP_ResetGameDetails();
                            MpManager::GetInstance()->m_unk_0 = 2;
                            FlashManager::GetInstance()->PushMenu("MultiplayerMenu", false);
                            FlashManager::GetInstance()->PushMenu("LocalGameMenu", false);
                            FlashManager::GetInstance()->PushMenu("CreateGameMenu", false);
                        } else if (lastMenu == 4) {
                            MpManager::GetInstance()->m_unk_0 = 2;
                            FlashManager::GetInstance()->PushMenu("MultiplayerMenu", false);
                            FlashManager::GetInstance()->PushMenu("LocalGameMenu", false);
                            FlashManager::GetInstance()->PushMenu("JoinGameMenu", false);
                        } else if (lastMenu == 5) {
                            MpManager::GetInstance()->MP_ResetGameDetails();
                            MpManager::GetInstance()->m_unk_0 = 3;
                            FlashManager::GetInstance()->PushMenu("MultiplayerMenu", false);
                            FlashManager::GetInstance()->PushMenu("LocalGameMenu", false);
                            FlashManager::GetInstance()->PushMenu("CreateGameMenu", false);
                        } else if (lastMenu == 6) {
                            MpManager::GetInstance()->m_unk_0 = 3;
                            FlashManager::GetInstance()->PushMenu("MultiplayerMenu", false);
                            FlashManager::GetInstance()->PushMenu("LocalGameMenu", false);
                            FlashManager::GetInstance()->PushMenu("JoinGameMenuBT", false);
                        }
                    } else if (MpManager::GetInstance()->IsOnline()) {
                        if (XPlayerManager::GetInstance()->m_cglLive->m_unk_4->m_unk_40)
                            MpManager::GetInstance()->m_unk_4D8 = true;
                        FlashManager::GetInstance()->PushMenu("MultiplayerMenu", false);
                        FlashManager::GetInstance()->PushMenu("OnlineLogin", false);
                        if (XPlayerManager::GetInstance()->m_cglLive->m_unk_4->m_unk_40) {
                            FlashManager::GetInstance()->PushMenu("OnlineGameMenu", false);
                            MpManager *game = MpManager::GetInstance();
                            if (game->m_unk_4D9) {
                                if (game->m_unk_4DA) {
                                    if (XPlayerManager::GetInstance()->m_unk_4->m_unk_190 == 1) {
                                        sscanf(XPlayerManager::GetInstance()->m_unk_4->m__ROOM_INFO->m_unk_20, "%d|%d|%d|%d|%d|%d|%d|%d",
                                            &MpManager::GetInstance()->m_unk_C, &MpManager::GetInstance()->m_unk_8, &MpManager::GetInstance()->m_unk_10,
                                            &MpManager::GetInstance()->m_unk_14, &MpManager::GetInstance()->m_unk_1C, &MpManager::GetInstance()->m_unk_18,
                                            &MpManager::GetInstance()->m_unk_24, &MpManager::GetInstance()->m_unk_28);
                                    
                                        int previousMap = MpManager::GetInstance()->m_unk_8;
                                        while (MpManager::GetInstance()->m_unk_8 == previousMap)
                                            MpManager::GetInstance()->m_unk_8 = random(4);

                                        int xp = XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardXP();
                                        CLobbyParameterAndQuery *parameters = new CLobbyParameterAndQuery();
                                        char gameType[20] = {0};
                                        sprintf(gameType, "%d", MpManager::GetInstance()->m_unk_C);
                                        parameters->SetParameterValue(0, gameType);
                                        char map[20] = {0};
                                        sprintf(map, "%d", MpManager::GetInstance()->m_unk_8);
                                        parameters->SetParameterValue(1, map);
                                        char timeLimit[20] = {0};
                                        sprintf(timeLimit, "%d", MpManager::GetInstance()->m_unk_10);
                                        parameters->SetParameterValue(2, timeLimit);
                                        char killLimit[20] = {0};
                                        sprintf(killLimit, "%d", MpManager::GetInstance()->m_unk_14);
                                        parameters->SetParameterValue(3, killLimit);
                                        char mode[20] = {0};
                                        sprintf(mode, "%d", MpManager::GetInstance()->m_unk_1C);
                                        parameters->SetParameterValue(4, mode);
                                        char maxPlayers[20] = {0};
                                        sprintf(maxPlayers, "%d", MpManager::GetInstance()->m_unk_18);
                                        parameters->SetParameterValue(5, maxPlayers);
                                    
                                        char game[30] = {0};
                                        sprintf(game, "%d|%d|%d|%d|%d|%d|%d|%d",
                                            MpManager::GetInstance()->m_unk_C, MpManager::GetInstance()->m_unk_8, MpManager::GetInstance()->m_unk_10,
                                            MpManager::GetInstance()->m_unk_14, MpManager::GetInstance()->m_unk_1C, MpManager::GetInstance()->m_unk_18,
                                            MpManager::GetInstance()->m_unk_24, MpManager::GetInstance()->m_unk_28);

                                        char playerInfo[20] = {0};
                                        XP_API_MEMSET(playerInfo, 0, sizeof(playerInfo));
                                        sprintf(playerInfo, "%d|%d|%d", 0, 0, xp);
                                        XPlayerManager::GetInstance();
                                    
                                        CLobbySkin *lobby = XPlayerManager::GetInstance()->m_unk_4;
                                        lobby->m__ROOM_INFO->m_unk_C = 1;
                                        lobby->m__ROOM_INFO->m_unk_E = MpManager::GetInstance()->m_unk_18;
                                        XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(static_cast<LobbyState>(14), static_cast<LobbyState>(3));
                                        XPlayerManager::GetInstance()->m_unk_4->IsHandleEventSetGameParam(game, parameters);
                                        delete parameters;
                                    }
                                    FlashManager::GetInstance()->PushMenu("OnlineConnectToServer", false);
                                } else {
                                    FlashManager::GetInstance()->PushMenu("OnlineAdvancedMenu", false);
                                    if (XPlayerManager::GetInstance()->m_unk_4->m_unk_190 != 1)
                                        FlashManager::GetInstance()->PushMenu("OnlineConnectToServer", false);
                                }
                            }
                        }
                    }
                }
            }
        } else if (startMenu == 2) {
            Application::GetInstance()->ExistsSave();
            FlashManager::GetInstance()->PushMenu("MainMenu", false);
            FlashManager::GetInstance()->PushMenu("OptionsMenu", false);
            CGameSettings::GetInstance()->m_unk_8 = 0;
        }
    }

    int error = MpManager::GetInstance()->m_unk_4DC;
    if (error) {
        if (error == DISCONNECT_KICKED) {
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_KICKED);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
        } else {
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_CONNECTION_LOST);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
        }
        MpManager::GetInstance()->m_unk_4DC = 0;
    }

    if (FlashManager::GetInstance()->AreAnimsEnabled())
        FlashManager::GetInstance()->EnableAnims(false);

    if (m_unk_1D) {
        m_level = new CLevel(true);
        if (s_showDisplay)
            s_showDisplay = false;
        else
            VoxSoundManager::GetInstance()->StopAllSounds(100);
        m_level->m_unk_84 = -1;
        CSpawnPointObject::startPointSet[0] = false;
        g_sceneManager->setActiveCamera(
            static_cast<glitch::scene::ICameraSceneNode *>(g_sceneManager->addSceneNode("camera", 0)));
        m_unk_18 = m_level->InitLoading("main_menu.lvc");
        while (m_level->LoadStep()) {
        }
        m_level->Init();
        m_level->GetPlayer()->Enable(false);
    }

    m_unk_1C = true;
    Application::GetInstance()->PlayTitleMusic();
    m_flashCharacter = FlashCharacter("txt_fps_mainmenu", false);
    m_flashCharacter.SetVisible(CLevel::s_bDebugInfo);
    return 0;
}

void GS_FlashMainMenu::Update()
{
    if (m_level != NULL && m_unk_1C)
        m_level->Update();

    if (CLevel::s_bDebugInfo) {
        std::string debugText = FlashManager::GetInstance()->m_unk_AC;
        debugText += "\n";
        debugText += FlashManager::GetInstance()->m_unk_B0;
        m_flashCharacter.SetText(debugText.c_str(), true);
    }
}

GS_FlashMainMenu::~GS_FlashMainMenu()
{
    glitch::video::IVideoDriver *driver = g_device->m_nullDriver;
    boost::intrusive_ptr<glitch::video::CMaterial> material =
        driver->m_unk_B4->getMaterialInstance(static_cast<glitch::video::E_MATERIAL_TYPE>(0), true);
    driver->setMaterial(material, 0);
    driver->removeUnused();
}

void GS_FlashMainMenu::Release()
{
    if (m_level != NULL) {
        delete m_level;
        m_level = NULL;
    }
    FlashManager::GetInstance()->SetInternalState(2);
}

GS_FlashMainMenu::GS_FlashMainMenu(bool showIntro)
    : m_level(NULL), m_unk_1C(true), m_unk_1D(showIntro)
{
}

void GS_FlashMainMenu::Render()
{
    if (m_level && m_unk_1C) {
        m_level->Render();
    }
}

void GS_FlashMainMenu::StartUpdateAndRender()
{
    m_unk_1C = true;
}

void GS_FlashMainMenu::StopUpdateAndRender()
{
    m_unk_1C = false;
}

void GS_FlashMainMenu::onEvent(const IEvent *, const EventManager *)
{
}

void GS_FlashMainMenu::Resume()
{
}
