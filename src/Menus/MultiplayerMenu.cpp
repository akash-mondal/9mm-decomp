#include "glitch/ps/PSConstants.h"

#include "Menus/MultiplayerMenu.h"

#include "Menus/MainMenuConfirm.h"

#include "game/Application.h"

#include "game/CGameSettings.h"

#include "game/CStrings.h"

#include "game/FlashButton.h"

#include "game/FlashEventManager.h"

#include "game/FlashManager.h"

#include "game/MpManager.h"

#include "game/VoxSoundManager.h"

#include "glitch/core/vector3d.h"

#include <cstdio>

void FLASH_DBG(int, char *, ...);

void GXCharToChar(char *, const char *, bool);

extern "C" bool MP_IsWLanEnabled();

enum
{
    EVENT_CLICK = 2,

    BUTTON_BACK = 260,
    BUTTON_ONLINE = 421,
    BUTTON_LOCAL_WIFI = 448,
    BUTTON_LOCAL_BLUETOOTH = 449,

    CONFIRM_NO_WLAN = 29,

    GAME_LOCAL_WIFI = 2,
    GAME_LOCAL_BLUETOOTH = 3
};

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

namespace Menus {
bool MultiplayerMenu::Notify(const MenuWidget *, int)
{
    return true;
}
}

namespace Menus {
void MultiplayerMenu::ShowTexts(bool visible)
{
    FlashManager::GetInstance();
    FlashManager *flash = FlashManager::GetInstance();
    Application *application = Application::GetInstance();
    CStrings *strings = application->m_unk_44;
    char text[1024];
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[797], false);
    flash->SetText("txt_multiplayer_main_title", text, false,
                   application->m_unk_88 == 5 || application->m_unk_88 == 9);
    flash->SetVisible("btn_lok_multiplayer_title", visible, false);
    for (int index = 0; index < m_unk_5C.size(); ++index)
        static_cast<FlashButton *>(m_unk_5C[index])->SetVisible(visible);
}
}

namespace Menus {
void MultiplayerMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance();
    ShowTexts(false);
    m_unk_C2 = true;
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(0);
}
}

namespace Menus {
MultiplayerMenu::~MultiplayerMenu()
{
}
}

namespace Menus {
MultiplayerMenu::MultiplayerMenu()
    : MenuState("MultiplayerMenu")
{
    m_unk_C1 = false;
    m_unk_C2 = true;
    m_unk_90.push_back(4);
    m_unk_5C.push_back(new FlashButton("btn_lok_online", BUTTON_ONLINE, "txt_online", 802, false, false));
    m_unk_5C.push_back(new FlashButton("btn_lok_localwifi", BUTTON_LOCAL_WIFI, "txt_localwifi", 160, false, false));
    m_unk_5C.push_back(new FlashButton("btn_back", BUTTON_BACK, "txt_back", 764, false, false));
    FlashManager::GetInstance();
}
}

namespace Menus {
void MultiplayerMenu::Update()
{
    MenuState::Update();
    if (m_unk_C1 && !WidgetAnimationPlaying())
        FlashManager::GetInstance()->PopMenu(false);
    if (m_unk_C0 && m_unk_C2 && !WidgetAnimationPlaying()) {
        ShowTexts(true);
        m_unk_C2 = false;
    }
}
}

namespace Menus {
void MultiplayerMenu::GotFocus()
{
    MenuState::GotFocus();
    ShowTexts(false);
    m_unk_C1 = false;
    FlashManager::GetInstance()->SetVisible("mc_logo", false, false);
    for (int index = 0; index < m_unk_5C.size(); ++index)
        GetFlashEventManager()->Add(m_unk_5C[index]);
    GetFlashEventManager()->SetHandler(this);
    CGameSettings::GetInstance()->m_unk_4 = true;
}
}

namespace Menus {
void MultiplayerMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    if (!AllButtonsReady())
        return;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_CLICK)
        return;

    switch (event.m_unk_20)
    {
    case BUTTON_ONLINE:
        if (MP_IsWLanEnabled())
        {
            FLASH_DBG(8, "ONLINE");
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FlashManager::GetInstance()->PushMenu("OnlineLogin", false);
            CGameSettings::GetInstance()->m_unk_4 = false;
        }
        else
        {
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_NO_WLAN);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
        }
        break;
    case BUTTON_LOCAL_WIFI:
        if (!MP_IsWLanEnabled())
        {
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_NO_WLAN);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
        }
        else
        {
            FLASH_DBG(8, "LOCAL_WIFI");
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            MpManager::GetInstance()->m_unk_0 = GAME_LOCAL_WIFI;
            FlashManager::GetInstance()->PushMenu("LocalGameMenu", false);
            CGameSettings::GetInstance()->m_unk_4 = false;
        }
        break;
    case BUTTON_LOCAL_BLUETOOTH:
        FLASH_DBG(8, "LOCAL_BT");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        MpManager::GetInstance()->m_unk_0 = GAME_LOCAL_BLUETOOTH;
        FlashManager::GetInstance()->PushMenu("LocalGameMenu", false);
        CGameSettings::GetInstance()->m_unk_4 = false;
        break;
    case BUTTON_BACK:
        FLASH_DBG(8, "BACK");
        VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        MpManager::GetInstance()->m_unk_0 = 0;
        ShowTexts(false);
        FlashManager::GetInstance()->GotoFrame("widgetMultiplayer", "fade_out", true);
        m_unk_C1 = true;
        break;
    }
}
}
