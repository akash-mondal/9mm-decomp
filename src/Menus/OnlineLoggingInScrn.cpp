#include "glitch/ps/PSConstants.h"

#include "Menus/OnlineLoggingInScrn.h"

#include "Menus/MainMenuConfirm.h"

#include "game/Application.h"

#include "game/CGLLive.h"

#include "game/CLobbySkin.h"

#include "game/COnline.h"

#include "game/CServerConfig.h"

#include "game/CStrings.h"

#include "game/FlashButton.h"

#include "game/FlashEventManager.h"

#include "game/FlashManager.h"

#include "game/GLXPlayerSereverConfig.h"

#include "game/GLXPlayerUser.h"

#include "game/MenuWidget.h"

#include "game/MpManager.h"

#include "game/VoxSoundManager.h"

#include "game/XPlayerLeaderBoard.h"

#include "game/XPlayerManager.h"

#include "glitch/IDevice.h"

#include "glitch/core/vector3d.h"

#include "glitch/io/IFileSystem.h"

#include "glitch/io/IReadFile.h"

#include "glitch/video/CNullDriver.h"

#include "glitch/video/CTextureManager.h"

#include "glitch/video/ITexture.h"

#include <cstdio>

#include <cstring>

#include <string>

extern glitch::IDevice *g_device;

void FLASH_DBG(int, char *, ...);

void GXCharToChar(char *, const char *, bool);

enum
{
    EVENT_CLICK = 2,
    BUTTON_BACK = 260,
    MENU_ONLINE = 25,

    STATE_NONE = 0,
    STATE_START = 1,
    STATE_LOGIN = 2,
    STATE_CONNECT_LOBBY = 3,
    STATE_GET_RANKING = 4,
    STATE_SYNC_PROGRESS = 5,
    STATE_GET_AVATAR = 6,
    STATE_DOWNLOAD_AVATAR = 7,

    LOGIN_PENDING = -1,
    LOGIN_SUCCESS = 0,
    LOGIN_WRONG_PASSWORD = 0x1b,
    LOGIN_USER_BANNED = 0x31,
    LOGIN_USER_NOT_FOUND = 0x43,

    CONFIRM_NEW_VERSION = 13,
    CONFIRM_LOGIN_FAILED = 15,
    CONFIRM_LOGIN_16 = 16,
    CONFIRM_LOGIN_17 = 17,
    CONFIRM_LOGIN_18 = 18,

    CONFIG_LOADING = 1,
    CONFIG_NEW_VERSION = 0x65,

    CONNECTION_READY = 2,
    CONNECTION_FAILED = 3,

    RANKING_1 = 1,
    RANKING_3 = 3,
    RANKING_RECEIVED = 5,
    RANKING_FAILED = 10,

    // what the program was started for: a page or a room of a friend
    AUTO_START = 2,
    AUTO_LOGIN = 3,
    AUTO_ADVANCED_MENU = 1,
    AUTO_JOIN_ROOM = 2
};

static const char *GetString(int id)
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    return strings->m_unk_0 + strings->m_unk_4[id];
}

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

#define GetRankingState() (XPlayerManager::GetInstance(), XPlayerManager::GetInstance()->m_online->m_unk_4->getLeaderboardState())


namespace Menus {
bool OnlineLoggingInScrn::Notify(const MenuWidget *, int)
{
    return true;
}
}

namespace Menus {
void OnlineLoggingInScrn::LostFocus()
{
    MenuState::LostFocus();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}
}

namespace Menus {
OnlineLoggingInScrn::~OnlineLoggingInScrn()
{
}
}

namespace Menus {
OnlineLoggingInScrn::OnlineLoggingInScrn()
    : MenuState("OnlineLoggingInScrn")
    , m_unk_C4(STATE_NONE)
    , m_unk_C8(LOGIN_PENDING)
{
    m_unk_90.push_back(MENU_ONLINE);
    m_unk_5C.push_back(new FlashButton("btn_back", BUTTON_BACK, "txt_back", 764, false, false));
}
}

namespace Menus {
void OnlineLoggingInScrn::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    char text[1024];
    GXCharToChar(text, GetString(1048), false);
    flash->SetText("txt_loggingin", text, false);
    flash->SetVisible("txt_loggingin", true, false);
    GetFlashEventManager()->SetHandler(this);

    m_unk_C4 = STATE_START;
    m_unk_C8 = LOGIN_PENDING;
    CServerConfig *config = XPlayerManager::GetInstance()->m_serverConfig;
    if (config && config->m_unk_C != CONFIG_NEW_VERSION)
        config->m_unk_C = 0;
}
}

