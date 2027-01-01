#include "glitch/ps/PSConstants.h"

#include "Menus/MainMenuFirstTimeState.h"

#include "Menus/MainMenuConfirm.h"

#include "Menus/MainMenuFirstTimeIntroState.h"

#include "game/Application.h"

#include "game/CGameProgress.h"

#include "game/CGameSettings.h"

#include "game/FlashButton.h"

#include "game/FlashEventManager.h"

#include "game/FlashManager.h"

#include "game/GS_GLLive.h"

#include "game/GS_IGP.h"

#include "game/MenuWidget.h"

#include "game/VoxSoundManager.h"

#include "game/gxStateStack.h"

#include "glitch/core/rect.h"

#include "glitch/core/vector3d.h"

void FLASH_DBG(int, char *, ...);

extern "C" bool HasGyroscope();

enum
{
    MENU_FIRST_TIME_INTRO = 30,
    MENU_FIRST_TIME = 31,

    EVENT_CLICK = 2,
    BUTTON_NEW_GAME = 261,
    BUTTON_MULTIPLAYER = 268,
    BUTTON_OPTIONS = 269,
    BUTTON_MORE_GAMES = 270,
    BUTTON_INFO = 271,
    BUTTON_GLLIVE = 275,

    CONFIRM_14 = 14,
    CONFIRM_GYROSCOPE = 28,

    OBJECT_HIDDEN = 4
};

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

namespace Menus {
bool MainMenuFirstTimeIntroState::Notify(const MenuWidget *, int)
{
    return false;
}
}

namespace Menus {
void MainMenuFirstTimeIntroState::HandleEvent(const SEventInfo &event)
{
    if (!m_unk_C1) {
        if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2)
            m_eventInfo = event;

        m_eventInfo.m_unk_4 = 0;
    }
}
}

namespace Menus {
bool MainMenuFirstTimeState::Notify(const MenuWidget *, int)
{
    return false;
}
}

namespace Menus {
void MainMenuFirstTimeIntroState::LostFocus()
{
    MenuState::LostFocus();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(0);
}
}

namespace Menus {
MainMenuFirstTimeState::~MainMenuFirstTimeState()
{
}
}

namespace Menus {
MainMenuFirstTimeIntroState::~MainMenuFirstTimeIntroState()
{
}
}

namespace Menus {
MainMenuFirstTimeState::MainMenuFirstTimeState()
    : MenuState("MainMenuFirstTime")
{
    m_unk_C1 = false;
    m_unk_C2 = false;
    m_unk_90.push_back(MENU_FIRST_TIME);

    m_unk_5C.push_back(new FlashButton(
        "btn_lok_newgame_first", BUTTON_NEW_GAME, "txt_newgame_first", 0x31e, false, false));

    FlashButton *multiplayerButton = new FlashButton(
        "btn_lok_multiplayer_first", BUTTON_MULTIPLAYER, "txt_multiplayer_first", 0x31d, false, false);
    m_unk_5C.push_back(multiplayerButton);
    multiplayerButton->m_unk_10 = true;

    m_unk_5C.push_back(new FlashButton(
        "btn_lok_options_first", BUTTON_OPTIONS, "txt_options_first", 0x30a, false, false));
    m_unk_5C.push_back(new FlashButton("btn_gllive", BUTTON_GLLIVE, 0, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_info", BUTTON_INFO, 0, -1, false, false));
    m_unk_5C.push_back(new FlashButton(
        "btn_moregames", BUTTON_MORE_GAMES, "txt_moregames", 0x385, false, false));

    int x = 0;
    int y = 0;
    glitch::core::recti hitZone;
    hitZone.UpperLeftCorner.X = 0;
    hitZone.UpperLeftCorner.Y = 0;
    hitZone.LowerRightCorner.X = 0;
    hitZone.LowerRightCorner.Y = 0;
    FlashManager::GetInstance()->GetBounds(hitZone, "multiplayer_first_hitzone");
    int width = hitZone.LowerRightCorner.X - hitZone.UpperLeftCorner.X;
    int height = hitZone.LowerRightCorner.Y - hitZone.UpperLeftCorner.Y;
    FlashManager::GetInstance()->GetPosition("btn_lok_multiplayer_first", x, y);
    x = hitZone.UpperLeftCorner.X + x + (hitZone.LowerRightCorner.X - hitZone.UpperLeftCorner.X) / 2;
    y = hitZone.UpperLeftCorner.Y + y + (hitZone.LowerRightCorner.Y - hitZone.UpperLeftCorner.Y) / 2;
    multiplayerButton->SetBounds(x, y, width, height, false);
}
}

namespace Menus {
MainMenuFirstTimeIntroState::MainMenuFirstTimeIntroState()
    : MenuState("MMIntroFirstTime")
{
    m_unk_C1 = false;
    FlashManager *flashManager = FlashManager::GetInstance();
    m_unk_90.push_back(MENU_FIRST_TIME_INTRO);
    flashManager->m_unk_1F0 = 0;
}
}

namespace Menus {
void MainMenuFirstTimeState::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance();
    for (int i = 0; i < m_unk_5C.size(); ++i)
        m_unk_5C[i]->SetState(OBJECT_HIDDEN);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}
}

namespace Menus {
void MainMenuFirstTimeIntroState::Update()
{
    MenuState::Update();

    if (m_unk_C1 && !WidgetAnimationPlaying()) {
        FlashManager::GetInstance()->PopMenu(false);
        FlashManager::GetInstance()->PushMenu("MainMenu", false);
    }
}
}

namespace Menus {
void MainMenuFirstTimeState::Update()
{
    if (!m_unk_C2) {
        if (!WidgetAnimationPlaying()) {
            m_unk_C2 = 1;
        }
    }
    MenuState::Update();
    CGameSettings *gameSettings = CGameSettings::GetInstance();
    if (gameSettings->m_unk_11) {
        gameSettings->m_unk_11 = 0;
        FlashManager::GetInstance()->PushMenu("MainMenuConfirm", 0);
        FlashManager *flashManager = FlashManager::GetInstance();
        flashManager->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_14);
        FlashManager *flashManager2 = FlashManager::GetInstance();
        flashManager2->ConfirmForActionMainMenu()->ShowConfirmText();
    }
}
}

