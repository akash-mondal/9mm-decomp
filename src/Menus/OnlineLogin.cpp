#include "glitch/ps/PSConstants.h"

#include "Menus/OnlineLogin.h"

#include "Menus/MainMenuConfirm.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GS_GLLive.h"
#include "game/MenuWidget.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerManager.h"
#include "game/gxStateStack.h"
#include "glitch/core/vector3d.h"

#include <cstdio>
#include <cstring>

void FLASH_DBG(int, char *, ...);

enum
{
    MENU_ONLINE_LOGIN = 5,

    EVENT_CLICK = 2,
    BUTTON_BACK = 260,
    BUTTON_LOGIN = 459,
    BUTTON_USER = 460,
    BUTTON_PASSWORD = 461,
    BUTTON_FORGOT_PASSWORD = 462,
    BUTTON_REMEMBER_ME_TEXT = 463,
    BUTTON_REMEMBER_ME = 464,
    BUTTON_REGISTER = 465,

    LOGIN_FIELD_NONE = 0,
    LOGIN_FIELD_USER = 1,
    LOGIN_FIELD_PASSWORD = 2,

    CONFIRM_NO_USER = 11,
    CONFIRM_NO_PASSWORD = 12,

    AUTO_START = 2,
    AUTO_LOGIN = 3,

    GAME_ONLINE = 1,

    KEY_TAB = 9,
    KEY_DELETE = 0x7f
};

// the password follows the user name in the profile
const int kPasswordOffset = 0x40;
const unsigned int MAX_LOGIN_LENGTH = 15;

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

namespace Menus {

bool OnlineLogin::Notify(const MenuWidget *, int)
{
    return true;
}

OnlineLogin::~OnlineLogin()
{
}

OnlineLogin::OnlineLogin()
    : MenuState("OnlineLogin")
{
    m_unk_120 = false;
    m_unk_90.push_back(MENU_ONLINE_LOGIN);
    m_unk_5C.push_back(new FlashButton("btn_login", BUTTON_LOGIN, "txt_login", 0x333, false, false));
    m_unk_5C.push_back(new FlashButton("btn_user_login", BUTTON_USER, "txt_btn_user_login", 0x486, false, false));
    m_unk_5C.push_back(new FlashButton("btn_pass_login", BUTTON_PASSWORD, "txt_btn_pass_login", 0xb9, false, false));
    m_unk_5C.push_back(new FlashButton("btn_remember_me", BUTTON_REMEMBER_ME, "txt_remember_me", 0x1c7, false, false));
    m_unk_5C.push_back(new FlashButton("btn_forgotpass", BUTTON_FORGOT_PASSWORD, "txt_forgotpass", 0xbf, true, false));
    m_unk_5C.push_back(new FlashButton("btn_register", BUTTON_REGISTER, "txt_register", 0xc0, false, false));
    m_unk_5C.push_back(new FlashButton("btn_back", BUTTON_BACK, "txt_back", 0x2fc, false, false));
    m_unk_CC = FlashCharacter("txt_user_login", false);
    m_unk_F4 = FlashCharacter("txt_pass_login", false);
    m_unk_11C = LOGIN_FIELD_NONE;
}

void OnlineLogin::LostFocus()
{
    MenuState::LostFocus();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
    m_unk_CC.SetVisible(false);
    m_unk_F4.SetVisible(false);
}

void OnlineLogin::enmaskUserData(char *username, char *password)
{
    char mask[] = "*";

    strcpy(username, XPlayerManager::GetInstance()->pad_12);
    if (strlen(XPlayerManager::GetInstance()->pad_12) <= MAX_LOGIN_LENGTH && m_unk_A4 == LOGIN_FIELD_USER)
        strcat(username, "_");

    for (int i = 0; i < strlen(&XPlayerManager::GetInstance()->pad_12[kPasswordOffset]); ++i)
        strcat(password, mask);
    if (m_unk_A4 == LOGIN_FIELD_PASSWORD)
        strcat(password, "_");
}

void OnlineLogin::Update()
{
    MenuState::Update();

    if (m_unk_C8 != CGameSettings::GetInstance()->m_unk_0) {
        printf("Orientation Changed \n");
        m_unk_C8 = CGameSettings::GetInstance()->m_unk_0;
    }

    char username[17] = "";
    char password[17] = "";
    enmaskUserData(username, password);
    m_unk_CC.SetText(username, false);
    m_unk_CC.SetVisible(true);
    m_unk_F4.SetText(password, false);
    m_unk_F4.SetVisible(true);
}

void OnlineLogin::GotFocus()
{
    MenuState::GotFocus();

    if (m_unk_120) {
        m_unk_120 = false;
    } else {
        if (!XPlayerManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
                   "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        }
        if (XPlayerManager::Singleton->m_unk_11) {
            XPlayerManager::Singleton->LoadProfile();
        } else {
            char profile[32] = "";
            strcpy(XPlayerManager::Singleton->pad_12, profile);
            if (!XPlayerManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
                       "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
            }
            strcpy(&XPlayerManager::Singleton->pad_12[kPasswordOffset], profile);
        }
    }

    FlashManager::GetInstance();
    if (!XPlayerManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
               "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    }
    FlashManager::GetInstance()->SetVisible("remember_me_ok",
                                             XPlayerManager::Singleton->m_unk_11, false);

    GetFlashEventManager()->SetHandler(this);
    m_unk_C4 = 0;
    if (!XPlayerManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
               "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    }

    bool shouldLogin = false;
    if (XPlayerManager::Singleton->m_unk_11) {
        if (!MpManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                   "../../src/MultiplayerManager/MpManager.h");
        }
        shouldLogin = !MpManager::Singleton->IsOnline();
    }
    if (shouldLogin || Application::GetInstance()->m_unk_7C == 2) {
        if (!XPlayerManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
                   "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        }
        if (!XPlayerManager::Singleton->pad_12[0]) {
            Application::GetInstance()->m_unk_7C = 3;
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_NO_USER);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
        } else if (!XPlayerManager::Singleton->pad_12[kPasswordOffset]) {
            Application::GetInstance()->m_unk_7C = 3;
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_NO_PASSWORD);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
        } else {
            printf("Logging in with user: %s and password: %s:\n",
                   XPlayerManager::Singleton->pad_12,
                   &XPlayerManager::Singleton->pad_12[kPasswordOffset]);
            if (!MpManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                       "../../src/MultiplayerManager/MpManager.h");
            }
            MpManager::Singleton->m_unk_0 = 1;
            FlashManager::GetInstance()->PushMenu("OnlineLoggingInScrn", false);
        }
        FLASH_DBG(8, "LOGIN");
    }

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }
    m_unk_C8 = CGameSettings::Singleton->m_unk_0;
}