namespace Menus {
void OnlineLoggingInScrn::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_CLICK || event.m_unk_20 != BUTTON_BACK)
        return;

    Application::GetInstance()->m_unk_7C = 0;
    if (XPlayerManager::GetInstance()->IsAvailable() && XPlayerManager::GetInstance()->m_cglLive)
        XPlayerManager::GetInstance()->m_cglLive->IsHandleEventBack(true);
    if (XPlayerManager::GetInstance()->m_online) {
        delete XPlayerManager::GetInstance()->m_online;
        XPlayerManager::GetInstance()->m_online = NULL;
    }
    if (XPlayerManager::GetInstance()->m_unk_4) {
        delete XPlayerManager::GetInstance()->m_unk_4;
        XPlayerManager::GetInstance()->m_unk_4 = NULL;
    }
    VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    FlashManager::GetInstance()->PopMenu(false);
    FLASH_DBG(8, "FlashButton::BACK");
}
}

namespace Menus {
void OnlineLoggingInScrn::UpdateInternalState()
{
    switch (m_unk_C4) {
    case STATE_NONE:
        break;

    case STATE_START:
        if (XPlayerManager::GetInstance()->IsAvailable()) {
            XPlayerManager::GetInstance()->m_cglLive->SetUserName(XPlayerManager::GetInstance()->m_userName);
            XPlayerManager::GetInstance()->m_cglLive->SetPassword(XPlayerManager::GetInstance()->m_password);
            XPlayerManager::GetInstance()->m_cglLive->SetOnlineState(LIVE_STATE_1, LIVE_STATE_11);
            XPlayerManager::GetInstance()->m_cglLive->IsHandleEventLogin();
            m_unk_C4 = STATE_LOGIN;
        } else {
            CServerConfig *config = XPlayerManager::GetInstance()->m_serverConfig;
            if (config && config->m_unk_4 == CONFIG_LOADING)
                break;
            if (config->m_unk_C == CONFIG_NEW_VERSION) {
                FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
                FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_NEW_VERSION);
                FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
            } else {
                FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
                FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_LOGIN_FAILED);
                FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
            }
        }
        break;

    case STATE_LOGIN:
        m_unk_C8 = XPlayerManager::GetInstance()->m_cglLive->m_unk_130;
        if (m_unk_C8 == LOGIN_PENDING)
            break;

        switch (m_unk_C8) {
        case LOGIN_SUCCESS:
            if (XPlayerManager::GetInstance()->m_cglLive->m_unk_12C != 2)
                break;
            if (XPlayerManager::GetInstance()->m_cglLive->m_unk_124 == LIVE_STATE_1) {
                XPlayerManager::GetInstance()->SaveProfile();
                XPlayerManager::GetInstance()->m_cglLive->StartLobbyConnect();
            } else if (XPlayerManager::GetInstance()->m_cglLive->m_unk_124 == LIVE_STATE_2) {
                if (XPlayerManager::GetInstance()->m_online) {
                    delete XPlayerManager::GetInstance()->m_online;
                    XPlayerManager::GetInstance()->m_online = NULL;
                }
                XPlayerManager::GetInstance()->m_online = new COnline(&XPlayerManager::GetInstance()->m_cglLive->m_unk_48,
                                                                      XPlayerManager::GetInstance()->m_cglLive->m_unk_AC);

                if (XPlayerManager::GetInstance()->m_unk_4) {
                    delete XPlayerManager::GetInstance()->m_unk_4;
                    XPlayerManager::GetInstance()->m_unk_4 = NULL;
                }
                XPlayerManager::GetInstance()->m_unk_4 = new CLobbySkin(XPlayerManager::GetInstance()->m_cglLive->m__FRIEND_LIST,
                                                                        XPlayerManager::GetInstance()->m_cglLive->pad_B4,
                                                                        &XPlayerManager::GetInstance()->m_cglLive->m_unk_48,
                                                                        XPlayerManager::GetInstance()->m_cglLive->m_unk_AC,
                                                                        XPlayerManager::GetInstance()->m_cglLive->m_unk_B0,
                                                                        GLXPlayerSereverConfig::GetGameVersion());

                XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_0, LOBBY_STATE_27);
                XPlayerManager::GetInstance()->m_unk_4->IsHandleEventConnect();
                m_unk_C4 = STATE_CONNECT_LOBBY;
            }
            break;

