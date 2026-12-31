#include "glitch/ps/PSConstants.h"

#include "Menus/MpChangeNick.h"

#include "game/Application.h"

#include "game/CGameSettings.h"

#include "game/CStrings.h"

#include "game/FlashButton.h"

#include "game/FlashEventManager.h"

#include "game/FlashManager.h"

#include "game/MenuWidget.h"

#include "game/MpProfile.h"

#include "game/SEventInfo.h"

#include "game/VoxSoundManager.h"

#include "glitch/core/vector3d.h"

#include <cstdio>

#include <cstring>

void FLASH_DBG(int, char *, ...);

void GXCharToChar(char *, const char *, bool);

enum
{
    MENU_CHANGE_NICK = 29,

    EVENT_CLICK = 2,
    BUTTON_BACK = 260,

    TEXT_BACK = 764,
    TEXT_CHANGE_NICK = 756,
    TEXT_CHANGE_NICK_SUPPORT = 1312,

    KEY_DELETE = 0x7f
};

const unsigned int MAX_NICK_LENGTH = 15;

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

static inline const char *GetString(int id)
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    return strings->m_unk_0 + strings->m_unk_4[id];
}

namespace Menus {
bool MpChangeNick::Notify(const MenuWidget *, int)
{
    return true;
}
}

namespace Menus {
void MpChangeNick::inputNickName(int key)
{
    if (!((key >= 'A' && key <= 'Z') || (key >= 'a' && key <= 'z') || (key >= '0' && key <= '9')
          || key == KEY_DELETE || key == '.' || key == '_' || key == '-'))
        return;

    if (key == KEY_DELETE) {
        if (m_unk_114[0]) {
            char text[32] = "";
            strncat(text, m_unk_114, strlen(m_unk_114) - 1);
            strcpy(m_unk_114, text);
        }
    } else if (strlen(m_unk_114) <= MAX_NICK_LENGTH) {
        char text[32];
        sprintf(text, "%c", key);
        strcat(m_unk_114, text);
    }

    char nick[17] = "";
    strcpy(nick, m_unk_114);
    if (strlen(nick) <= MAX_NICK_LENGTH)
        strcat(nick, "_");
    m_unk_C4.SetText(nick, true);
    m_unk_C4.SetVisible(true);
}
}

namespace Menus {
void MpChangeNick::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_CLICK && event.m_unk_20 == BUTTON_BACK) {
        VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "BACK");
        FlashManager::GetInstance()->PopMenu(false);
    }
}
}

namespace Menus {
MpChangeNick::~MpChangeNick()
{
}
}

namespace Menus {
MpChangeNick::MpChangeNick()
    : MenuState("MpChangeNick")
    , m_unk_C4("txt_changenick", false)
    , m_unk_EC("txt_changenick_support", false)
{
    m_unk_90.push_back(MENU_CHANGE_NICK);
    m_unk_5C.push_back(new FlashButton("btn_back", BUTTON_BACK, "txt_back", TEXT_BACK, false, false));
}
}

namespace Menus {
void MpChangeNick::Update()
{
    MenuState::Update();

    if (m_unk_128 != CGameSettings::GetInstance()->m_unk_0) {
        printf("Orientation Changed \n");
        m_unk_128 = CGameSettings::GetInstance()->m_unk_0;
    }
}
}

namespace Menus {
void MpChangeNick::GotFocus()
{
    MenuState::GotFocus();

    char text[1024];
    GXCharToChar(text, GetString(TEXT_CHANGE_NICK), false);
    m_unk_C4.SetText(text, true);
    m_unk_C4.SetVisible(true);

    GXCharToChar(text, GetString(TEXT_CHANGE_NICK_SUPPORT), false);
    m_unk_EC.SetText(text, true);
    m_unk_EC.SetVisible(true);

    GetFlashEventManager()->SetHandler(this);
    m_unk_128 = CGameSettings::GetInstance()->m_unk_0;

    if (strcmp(MpProfile::GetInstance()->pad_0, "") != 0) {
        strcpy(m_unk_114, MpProfile::GetInstance()->pad_0);
    } else {
        strcpy(m_unk_114, "Player");
        strcpy(MpProfile::GetInstance()->pad_0, "Player");
    }

    char nick[17] = "";
    strcpy(nick, m_unk_114);
    if (strlen(nick) <= MAX_NICK_LENGTH)
        strcat(nick, "_");
    m_unk_C4.SetText(nick, true);
    printf("ChangeNick::ShowTextField(true)!\n");
}
}

namespace Menus {
void MpChangeNick::LostFocus()
{
    MenuState::LostFocus();
    m_unk_C4.SetVisible(false);

    if (strlen(m_unk_114) > 1)
        strcpy(MpProfile::GetInstance()->pad_0, m_unk_114);
    else if (strlen(MpProfile::GetInstance()->pad_0) <= 1)
        strcpy(MpProfile::GetInstance()->pad_0, "Player");
    MpProfile::GetInstance()->SaveProfile(false);

    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}
}