void OnlineLogin::inputUserPassword(int key)
{
    if (key == KEY_TAB) {
        if (m_unk_11C == LOGIN_FIELD_USER)
            m_unk_11C = LOGIN_FIELD_PASSWORD;
        else if (m_unk_11C == LOGIN_FIELD_PASSWORD)
            m_unk_11C = LOGIN_FIELD_USER;
        return;
    }

    if (m_unk_A4 == LOGIN_FIELD_USER) {
        m_unk_11C = LOGIN_FIELD_USER;
    } else if (m_unk_A4 == LOGIN_FIELD_PASSWORD) {
        m_unk_11C = LOGIN_FIELD_PASSWORD;
    } else {
        m_unk_11C = LOGIN_FIELD_NONE;
        return;
    }

    if (!((key >= 'A' && key <= 'Z') || (key >= 'a' && key <= 'z') || (key >= '0' && key <= '9')
          || key == KEY_DELETE || key == '.' || key == '_' || key == '-'))
        return;

    char username[17] = "";
    char password[17] = "";

    if (m_unk_11C == LOGIN_FIELD_USER) {
        if (key == KEY_DELETE) {
            if (XPlayerManager::GetInstance()->pad_12[0]) {
                char text[32] = "";
                strncat(text, &XPlayerManager::Singleton->pad_12[0], strlen(&XPlayerManager::Singleton->pad_12[0]) - 1);
                strcpy(&XPlayerManager::GetInstance()->pad_12[0], text);
            }
        } else if (strlen(&XPlayerManager::GetInstance()->pad_12[0]) <= MAX_LOGIN_LENGTH) {
            char text[32];
            sprintf(text, "%c", key);
            strcat(&XPlayerManager::GetInstance()->pad_12[0], text);
        }
    } else if (m_unk_11C == LOGIN_FIELD_PASSWORD) {
        if (key == KEY_DELETE) {
            if (XPlayerManager::GetInstance()->pad_12[kPasswordOffset]) {
                char text[32] = "";
                strncat(text, &XPlayerManager::Singleton->pad_12[kPasswordOffset], strlen(&XPlayerManager::Singleton->pad_12[kPasswordOffset]) - 1);
                strcpy(&XPlayerManager::GetInstance()->pad_12[kPasswordOffset], text);
            }
        } else if (strlen(&XPlayerManager::GetInstance()->pad_12[kPasswordOffset]) <= MAX_LOGIN_LENGTH) {
            char text[32];
            sprintf(text, "%c", key);
            strcat(&XPlayerManager::GetInstance()->pad_12[kPasswordOffset], text);
        }
    }

    enmaskUserData(username, password);
    m_unk_CC.SetText(username, false);
    m_unk_CC.SetVisible(true);
    m_unk_F4.SetText(password, false);
    m_unk_F4.SetVisible(true);
}