        case LOGIN_WRONG_PASSWORD:
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_LOGIN_16);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
            break;

        case LOGIN_USER_NOT_FOUND:
            if (Application::GetInstance()->m_unk_7C == AUTO_START)
                Application::GetInstance()->m_unk_7C = AUTO_LOGIN;
            XPlayerManager::GetInstance()->m_userName[0] = '\0';
            XPlayerManager::GetInstance()->m_password[0] = '\0';
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_LOGIN_17);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
            break;

        case LOGIN_USER_BANNED:
            if (Application::GetInstance()->m_unk_7C == AUTO_START)
                Application::GetInstance()->m_unk_7C = AUTO_LOGIN;
            XPlayerManager::GetInstance()->m_password[0] = '\0';
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_LOGIN_18);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
            break;

        default:
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_LOGIN_FAILED);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
            break;
        }
        break;

    case STATE_CONNECT_LOBBY:
        if (XPlayerManager::GetInstance()->m_unk_4->m_unk_14 == CONNECTION_READY) {
            XPlayerManager::GetInstance()->m_online->m_unk_4->SendGetRankingTop(0, 0, 0);
            m_unk_C4 = STATE_GET_RANKING;
        } else if (XPlayerManager::GetInstance()->m_unk_4->m_unk_14 == CONNECTION_FAILED) {
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_LOGIN_FAILED);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
        }
        break;

    case STATE_GET_RANKING:
        if (GetRankingState() == RANKING_RECEIVED) {
            if (MpManager::GetInstance()->SyncProgress()) {
                m_unk_C4 = STATE_SYNC_PROGRESS;
            } else {
                XPlayerManager::GetInstance()->m_cglLive->m_unk_8->sendGetUserAvatar(&XPlayerManager::GetInstance()->m_cglLive->m_unk_28, false);
                XPlayerManager::GetInstance()->m_cglLive->SetOnlineState(LIVE_STATE_7, LIVE_STATE_11);
                m_unk_C4 = STATE_GET_AVATAR;
            }
        } else if (GetRankingState() == RANKING_FAILED) {
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_LOGIN_FAILED);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
        }
        break;

    case STATE_SYNC_PROGRESS:
        if (GetRankingState() == RANKING_3
            || GetRankingState() == RANKING_1) {
            XPlayerManager::GetInstance()->m_cglLive->m_unk_8->sendGetUserAvatar(&XPlayerManager::GetInstance()->m_cglLive->m_unk_28, false);
            XPlayerManager::GetInstance()->m_cglLive->SetOnlineState(LIVE_STATE_7, LIVE_STATE_11);
            m_unk_C4 = STATE_GET_AVATAR;
        } else if (GetRankingState() == RANKING_FAILED) {
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_LOGIN_FAILED);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
        }
        break;

    case STATE_GET_AVATAR:
        if (XPlayerManager::GetInstance()->m_cglLive->m_unk_124 == LIVE_STATE_8) {
            XPlayerManager::GetInstance()->m_cglLive->m_unk_8->sendDownloadUserAvatar(XPlayerManager::GetInstance()->m_cglLive->m_unk_8->m_unk_A8);
            XPlayerManager::GetInstance()->m_cglLive->SetOnlineState(LIVE_STATE_9, LIVE_STATE_11);
            m_unk_C4 = STATE_DOWNLOAD_AVATAR;
        }
        break;

    case STATE_DOWNLOAD_AVATAR:
        if (XPlayerManager::GetInstance()->m_cglLive->m_unk_124 == LIVE_STATE_10) {
            {
                boost::intrusive_ptr<glitch::video::ITexture> texture = g_device->m_nullDriver->m_textureManager->getTexture("avatar.tga", NULL);
                FlashManager::GetInstance()->SubstituteTexture("avatar", texture);
                g_device->m_nullDriver->removeUnused();
            }

            if (char *avatarData = reinterpret_cast<char *>(XPlayerManager::GetInstance()->m_cglLive->m_unk_8->getUserAvatarData())) {
                char *encoded = avatarData + 1;
                char *decoded = NULL;
                int decodedSize;
                XPlayerManager::GetInstance()->m_online->m_unk_4->Base64_decode(encoded, strlen(encoded), decoded, decodedSize);
                glitch::io::IReadFile *file = g_device->m_fileSystem->createMemoryReadFile(decoded, decodedSize, "avatar", false);
                boost::intrusive_ptr<glitch::video::ITexture> avatar = g_device->m_nullDriver->m_textureManager->getTexture(file, NULL, false);
                file->drop();
                XPlayerManager::GetInstance()->m_online->m_unk_4->setCurrentPlayerLeaderboardAvatar(avatar);
            }

            FlashManager::GetInstance()->PopMenu(false);
            FlashManager::GetInstance()->PushMenu("OnlineGameMenu", false);
            if (Application::GetInstance()->m_unk_7C == AUTO_START) {
                switch (Application::GetInstance()->m_unk_80) {
                case AUTO_ADVANCED_MENU:
                    FlashManager::GetInstance()->PushMenu("OnlineAdvancedMenu", false);
                    break;
                case AUTO_JOIN_ROOM:
                    XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_5, LOBBY_STATE_3);
                    XPlayerManager::GetInstance()->m_unk_4->IsHandleEventFilterRoom_Name(Application::GetInstance()->m_unk_84);
                    break;
                default:
                    Application::GetInstance()->m_unk_7C = 0;
                    break;
                }
            }
        }
        break;
    }
}
}

namespace Menus {
void OnlineLoggingInScrn::Update()
{
    MenuState::Update();
    UpdateInternalState();
}
}