namespace Menus {
void MainMenuFirstTimeState::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flashManager = FlashManager::GetInstance();
    flashManager->SetVisible("btn_lok_changename", false, false);
    flashManager->SetVisible("btn_lok_local_title", false, false);
    flashManager->SetVisible("btn_lok_joingame", false, false);
    flashManager->SetVisible("btn_lok_creategame", false, false);
    flashManager->SetVisible("btn_lok_multiplayer_title", false, false);
    flashManager->SetVisible("btn_lok_localbt", false, false);
    flashManager->SetVisible("btn_lok_localwifi", false, false);
    flashManager->SetVisible("btn_lok_online", false, false);
    flashManager->SetVisible("btn_lok_mm_language", false, false);
    flashManager->SetVisible("btn_lok_options_title", false, false);
    flashManager->SetVisible("btn_lok_mm_controls", false, false);
    flashManager->SetVisible("btn_lok_mm_sounds", false, false);
    flashManager->SetVisible("btn_lok_mm_advanced", false, false);
    flashManager->SetVisible("btn_lok_mm_help", false, false);
    flashManager->SetVisible("btn_lok_continue", false, false);
    flashManager->SetVisible("btn_lok_multiplayer", false, false);
    flashManager->SetVisible("btn_lok_newgame", false, false);
    flashManager->SetVisible("btn_lok_levels", false, false);
    flashManager->SetVisible("btn_lok_options", false, false);
    flashManager->SetVisible("btn_back", false, false);
    flashManager->SetVisible("btn_default", false, false);
    flashManager->SetVisible("btn_lok_newgame_first", false, false);
    flashManager->SetVisible("btn_lok_multiplayer_first", false, false);
    flashManager->SetVisible("btn_lok_options_first", false, false);

    FlashManager::GetInstance();
    for (int index = 0; index < m_unk_5C.size(); ++index) {
        m_unk_5C[index]->SetState(1);
        m_unk_5C[index]->SetState(0);
    }

    GetFlashEventManager()->SetHandler(this);

    if (!CGameSettings::GetInstance()->m_unk_62) {
        CGameProgress::GetInstance()->m_unk_8[0] = true;
        for (int index = 1; index < 12; ++index) {
            CGameProgress::GetInstance()->m_unk_8[index] = false;
        }
    }
    CGameSettings::GetInstance()->m_unk_4 = true;
}
}

namespace Menus {
void MainMenuFirstTimeIntroState::GotFocus()
{
    MenuState::GotFocus();

    if (CGameSettings::GetInstance()->m_unk_8 != 0) {
        CGameSettings::GetInstance()->m_unk_8 = 0;
    }

    FlashManager *flashManager = FlashManager::GetInstance();
    flashManager->SetVisible("mc_circle", true, false);
    flashManager->SetVisible("mc_lines", true, false);
    flashManager->SetVisible("mc_eagle", true, false);

    for (int i = 0; i < m_unk_5C.size(); ++i) {
        FlashEventableObject *eventableObject = m_unk_5C[i];
        GetFlashEventManager()->Add(eventableObject);
    }
    GetFlashEventManager()->SetHandler(this);

    VoxSoundManager::GetInstance()->Play("sfx_taurus_reload_st", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);

    FlashManager::GetInstance()->GotoFrame("widgetIntro", "fade_in", true);
    m_unk_C1 = true;
}
}

namespace Menus {
void MainMenuFirstTimeState::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    if (!AllButtonsReady())
        return;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_CLICK)
        return;

    switch (event.m_unk_20) {
    case BUTTON_NEW_GAME:
        VoxSoundManager::GetInstance()->Play("sfx_start_game", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        if (HasGyroscope() && !CGameSettings::GetInstance()->m_unk_60) {
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_GYROSCOPE);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
        } else {
            FlashManager::GetInstance()->PushMenu("SelectDifficultyMenu", false);
        }
        CGameSettings::GetInstance()->m_unk_68 = 0;
        break;
    case BUTTON_MULTIPLAYER:
        FLASH_DBG(8, "MULTIPLAYER");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("MultiplayerMenu", false);
        break;
    case BUTTON_OPTIONS:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "OPTIONS");
        FlashManager::GetInstance()->PushMenu("OptionsMenu", false);
        break;
    case BUTTON_MORE_GAMES:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "MORE GAMES");
        Application::GetInstance()->m_gxStateStack.ClearStateStack();
        Application::GetInstance()->m_gxStateStack.PushState(new GS_IGP());
        break;
    case BUTTON_INFO:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("MainMenuInfo", false);
        FLASH_DBG(8, "INFO");
        break;
    case BUTTON_GLLIVE:
        Application::GetInstance()->m_unk_7C = 0;
        CGameSettings::GetInstance()->m_unk_68 = 0;
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "GLLIVE");
        Application::GetInstance()->m_gxStateStack.ClearStateStack();
        Application::GetInstance()->m_gxStateStack.PushState(new GS_GLLive(false));
        break;
    }
}
}