void OnlineLogin::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_CLICK)
        return;

    switch (event.m_unk_20) {
    case BUTTON_BACK:
        Application::GetInstance()->m_unk_7C = 0;
        VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "BACK");
        FlashManager::GetInstance()->PopMenu(false);
        break;
    case BUTTON_LOGIN:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        if (!XPlayerManager::GetInstance()->pad_12[0]) {
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_NO_USER);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
            m_unk_120 = true;
        } else if (!XPlayerManager::Singleton->pad_12[kPasswordOffset]) {
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_NO_PASSWORD);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
            m_unk_120 = true;
        } else {
            if (Application::GetInstance()->m_unk_7C == AUTO_LOGIN)
                Application::GetInstance()->m_unk_7C = AUTO_START;
            printf("Logging in with user: %s and password_count: %s\n", XPlayerManager::GetInstance()->pad_12,
                   &XPlayerManager::GetInstance()->pad_12[kPasswordOffset]);
            MpManager::GetInstance()->m_unk_0 = GAME_ONLINE;
            FlashManager::GetInstance()->m_unk_288 = XPlayerManager::GetInstance()->pad_12;
            FlashManager::GetInstance()->PushMenu("OnlineLoggingInScrn", false);
        }
        FLASH_DBG(8, "LOGIN");
        break;
    case BUTTON_REMEMBER_ME_TEXT:
    case BUTTON_REMEMBER_ME:
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        if (XPlayerManager::GetInstance()->m_unk_11) {
            XPlayerManager::Singleton->m_unk_11 = false;
            FlashManager::GetInstance()->SetVisible("remember_me_ok", false, false);
            FLASH_DBG(8, "DON'T REMEMBER ME");
        } else {
            XPlayerManager::Singleton->m_unk_11 = true;
            FlashManager::GetInstance()->SetVisible("remember_me_ok", true, false);
            FLASH_DBG(8, "REMEMBER ME");
        }
        XPlayerManager::GetInstance()->SaveProfile();
        break;
    case BUTTON_FORGOT_PASSWORD:
        MpManager::GetInstance()->m_unk_0 = GAME_ONLINE;
        MpManager::GetInstance()->m_unk_4DB = true;
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "MP_FORGOT_PASSWORD");
        Application::GetInstance()->m_gxStateStack.ClearStateStack();
        Application::GetInstance()->m_gxStateStack.PushState(new GS_GLLive(false));
        break;
    case BUTTON_REGISTER:
        MpManager::GetInstance()->m_unk_0 = GAME_ONLINE;
        MpManager::GetInstance()->m_unk_4DB = true;
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "MP_CREATE_ACC");
        Application::GetInstance()->m_gxStateStack.ClearStateStack();
        Application::GetInstance()->m_gxStateStack.PushState(new GS_GLLive(true));
        break;
    case BUTTON_USER:
        FLASH_DBG(8, "MP_USER_LOGIN");
        m_unk_11C = LOGIN_FIELD_USER;
        break;
    case BUTTON_PASSWORD:
        FLASH_DBG(8, "MP_PASS_LOGIN");
        m_unk_11C = LOGIN_FIELD_PASSWORD;
        break;
    }
}

}
