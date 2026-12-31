#include "glitch/ps/PSConstants.h"

#include "Menus/LocalGameMenu.h"

#include "game/Application.h"

#include "game/CStrings.h"

#include "game/FlashButton.h"

#include "game/FlashEventManager.h"

#include "game/FlashManager.h"

#include "game/MenuWidget.h"

#include "game/MpManager.h"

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
    MENU_LOCAL_GAME = 8,

    EVENT_CLICK = 2,
    BUTTON_BACK = 260,
    BUTTON_QUICK_MATCH = 450,
    BUTTON_CREATE_GAME = 451,
    BUTTON_JOIN_GAME = 452,
    BUTTON_CHANGE_NAME = 453,

    TEXT_BACK = 84,
    TEXT_LOCAL_GAME = 160,
    TEXT_CREATE_GAME = 269,
    TEXT_JOIN_GAME = 270,
    TEXT_CHANGE_NAME = 757,

    LANGUAGE_SMALL_TITLE = 9
};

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
bool LocalGameMenu::Notify(const MenuWidget *, int)
{
    return true;
}
}

namespace Menus {
void LocalGameMenu::ShowTexts(bool visible)
{
    Application *application = Application::GetInstance();
    char text[1024];
    GXCharToChar(text, GetString(TEXT_LOCAL_GAME), false);

    FlashManager::GetInstance();
    FlashManager::GetInstance()->SetText("txt_local_title", text, false, application->m_unk_88 == LANGUAGE_SMALL_TITLE);
    FlashManager::GetInstance()->SetVisible("btn_lok_local_title", visible, false);

    for (int i = 0; i < m_unk_5C.size(); ++i)
        static_cast<FlashButton *>(m_unk_5C[i])->SetVisible(visible);
}
}

namespace Menus {
void LocalGameMenu::LostFocus()
{
    MenuState::LostFocus();
    ShowTexts(false);
    m_unk_C1 = true;
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}
}

namespace Menus {
LocalGameMenu::~LocalGameMenu()
{
}
}

namespace Menus {
LocalGameMenu::LocalGameMenu()
    : MenuState("LocalGameMenu")
    , m_unk_C1(true)
    , m_unk_C2(false)
{
    m_unk_90.push_back(MENU_LOCAL_GAME);

    m_unk_5C.push_back(new FlashButton("btn_lok_creategame", BUTTON_CREATE_GAME, "txt_creategame", TEXT_CREATE_GAME, false, false));
    m_unk_5C.push_back(new FlashButton("btn_lok_joingame", BUTTON_JOIN_GAME, "txt_joingame", TEXT_JOIN_GAME, false, false));
    m_unk_5C.push_back(new FlashButton("btn_lok_changename", BUTTON_CHANGE_NAME, "txt_changename", TEXT_CHANGE_NAME, false, false));
    m_unk_5C.push_back(new FlashButton("btn_back", BUTTON_BACK, "txt_back", TEXT_BACK, false, false));
}
}

namespace Menus {
void LocalGameMenu::Update()
{
    MenuState::Update();

    if (m_unk_C2 && !WidgetAnimationPlaying())
        FlashManager::GetInstance()->PopMenu(false);

    if (m_unk_C0 && m_unk_C1 && !WidgetAnimationPlaying()) {
        ShowTexts(true);
        m_unk_C1 = false;
    }
}
}

namespace Menus {
void LocalGameMenu::GotFocus()
{
    MenuState::GotFocus();
    ShowTexts(false);
    m_unk_C2 = false;
    FlashManager::GetInstance()->SetVisible("mc_logo", false, false);

    for (int i = 0; i < m_unk_5C.size(); ++i)
        GetFlashEventManager()->Add(m_unk_5C[i]);
    GetFlashEventManager()->SetHandler(this);

    if (strlen(MpProfile::GetInstance()->pad_0) <= 1)
        FlashManager::GetInstance()->PushMenu("MpChangeNick", false);
}
}

namespace Menus {
void LocalGameMenu::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    if (!AllButtonsReady())
        return;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_CLICK)
        return;

    switch (event.m_unk_20) {
    case BUTTON_QUICK_MATCH:
        FLASH_DBG(8, "QUICKMATCH");
        break;

    case BUTTON_CREATE_GAME:
        MpManager::GetInstance()->MP_ResetGameDetails();
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("CreateGameMenu", false);
        break;

    case BUTTON_JOIN_GAME:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        if (MpManager::GetInstance()->IsBluetooth())
            FlashManager::GetInstance()->PushMenu("JoinGameMenuBT", false);
        else if (MpManager::GetInstance()->IsWiFi())
            FlashManager::GetInstance()->PushMenu("JoinGameMenu", false);
        break;

    case BUTTON_CHANGE_NAME:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "MP_NICK");
        FlashManager::GetInstance()->PushMenu("MpChangeNick", false);
        break;

    case BUTTON_BACK:
        VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "BACK");
        ShowTexts(false);
        m_unk_C2 = true;
        break;
    }
}
}
