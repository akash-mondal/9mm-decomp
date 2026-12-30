#include "Menus/OnlineLogin.h"
#include "Menus/MainMenuConfirm.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/XPlayerManager.h"

FlashEventManager *fn_00149b7b();
void FLASH_DBG(int, char *, ...);

template <typename T>
static __attribute__((always_inline)) inline void PushBack(std::vector<T> &vector, const T &value)
{
    void (std::vector<T>::* volatile pushBack)(const T &) = &std::vector<T>::push_back;
    (vector.*pushBack)(value);
}

namespace Menus {

namespace {

enum LoginField {
    LOGIN_FIELD_NONE = 0,
    LOGIN_FIELD_USER = 1,
    LOGIN_FIELD_PASSWORD = 2
};

const int kPasswordOffset = 0x40;
const int kMaxLoginLength = 0xf;

}

OnlineLogin::OnlineLogin()
    : MenuState("OnlineLogin")
{
    m_unk_120 = false;
    PushBack(m_unk_90, 5);
    PushBack<FlashEventableObject *>(m_unk_5C, new FlashButton("btn_login", 0x1cb, "txt_login", 0x333, false, false));
    PushBack<FlashEventableObject *>(m_unk_5C, new FlashButton("btn_user_login", 0x1cc, "txt_btn_user_login", 0x486, false, false));
    PushBack<FlashEventableObject *>(m_unk_5C, new FlashButton("btn_pass_login", 0x1cd, "txt_btn_pass_login", 0xb9, false, false));
    PushBack<FlashEventableObject *>(m_unk_5C, new FlashButton("btn_remember_me", 0x1d0, "txt_remember_me", 0x1c7, false, false));
    PushBack<FlashEventableObject *>(m_unk_5C, new FlashButton("btn_forgotpass", 0x1ce, "txt_forgotpass", 0xbf, true, false));
    PushBack<FlashEventableObject *>(m_unk_5C, new FlashButton("btn_register", 0x1d1, "txt_register", 0xc0, false, false));
    PushBack<FlashEventableObject *>(m_unk_5C, new FlashButton("btn_back", 0x104, "txt_back", 0x2fc, false, false));
    {
        unsigned char storage[sizeof(FlashCharacter)] __attribute__((aligned(4)));
        for (unsigned i = 0; i < sizeof(storage); ++i)
            storage[i] = 0xd5;
        FlashCharacter *userCharacter = new (storage) FlashCharacter("txt_user_login", false);
        m_unk_CC = *userCharacter;
        userCharacter->~FlashCharacter();
    }
    {
        unsigned char storage[sizeof(FlashCharacter)] __attribute__((aligned(4)));
        for (unsigned i = 0; i < sizeof(storage); ++i)
            storage[i] = 0xd5;
        FlashCharacter *passwordCharacter = new (storage) FlashCharacter("txt_pass_login", false);
        m_unk_F4 = *passwordCharacter;
        passwordCharacter->~FlashCharacter();
    }
    m_unk_11C = LOGIN_FIELD_NONE;
}

void OnlineLogin::Update()
{
    MenuState::Update();

    int previousOrientation = m_unk_C8;
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }
    if (previousOrientation != CGameSettings::Singleton->m_unk_0) {
        puts("Orientation Changed ");
        if (!CGameSettings::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
                   "../../src/GameSettings.h");
        }
        m_unk_C8 = CGameSettings::Singleton->m_unk_0;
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

    fn_00149b7b()->SetHandler(this);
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
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(0xb);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
        } else if (!XPlayerManager::Singleton->pad_12[kPasswordOffset]) {
            Application::GetInstance()->m_unk_7C = 3;
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(0xc);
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
    if (key == 9) {
        if (m_unk_11C == LOGIN_FIELD_USER) {
            m_unk_11C = LOGIN_FIELD_PASSWORD;
        } else if (m_unk_11C == LOGIN_FIELD_PASSWORD) {
            m_unk_11C = LOGIN_FIELD_USER;
        }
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

    if (!((key >= 'A' && key <= 'Z') || (key >= 'a' && key <= 'z') ||
          (key >= '0' && key <= '9') || key == 0x7f || key == '.' ||
          key == '_' || key == '-')) {
        return;
    }

    char username[17] = "";
    char password[17] = "";
    char appendBuffer[32];

    if (m_unk_11C == LOGIN_FIELD_USER) {
        if (key == 0x7f) {
            if (!XPlayerManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
                       "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
            }
            if (XPlayerManager::Singleton->pad_12[0]) {
                appendBuffer[0] = '\0';
                strncat(appendBuffer, XPlayerManager::Singleton->pad_12,
                        strlen(XPlayerManager::Singleton->pad_12) - 1);
                if (!XPlayerManager::Singleton) {
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
                           "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
                }
                strcpy(XPlayerManager::Singleton->pad_12, appendBuffer);
            }
        } else {
            if (!XPlayerManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
                       "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
            }
            if (strlen(XPlayerManager::Singleton->pad_12) <= kMaxLoginLength) {
                sprintf(appendBuffer, "%c", key);
                if (!XPlayerManager::Singleton) {
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
                           "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
                }
                strcat(XPlayerManager::Singleton->pad_12, appendBuffer);
            }
        }
    } else if (m_unk_11C == LOGIN_FIELD_PASSWORD) {
        if (key == 0x7f) {
            if (!XPlayerManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
                       "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
            }
            if (XPlayerManager::Singleton->pad_12[kPasswordOffset]) {
                appendBuffer[0] = '\0';
                strncat(appendBuffer, &XPlayerManager::Singleton->pad_12[kPasswordOffset],
                        strlen(&XPlayerManager::Singleton->pad_12[kPasswordOffset]) - 1);
                if (!XPlayerManager::Singleton) {
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
                           "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
                }
                strcpy(&XPlayerManager::Singleton->pad_12[kPasswordOffset], appendBuffer);
            }
        } else {
            if (!XPlayerManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
                       "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
            }
            if (strlen(&XPlayerManager::Singleton->pad_12[kPasswordOffset]) <= kMaxLoginLength) {
                sprintf(appendBuffer, "%c", key);
                if (!XPlayerManager::Singleton) {
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
                           "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
                }
                strcat(&XPlayerManager::Singleton->pad_12[kPasswordOffset], appendBuffer);
            }
        }
    }

    enmaskUserData(username, password);
    m_unk_CC.SetText(username, false);
    m_unk_CC.SetVisible(true);
    m_unk_F4.SetText(password, false);
    m_unk_F4.SetVisible(true);
}

}
