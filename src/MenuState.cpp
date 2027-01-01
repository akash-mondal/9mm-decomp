#include "glitch/ps/PSConstants.h"
// MenuState.cpp
// The base class of all menu pages, and the first pages of the main menu.
#include "game/MenuState.h"
#include "Menus/MainMenuConfirm.h"
#include "Menus/MainMenuFlashScreen.h"
#include "Menus/MainMenuIntroState.h"
#include "Menus/MainMenuState.h"
#include "Menus/MpChangeNick.h"
#include "Menus/OnlineLogin.h"
#include "Menus/OptionsState.h"
#include "Menus/SelectDifficultyMenu.h"
#include "game/Application.h"
#include "game/CArmorManager.h"
#include "game/CGLLive.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/CLobbySkin.h"
#include "game/COnline.h"
#include "game/CStrings.h"
#include "game/CWeaponManager.h"
#include "game/EvKeyboard.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventManager.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "game/FlashMultilevelSlider.h"
#include "game/FlashSlider.h"
#include "game/GS_FlashMainMenu.h"
#include "game/GS_GLLive.h"
#include "game/GS_IGP.h"
#include "game/GS_Loading.h"
#include "game/GS_MainMenuLoading.h"
#include "game/MenuWidget.h"
#include "game/MpManager.h"
#include "game/MyMenuFX.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerManager.h"
#include "gameswf/array.h"
#include "gameswf/character.h"
#include "gameswf/edit_text_character.h"
#include "gameswf/root.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"
#include "glitch/core/vector3d.h"
#include <cstdio>
#include <cstring>
#include <sstream>
#include <string>

struct LevelInfo
{
    const char *m_fileName;
    int m_unk_4;
    int m_unk_8;
    int m_objectiveId;
};

void ChangeGameResolution(int);
void CloseApp();
void FLASH_DBG(int, char *, ...);
void GXCharToChar(char *, const char *, bool);
unsigned int GetCurrentGameResolution();
LevelInfo *GetLevelInfoSP(int);
int GetResolutionIndex();
int S_GetTime();
void SetBlackScreen(bool);
void UpdateGameResolutionPreference();
extern "C" bool MP_IsWLanEnabled();

extern bool storeResolutionValue;

enum
{
    EVENT_PRESS = 0,
    EVENT_RELEASE = 2,

    BUTTON_BACK = 0x104,
    BUTTON_NEW_GAME = 0x105,
    BUTTON_EASY = 0x106,
    BUTTON_MEDIUM = 0x107,
    BUTTON_HARD = 0x108,
    BUTTON_HARDCORE = 0x109,
    BUTTON_CONTINUE = 0x10a,
    BUTTON_LEVELS = 0x10b,
    BUTTON_MULTIPLAYER = 0x10c,
    BUTTON_OPTIONS = 0x10d,
    BUTTON_MORE_GAMES = 0x10e,
    BUTTON_CREDITS = 0x10f,
    BUTTON_GLLIVE = 0x113,
    BUTTON_CHEAT_1 = 0x114,
    BUTTON_CHEAT_2 = 0x115,
    BUTTON_EXIT = 0x118,
    BUTTON_LANGUAGE = 0x119,
    BUTTON_CONTROLS = 0x125,
    BUTTON_SOUNDS = 0x126,
    BUTTON_DISPLAY = 0x127,
    BUTTON_OPTIONS_HELP = 0x12f,
    BUTTON_YES = 0x166,
    BUTTON_NO = 0x167,
    BUTTON_OK = 0x168,
    BUTTON_LATER = 0x169,
    BUTTON_SPLASH = 0x200,

    OBJECT_SLIDER = 6,
    OBJECT_FOCUSABLE_SLIDER = 10,
    OBJECT_MULTILEVEL_SLIDER = 17,

    KEY_RETURN = 13,
    KEY_ESCAPE = 27,
    KEY_SPACE = 32,
    KEY_LEFT = 37,
    KEY_UP = 38,
    KEY_RIGHT = 39,
    KEY_DOWN = 40,

    LANGUAGE_FRENCH = 1,
    LANGUAGE_9 = 9,

    CONFIRM_RESTART_LEVEL = 1,
    CONFIRM_RESTART_CHECKPOINT = 2,
    CONFIRM_MAIN_MENU = 3,
    CONFIRM_4 = 4,
    CONFIRM_SEARCHING = 5,
    CONFIRM_CONNECTING = 6,
    CONFIRM_NO_GAMES = 7,
    CONFIRM_ERROR = 8,
    CONFIRM_SERVER_FULL = 9,
    CONFIRM_SERVER_QUITTED = 10,
    CONFIRM_NO_USERNAME = 11,
    CONFIRM_12 = 12,
    CONFIRM_13 = 13,
    CONFIRM_14 = 14,
    CONFIRM_ONLINE_15 = 15,
    CONFIRM_ONLINE_16 = 16,
    CONFIRM_ONLINE_17 = 17,
    CONFIRM_ONLINE_18 = 18,
    CONFIRM_LOBBY_LOST = 19,
    CONFIRM_NO_WLAN = 20,
    CONFIRM_ROOM_21 = 21,
    CONFIRM_ROOM_22 = 22,
    CONFIRM_LOBBY_LOST_2 = 23,
    CONFIRM_NO_WLAN_2 = 24,
    CONFIRM_KICKED = 25,
    CONFIRM_26 = 26,
    CONFIRM_NEW_GAME = 27,
    CONFIRM_NEW_GAME_OPTION = 28,
    CONFIRM_29 = 29,
    CONFIRM_LOGIN = 30,
    CONFIRM_EXIT = 31,
    CONFIRM_RESOLUTION = 32,

    ANSWER_YES = 0,
    ANSWER_NO = 1,
    ANSWER_OK = 2,
    ANSWER_LATER = 3,

    LOBBY_STATE_DISCONNECTED = 0x4050,

    RESOLUTION_CONFIRM_TIME = 20000,
    MAX_CHEAT_CLICKS = 20,
    LEVEL_COUNT = 12,

    TEXT_CONFIRM = 0x88,
    TEXT_CANCEL = 0x89,
    TEXT_CONTINUE = 0x31c,
    TEXT_BACK = 0x54
};

namespace Menus { void SetAlternativeTouchZone(FlashButton *, const char *); }

int resChangetimer;

static const char *GetString(int id)
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    return strings->m_unk_0 + strings->m_unk_4[id];
}

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

static void HideGlobalButtons()
{
    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("btn_lok_changename", false, false);
    flash->SetVisible("btn_lok_local_title", false, false);
    flash->SetVisible("btn_lok_joingame", false, false);
    flash->SetVisible("btn_lok_creategame", false, false);
    flash->SetVisible("btn_lok_multiplayer_title", false, false);
    flash->SetVisible("btn_lok_localbt", false, false);
    flash->SetVisible("btn_lok_localwifi", false, false);
    flash->SetVisible("btn_lok_online", false, false);
    flash->SetVisible("btn_lok_mm_language", false, false);
    flash->SetVisible("btn_lok_options_title", false, false);
    flash->SetVisible("btn_lok_mm_controls", false, false);
    flash->SetVisible("btn_lok_mm_sounds", false, false);
    flash->SetVisible("btn_lok_mm_advanced", false, false);
    flash->SetVisible("btn_lok_mm_help", false, false);
    flash->SetVisible("btn_lok_continue", false, false);
    flash->SetVisible("btn_lok_multiplayer", false, false);
    flash->SetVisible("btn_lok_newgame", false, false);
    flash->SetVisible("btn_lok_levels", false, false);
    flash->SetVisible("btn_lok_options", false, false);
    flash->SetVisible("btn_back", false, false);
    flash->SetVisible("btn_default", false, false);
    flash->SetVisible("btn_lok_newgame_first", false, false);
    flash->SetVisible("btn_lok_multiplayer_first", false, false);
    flash->SetVisible("btn_lok_options_first", false, false);
    flash->SetVisible("btn_lok_exit", false, false);
    flash->SetVisible("btn_lok_exit_first", false, false);
}

static inline bool IsButtonDisabled(const FlashEventableObject *button)
{
    return button->m_unk_4 != FlashEventableObject::E_STATE_0;
}

static inline void PlaySound(const char *name)
{
    VoxSoundManager::GetInstance()->Play(name, glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
}

MenuFX::State::State(const char *name)
    : m_unk_48()
    , m_unk_50()
{
    strcpy(pad_8, name);
    m_unk_48 = 0;
    m_unk_50 = 0;
    m_unk_58 = 0;
}

DEFINED_IN_HEADER(MenuFX::State::~State() {})

bool MenuState::IsModal() const
{
    return false;
}

bool MenuFX::State::CanHandleEvent(RenderFX::Event &event)
{
    return true;
}

void MenuFX::State::OnFSCommand(const char *command, const char *args)
{
}

void MenuFX::State::OnEvent(RenderFX::Event &event)
{
}

void MenuFX::State::UpdateBackground(int time)
{
    UpdateBackground();
}

void MenuFX::State::UpdateBackground()
{
}

void MenuFX::State::Update(int time)
{
    Update();
}

void MenuFX::State::Update()
{
}

void MenuFX::State::LostFocus()
{
}

void MenuFX::State::GotFocus()
{
}

void MenuFX::State::Hide()
{
}

void MenuFX::State::Show()
{
}

void MenuFX::State::Create()
{
}

namespace Menus {

void MainMenuConfirm::Update()
{
    static bool chresFlag = false;

    MenuState::Update();

    if (Application::GetInstance()->m_unk_70 - m_unk_C4 < RESOLUTION_CONFIRM_TIME && m_unk_CC == CONFIRM_RESOLUTION) {
        chresFlag = false;
        std::string message = "";
        std::string seconds = "";
        std::stringstream stream;
        stream << resChangetimer - (Application::GetInstance()->m_unk_70 - m_unk_C4) / 1000;
        seconds = stream.str();
        message = message + GetString(1055);
        message = message + "\n";
        message = message + seconds;
        FlashManager::GetInstance()->SetText("txt_message", message.c_str(), false);
    }

    if (Application::GetInstance()->m_unk_70 - m_unk_C4 >= RESOLUTION_CONFIRM_TIME && m_unk_CC == CONFIRM_RESOLUTION && !chresFlag) {
        chresFlag = true;
        SetBlackScreen(true);
        storeResolutionValue = true;
        ChangeGameResolution(GetResolutionIndex());
        unsigned int resolution = GetCurrentGameResolution();
        char text[128];
        sprintf(text, "%d x %d", resolution >> 16, resolution & 0xffff);
        FlashManager::GetInstance()->SetText("txt_screenresnum_label", text, false);
        FlashManager::GetInstance()->SetVisible("txt_screenresnum_label", true, false);
        GS_FlashMainMenu::s_showDisplay = true;
        Application::GetInstance()->m_gxStateStack.ClearStateStack();
        Application::GetInstance()->m_gxStateStack.PushState(new GS_MainMenuLoading(true));
        m_unk_C8 = true;
        SetBlackScreen(false);
    }

    if (m_unk_E4 && m_unk_E0 + 1000 < S_GetTime()) {
        m_unk_E4 = false;
        CloseApp();
    }
}

}

template<typename T, typename U> inline bool hIsDifferent(T a, U b) { return a != b; }

void MenuState::TakeBounds()
{
    glitch::core::recti bounds(0, 0, 0, 0);
    bool allTaken = true;

    for (int i = 0; i < m_unk_5C.size(); ++i) {
        FlashEventableObject *object = m_unk_5C[i];
        if (object->m_unk_C == OBJECT_SLIDER) {
            glitch::core::recti backgroundBounds(0, 0, 0, 0);
            FlashSlider *slider = static_cast<FlashSlider *>(m_unk_5C[i]);
            if (!slider->GetCharacter().GetBounds(bounds) || !slider->GetCharacterBG().GetBounds(backgroundBounds)) {
                allTaken = false;
            } else {
                backgroundBounds.UpperLeftCorner.Y = bounds.UpperLeftCorner.Y;
                backgroundBounds.LowerRightCorner.Y = bounds.LowerRightCorner.Y;
                slider->SetBounds(backgroundBounds);
            }
        } else if (hIsDifferent(object->m_unk_C, 2)) {
            FlashButton *button = static_cast<FlashButton *>(object);
            if (button->m_unk_10) {
                std::string name(button->m_unk_14.GetName());
                name = name.substr(4, name.size() - 4);
                name += "_hitzone";
                FlashManager::GetInstance()->SetVisible(name.c_str(), false, false);
                if (FlashManager::GetInstance()->GetBounds(bounds, name.c_str())) {
                    int x;
                    int y;
                    button->m_unk_14.GetPosition(x, y);
                    bounds.UpperLeftCorner.X += x;
                    bounds.UpperLeftCorner.Y += y;
                    bounds.LowerRightCorner.X += x;
                    bounds.LowerRightCorner.Y += y;
                    button->SetBounds(bounds);
                } else {
                    allTaken = false;
                }
            } else {
                if (button->m_unk_14.GetBounds(bounds))
                    button->SetBounds(bounds);
                else
                    allTaken = false;
            }
        }
    }

    if (allTaken) {
        m_unk_A0 = true;
        OnBoundsTaken();
    }
}

namespace Menus {

void OptionsState::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == EVENT_RELEASE)
        m_eventInfo = event;

    if (event.m_unk_8) {
        switch (event.m_unk_20) {
        case BUTTON_CHEAT_1:
            ProcessInputCheats(1);
            FLASH_DBG(8, "CHEAT_1");
            break;
        case BUTTON_CHEAT_2:
            ProcessInputCheats(2);
            FLASH_DBG(8, "CHEAT_2");
            break;
        }
    }

    if (!AllButtonsReady() || m_unk_D0)
        return;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_RELEASE)
        return;

    switch (event.m_unk_20) {
    case BUTTON_LANGUAGE:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("LanguageSelectMenu", false);
        FLASH_DBG(8, "LANGUAGE");
        break;
    case BUTTON_CONTROLS:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("MainMenuControls", false);
        FLASH_DBG(8, "CONTROLS");
        break;
    case BUTTON_SOUNDS:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("MainMenuSounds", false);
        FLASH_DBG(8, "SOUNDS");
        break;
    case BUTTON_DISPLAY:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("MainMenuDisplay", false);
        FLASH_DBG(8, "DISPLAY");
        break;
    case BUTTON_OPTIONS_HELP:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "OPTIONS_HELP");
        FlashManager::GetInstance()->PushMenu("MainMenuHelpScrn", false);
        break;
    case BUTTON_BACK:
        VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "BACK");
        ShowTexts(false);
        FlashManager::GetInstance()->GotoFrame("widgetOptions", "fade_out", true);
        m_unk_D0 = true;
        GetFlashEventManager()->RemoveAllObjects();
        break;
    }
}

void OptionsState::ProcessInputCheats(int cheat)
{
    static std::vector<int> cheatsClicks;
    static bool once = true;
    if (once) {
        cheatsClicks.push_back(1);
        cheatsClicks.push_back(1);
        cheatsClicks.push_back(1);
        cheatsClicks.push_back(2);
        cheatsClicks.push_back(2);
        cheatsClicks.push_back(2);
        cheatsClicks.push_back(1);
        cheatsClicks.push_back(1);
        cheatsClicks.push_back(1);
        once = false;
    }
    static int cheatsClicksNeeded = cheatsClicks.size();

    if (m_unk_C4.size() < MAX_CHEAT_CLICKS) {
        m_unk_C4.push_back(cheat);
    } else {
        m_unk_C4.erase(m_unk_C4.begin());
        m_unk_C4.push_back(cheat);
    }

    int clickCount = m_unk_C4.size();
    if (!CGameSettings::GetInstance()->m_unk_62 && clickCount >= cheatsClicksNeeded) {
        for (int i = cheatsClicksNeeded - 1, j = clickCount - 1; i >= 0; --i, --j) {
            if (m_unk_C4[j] != cheatsClicks[i])
                return;
        }
        EnableCheats();
    }
}

void OptionsState::EnableCheats()
{
    FLASH_DBG(8, "CHEATS ENABLED!!!");

    VoxSoundManager::GetInstance()->Play("sfx_start_game", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);

    CGameSettings::GetInstance()->m_unk_62 = true;

    for (int index = 0; index < 12; ++index) {
        CGameProgress::GetInstance()->m_unk_8[index] = true;
    }
}

void MainMenuConfirm::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == EVENT_RELEASE)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_RELEASE)
        return;

    switch (event.m_unk_20) {
    case BUTTON_YES:
        FLASH_DBG(8, "MM_CFA_BTN_YES");
        DetermineAndDoPropperAction(ANSWER_YES);
        if (m_unk_E0 + 1000 < S_GetTime()) {
            m_unk_E0 = S_GetTime();
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        }
        break;
    case BUTTON_NO:
        FLASH_DBG(8, "MM_CFA_BTN_NO");
        DetermineAndDoPropperAction(ANSWER_NO);
        VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_OK:
        FLASH_DBG(8, "MM_CFA_BTN_OK");
        DetermineAndDoPropperAction(ANSWER_OK);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_LATER:
        FLASH_DBG(8, "MM_CFA_BTN_LATER");
        DetermineAndDoPropperAction(ANSWER_LATER);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
}

void MainMenuConfirm::HandleKeyboardEvent(EvKeyboard *event)
{
    if (!event->m_pressed)
        return;

    switch (event->m_keycode) {
    case KEY_UP:
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FocusUpperControl();
        break;
    case KEY_DOWN:
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FocusLowerControl();
        break;
    case KEY_RIGHT:
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FocusRightControl();
        break;
    case KEY_LEFT:
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FocusLeftControl();
        break;
    case KEY_RETURN:
    case KEY_SPACE:
        if (m_unk_A4 < 0 || m_unk_A4 > static_cast<int>(m_unk_5C.size()) - 1 || !m_unk_5C.size())
            break;
        DoClickOnButton(m_unk_5C[m_unk_A4]);
        break;
    case KEY_ESCAPE:
        if (m_unk_D4)
            DoClickOnButton(m_unk_D4);
        break;
    }
}

void SelectDifficultyMenu::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == EVENT_RELEASE)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_RELEASE)
        return;

    switch (event.m_unk_20) {
    case BUTTON_EASY:
        FLASH_DBG(8, "DIFFICULTY_EASY");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm_level", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        StartNewGame(0);
        break;
    case BUTTON_MEDIUM:
        FLASH_DBG(8, "DIFFICULTY_MEDIUM");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm_level", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        StartNewGame(1);
        break;
    case BUTTON_HARD:
        FLASH_DBG(8, "DIFFICULTY_HARD");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm_level", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        StartNewGame(2);
        break;
    case BUTTON_HARDCORE:
        FLASH_DBG(8, "DIFFICULTY_HARDCORE");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm_level", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        StartNewGame(3);
        break;
    case BUTTON_BACK:
        FLASH_DBG(8, "BACK");
        VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        break;
    }
}

void OptionsState::HandleKeyboardEvent(EvKeyboard *event)
{
    MenuState::HandleKeyboardEvent(event);
}

}

template<typename T> inline bool isEqMenu(T a, int b) { return a == b; }

void MenuState::HandleKeyboardEvent(EvKeyboard *event)
{
    if (!event->m_pressed)
        return;

    switch (event->m_keycode) {
    case KEY_UP:
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        if (!m_unk_B8)
            FocusUpperControl();
        break;

    case KEY_DOWN:
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        if (!m_unk_B8)
            FocusLowerControl();
        break;

    case KEY_RIGHT:
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        if (m_unk_B8) {
            if (m_unk_5C[m_unk_A4]->m_unk_C == OBJECT_FOCUSABLE_SLIDER) {
                FlashSlider *slider = static_cast<FlashSlider *>(m_unk_5C[m_unk_A4]);
                float value = slider->FloatValue();
                glitch::core::recti bounds = slider->GetBounds();
                int width = bounds.LowerRightCorner.X - bounds.UpperLeftCorner.X;
                UpdateFocusedSlider(slider->m_unk_8, bounds.UpperLeftCorner.X + width * value + width * 0.06, (bounds.UpperLeftCorner.Y + bounds.LowerRightCorner.Y) / 2);
            } else {
                FlashMultilevelSlider *slider = static_cast<FlashMultilevelSlider *>(m_unk_5C[m_unk_A4]);
                int level = slider->GetCurrentLevel() + 1;
                UpdateFocusedSlider(slider->m_unk_8, level, 0);
            }
        } else {
            FocusRightControl();
        }
        break;

    case KEY_LEFT:
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        if (m_unk_B8) {
            if (m_unk_5C[m_unk_A4]->m_unk_C == OBJECT_FOCUSABLE_SLIDER) {
                FlashSlider *slider = static_cast<FlashSlider *>(m_unk_5C[m_unk_A4]);
                float value = slider->FloatValue();
                glitch::core::recti bounds = slider->GetBounds();
                int width = bounds.LowerRightCorner.X - bounds.UpperLeftCorner.X;
                UpdateFocusedSlider(slider->m_unk_8, bounds.UpperLeftCorner.X + width * value - width * 0.06, (bounds.UpperLeftCorner.Y + bounds.LowerRightCorner.Y) / 2);
            } else {
                FlashMultilevelSlider *slider = static_cast<FlashMultilevelSlider *>(m_unk_5C[m_unk_A4]);
                int level = slider->GetCurrentLevel() - 1;
                UpdateFocusedSlider(slider->m_unk_8, level, 0);
            }
        } else {
            FocusLeftControl();
        }
        break;

    case KEY_RETURN:
    case KEY_SPACE:
        if (m_unk_A4 < 0 || m_unk_A4 > static_cast<int>(m_unk_5C.size()) - 1 || !m_unk_5C.size())
            break;
        if (isEqMenu(m_unk_5C[m_unk_A4]->m_unk_C, OBJECT_FOCUSABLE_SLIDER) || isEqMenu(m_unk_5C[m_unk_A4]->m_unk_C, OBJECT_MULTILEVEL_SLIDER)) {
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            if (!m_unk_B8) {
                m_unk_B8 = true;
                m_unk_BC = m_unk_A4;
                SetEnableOtherFlashObjects(false);
            } else {
                m_unk_B8 = false;
                m_unk_BC = -1;
                SetEnableOtherFlashObjects(true);
            }
        } else {
            DoClickOnButton(m_unk_5C[m_unk_A4]);
        }
        break;

    case KEY_ESCAPE:
        if (m_flashEventableObject)
            DoClickOnButton(m_flashEventableObject);
        break;

    default: {
        MenuFX::State *state = m_menuFX->GetCurrentState();
        if (event->m_keycode >= '0' && event->m_keycode <= '9') {
            if (state) {
                if (strstr(state->pad_8, "OnlineLogin")) {
                    Menus::OnlineLogin *login = static_cast<Menus::OnlineLogin *>(FlashManager::GetInstance()->m_myMenuFX->GetState("OnlineLogin"));
                    login->inputUserPassword(event->m_keycode);
                } else if (strstr(state->pad_8, "MpChangeNick")) {
                    Menus::MpChangeNick *changeNick = static_cast<Menus::MpChangeNick *>(FlashManager::GetInstance()->m_myMenuFX->GetState("MpChangeNick"));
                    changeNick->inputNickName(event->m_keycode);
                }
            }
        } else {
            if (state) {
                if (strstr(state->pad_8, "OnlineLogin")) {
                    Menus::OnlineLogin *login = static_cast<Menus::OnlineLogin *>(FlashManager::GetInstance()->m_myMenuFX->GetState("OnlineLogin"));
                    login->inputUserPassword(event->m_char);
                } else if (strstr(state->pad_8, "MpChangeNick")) {
                    Menus::MpChangeNick *changeNick = static_cast<Menus::MpChangeNick *>(FlashManager::GetInstance()->m_myMenuFX->GetState("MpChangeNick"));
                    changeNick->inputNickName(event->m_char);
                }
            }
        }
        break;
    }
    }
}

namespace Menus {

void MainMenuState::HandleMouseMoveEvent(const SEventInfo &event)
{
    MenuState::HandleMouseMoveEvent(event);

    if (m_unk_A4 <= 5) {
        if (m_unk_A4 != m_unk_C8 && m_unk_C8 != m_unk_E4[3]) {
            VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        }

        if (m_unk_C4 == 1)
            m_unk_E4[4] = m_unk_C8;
        m_unk_C4 = 0;
        m_unk_C8 = m_unk_A4;
    } else {
        if (m_unk_C8 != m_unk_A4 - 6 && m_unk_C8 != m_unk_E4[4]) {
            VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        }

        if (m_unk_C4 == 0)
            m_unk_E4[3] = m_unk_C8;
        m_unk_C4 = 1;
        m_unk_C8 = m_unk_A4 - 6;
    }
}

}

void MenuState::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_weaponSwitcher->m_unk_C == 0xF)
        return;

    if (m_unk_A4 != -1) {
        if (m_unk_5C[m_unk_A4]->m_unk_8 == event.m_unk_20)
            return;

        if (m_unk_A4 != m_unk_A8 &&
            event.m_unk_20 != 0x114 &&
            event.m_unk_20 != 0x115) {
            VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        }

        if (m_unk_5C[m_unk_A4]->m_unk_4 == FlashEventableObject::E_STATE_8)
            m_unk_5C[m_unk_A4]->SetState(FlashEventableObject::E_STATE_0);

        m_unk_A8 = m_unk_A4;
        m_unk_A4 = -1;
    }

    int index = 0;
    bool found = false;
    std::vector<FlashEventableObject *>::iterator it = m_unk_5C.begin();
    while (m_unk_5C.end() != it) {
        FlashEventableObject *button = *it;
        ++it;
        if (button->m_unk_8 != event.m_unk_20) {
            ++index;
        } else {
            found = true;
            break;
        }
    }
    if (found) {
        m_unk_A4 = index;
        if (index != -1)
            m_unk_5C[index]->SetState(FlashEventableObject::E_STATE_8);
    }
}

namespace Menus {

void MainMenuIntroState::GotFocus()
{
    MenuState::GotFocus();

    if (CGameSettings::GetInstance()->m_unk_8 != 0) {
        CGameSettings::GetInstance()->m_unk_8 = 0;
    }

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("mc_circle", true, false);
    flash->SetVisible("mc_lines", true, false);
    flash->SetVisible("mc_eagle", true, false);

    for (int i = 0; i < m_unk_5C.size(); ++i) {
        GetFlashEventManager()->Add(m_unk_5C[i]);
    }

    GetFlashEventManager()->SetHandler(this);

    VoxSoundManager::GetInstance()->Play("sfx_gun_menu_popup", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);

    FlashManager::GetInstance()->GotoFrame("widgetIntro", "fade_in", true);
    m_unk_C1 = true;
}

void MainMenuState::GotFocus()
{
    MenuState::GotFocus();
    HideGlobalButtons();
    FlashManager::GetInstance()->m_unk_1F0 = 0;

    for (int i = 0; i < m_unk_5C.size(); ++i) {
        m_unk_5C[i]->SetState(1);
        if (!Application::GetInstance()->ExistsSave() && m_unk_5C[i]->m_unk_8 == BUTTON_CONTINUE)
            continue;
        m_unk_5C[i]->SetState(0);
    }

    GetFlashEventManager()->SetHandler(this);
    CGameSettings::GetInstance()->m_unk_4 = true;
    VoxSoundManager::GetInstance()->Stop("sfx_pause", 0);

    m_unk_C4 = 0;
    if (Application::GetInstance()->ExistsSave())
        m_unk_C8 = 0;
    else
        m_unk_C8 = 1;
    m_unk_E4[3] = 0;
    m_unk_E4[4] = 1;
}

void MainMenuState::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == EVENT_RELEASE)
        m_eventInfo = event;

    if (!AllButtonsReady())
        return;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_RELEASE)
        return;

    switch (event.m_unk_20) {
    case BUTTON_CONTINUE: {
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm_level", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        LostFocus();
        GS_Loading *loading = new GS_Loading();
        if (CGameProgress::GetInstance()->m_unk_0 < 0)
            printf("assert %s failed(%d) %s\n", "GetGameProgress()->m_currentLevel >= 0", 1869, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Menu/MenuState.cpp");
        loading->m_unk_18 = GetLevelInfoSP(CGameProgress::GetInstance()->m_unk_0)->m_fileName;
        FlashManager::GetInstance()->PopAll();
        Application::GetInstance()->m_gxStateStack.ClearStateStack();
        Application::GetInstance()->m_gxStateStack.PushState(loading);
        CGameProgress::GetInstance()->m_upgradesManager.m_armorManager->ActivateArmor(true);
        CGameSettings::GetInstance()->m_unk_68 = 0;
        break;
    }
    case BUTTON_NEW_GAME:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        if (Application::GetInstance()->ExistsSave()) {
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_NEW_GAME);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
        } else {
            FlashManager::GetInstance()->PushMenu("SelectDifficultyMenu", false);
        }
        CGameSettings::GetInstance()->m_unk_68 = 0;
        break;
    case BUTTON_LEVELS:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "LEVELS");
        FlashManager::GetInstance()->PushMenu("LevelsMenu", false);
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
    case BUTTON_CREDITS:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("MainMenuCredits", false);
        FLASH_DBG(8, "CREDITS");
        break;
    case BUTTON_GLLIVE:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        Application::GetInstance()->m_unk_7C = 0;
        CGameSettings::GetInstance()->m_unk_68 = 0;
        FLASH_DBG(8, "GLLIVE");
        Application::GetInstance()->m_gxStateStack.ClearStateStack();
        Application::GetInstance()->m_gxStateStack.PushState(new GS_GLLive(false));
        break;
    case BUTTON_EXIT:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "Exit");
        FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
        FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_EXIT);
        FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
        break;
    }
}

void MainMenuState::FocusUpperControl()
{
    int focused = m_unk_A4;
    VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    --m_unk_C8;

    int nextButton;
    if (m_unk_C4 == 0) {
        if (m_unk_C8 < 0 || (m_unk_C8 == 0 && !Application::GetInstance()->ExistsSave()))
            m_unk_C8 = 5;
        nextButton = m_unk_CC[m_unk_C8];
    } else {
        if (m_unk_C8 < 0)
            m_unk_C8 = 2;
        else if (focused == 8)
            m_unk_C8 = 0;
        else if (focused == 7)
            m_unk_C8 = 1;
        nextButton = m_unk_E4[m_unk_C8];
    }
    FocusButton(nextButton);
}

void MainMenuState::FocusLowerControl()
{
    int focused = m_unk_A4;
    VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    ++m_unk_C8;

    int nextButton;
    if (m_unk_C4 == 0) {
        if (m_unk_C8 > 5) {
            if (Application::GetInstance()->ExistsSave())
                m_unk_C8 = 0;
            else
                m_unk_C8 = 1;
        }
        nextButton = m_unk_CC[m_unk_C8];
    } else {
        if (m_unk_C8 > 2)
            m_unk_C8 = 0;
        else if (focused == 6)
            m_unk_C8 = 2;
        else if (focused == 7)
            m_unk_C8 = 1;
        nextButton = m_unk_E4[m_unk_C8];
    }
    FocusButton(nextButton);
}

void MainMenuState::FocusRightControl()
{
    VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);

    int nextButton;
    if (m_unk_C4 == 0) {
        m_unk_E4[3] = m_unk_C8;
        m_unk_C4 = 1;
        m_unk_C8 = m_unk_E4[4];
        nextButton = m_unk_E4[m_unk_E4[4]];
    } else if (m_unk_C8 == 0) {
        m_unk_C8 = 1;
        nextButton = m_unk_E4[1];
    } else {
        m_unk_E4[4] = m_unk_C8;
        m_unk_C4 = 0;
        int storedIndex = m_unk_E4[3];
        m_unk_C8 = storedIndex;
        nextButton = m_unk_CC[storedIndex];
    }

    FocusButton(nextButton);
}

void MainMenuState::FocusLeftControl()
{
    VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);

    int nextButton;
    if (m_unk_C4 == 0) {
        m_unk_E4[3] = m_unk_C8;
        m_unk_C4 = 1;
        m_unk_C8 = m_unk_E4[4];
        nextButton = m_unk_E4[m_unk_C8];
    } else if (m_unk_C8 == 1) {
        m_unk_C8 = 0;
        nextButton = m_unk_E4[m_unk_C8];
    } else {
        if (m_unk_C8 == 0)
            m_unk_E4[4] = 1;
        else
            m_unk_E4[4] = m_unk_C8;
        m_unk_C4 = 0;
        m_unk_C8 = m_unk_E4[3];
        nextButton = m_unk_CC[m_unk_C8];
    }
    FocusButton(nextButton);
}

void MainMenuConfirm::DetermineAndDoPropperAction(int answer)
{
    switch (m_unk_CC) {
    case CONFIRM_RESTART_LEVEL:
        if (answer == ANSWER_YES) {
            FLASH_DBG(8, "MM_RESTART_LV CONFIRMED");
            FlashManager::GetInstance()->PopMenu(false);
        } else {
            FLASH_DBG(8, "DID NOT CONFIRM");
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;
    case CONFIRM_RESTART_CHECKPOINT:
        if (answer == ANSWER_YES) {
            FLASH_DBG(8, "MM_RESTART_CHECK_PNT CONFIRMED");
            FlashManager::GetInstance()->PopMenu(false);
        } else {
            FLASH_DBG(8, "DID NOT CONFIRM");
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;
    case CONFIRM_MAIN_MENU:
        if (answer == ANSWER_YES) {
            FLASH_DBG(8, "MM_MAIN_MENU CONFIRMED");
            FlashManager::GetInstance()->PopMenu(false);
        } else {
            FLASH_DBG(8, "DID NOT CONFIRM");
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;
    case CONFIRM_CONNECTING:
        if (answer == ANSWER_YES) {
            FLASH_DBG(8, "TO DO LOGIC - YES - CONNECTING TO GAME");
        } else {
            FLASH_DBG(8, "TO DO LOGIC - NO - CONNECTING TO GAME");
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;
    case CONFIRM_NO_GAMES:
        if (answer == ANSWER_YES) {
            FLASH_DBG(8, "TO DO LOGIC - YES - NO GAMES, WANT TO HOST?");
            FlashManager::GetInstance()->PopMenu(false);
        } else {
            FLASH_DBG(8, "TO DO LOGIC - NO - NO GAMES, WANT TO HOST?");
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;
    case CONFIRM_ERROR:
        if (answer == ANSWER_OK) {
            FLASH_DBG(8, "TO DO LOGIC - OK - ERROR");
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;
    case CONFIRM_SERVER_FULL:
        if (answer == ANSWER_OK) {
            FLASH_DBG(8, "TO DO LOGIC - OK - SERVER FULL");
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;
    case CONFIRM_SERVER_QUITTED:
        if (answer == ANSWER_OK) {
            FLASH_DBG(8, "TO DO LOGIC - OK - SERVER QUITTED");
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;
    case CONFIRM_NO_USERNAME:
        if (answer == ANSWER_OK) {
            printf("\n\n Confirm NO USERNAME \n");
            XPlayerManager::GetInstance()->m_unk_11 = false;
            FlashManager::GetInstance()->PopMenu(false);
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;
    case CONFIRM_13:
        if (answer == ANSWER_OK) {
            FlashManager::GetInstance()->PopMenu(false);
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;
    case CONFIRM_14:
        if (answer == ANSWER_YES)
            FlashManager::GetInstance()->PopMenu(false);
        else if (answer == ANSWER_NO)
            FlashManager::GetInstance()->PopMenu(false);
        break;
    case CONFIRM_ONLINE_15:
    case CONFIRM_ONLINE_16:
    case CONFIRM_ONLINE_17:
    case CONFIRM_ONLINE_18:
        if (answer == ANSWER_OK) {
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
            FlashManager::GetInstance()->PopMenu(false);
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;
    case CONFIRM_LOBBY_LOST:
    case CONFIRM_NO_WLAN:
        if (answer == ANSWER_OK)
            FlashManager::GetInstance()->PopToMenu("MultiplayerMenu", false);
        break;
    case CONFIRM_ROOM_21:
    case CONFIRM_ROOM_22:
        if (answer == ANSWER_OK)
            FlashManager::GetInstance()->PopToMenu("OnlineGameMenu", false);
        break;
    case CONFIRM_KICKED:
        if (answer == ANSWER_OK) {
            FLASH_DBG(8, "TO DO LOGIC - OK - YOU WERE KICKED");
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;
    case CONFIRM_NEW_GAME:
        if (answer == ANSWER_YES) {
            FlashManager::GetInstance()->PopMenu(false);
            FlashManager::GetInstance()->PushMenu("SelectDifficultyMenu", false);
        } else {
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;
    case CONFIRM_NEW_GAME_OPTION:
        if (answer == ANSWER_YES)
            CGameSettings::GetInstance()->m_unk_60 = true;
        else
            CGameSettings::GetInstance()->m_unk_60 = false;
        FlashManager::GetInstance()->PopMenu(false);
        FlashManager::GetInstance()->PushMenu("SelectDifficultyMenu", false);
        break;
    case CONFIRM_12:
    case CONFIRM_LOBBY_LOST_2:
    case CONFIRM_NO_WLAN_2:
    case CONFIRM_29:
        if (answer == ANSWER_OK)
            FlashManager::GetInstance()->PopMenu(false);
        break;
    case CONFIRM_LOGIN:
        if (answer == ANSWER_YES) {
            FlashManager::GetInstance()->PopMenu(false);
            if (Application::GetInstance()->m_unk_7C == 3)
                Application::GetInstance()->m_unk_7C = 2;
            printf("Logging in with user: %s and password_count: %d!\n", XPlayerManager::GetInstance()->m_userName, XPlayerManager::GetInstance()->m_password);
            MpManager::GetInstance()->m_unk_0 = 1;
            FlashManager::GetInstance()->PushMenu("OnlineLoggingInScrn", false);
        } else if (answer == ANSWER_NO) {
            FlashManager::GetInstance()->PopMenu(false);
        }
        break;
    case CONFIRM_EXIT:
        if (answer == ANSWER_YES)
            m_unk_E4 = true;
        else
            FlashManager::GetInstance()->PopMenu(false);
        break;
    case CONFIRM_RESOLUTION:
        if (answer == ANSWER_YES) {
            SetBlackScreen(true);
            storeResolutionValue = true;
            UpdateGameResolutionPreference();
            FlashManager::GetInstance()->PopMenu(false);
            SetBlackScreen(false);
        } else if (!m_unk_C8) {
            SetBlackScreen(true);
            storeResolutionValue = true;
            ChangeGameResolution(GetResolutionIndex());
            unsigned int resolution = GetCurrentGameResolution();
            char text[128];
            sprintf(text, "%d x %d", resolution >> 16, resolution & 0xffff);
            FlashManager::GetInstance()->SetText("txt_screenresnum_label", text, false);
            FlashManager::GetInstance()->SetVisible("txt_screenresnum_label", true, false);
            GS_FlashMainMenu::s_showDisplay = true;
            Application::GetInstance()->m_gxStateStack.ClearStateStack();
            Application::GetInstance()->m_gxStateStack.PushState(new GS_MainMenuLoading(false));
            m_unk_C8 = true;
            SetBlackScreen(false);
        }
        break;
    }
}

}

bool MenuState::UpdateLobbyConnectionStatus()
{
    CLobbySkin *lobby = XPlayerManager::GetInstance()->m_unk_4;
    if (lobby == NULL)
        return true;

        int state = lobby->m_unk_148;
        bool wlanEnabled = MP_IsWLanEnabled();
        if (wlanEnabled && state == LOBBY_STATE_DISCONNECTED) {
            MpManager::GetInstance()->m_unk_4D9 = false;
            Application::GetInstance()->m_unk_7C = 0;
            if (XPlayerManager::GetInstance()->IsAvailable() && XPlayerManager::GetInstance()->m_cglLive)
                XPlayerManager::GetInstance()->m_cglLive->IsHandleEventBack(true);
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_LOBBY_LOST);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
        } else if (!wlanEnabled || (state == 0x28 || state == 0x29 || state == 0x32 || state == -2)) {
            MpManager::GetInstance()->m_unk_4D9 = false;
            Application::GetInstance()->m_unk_7C = 0;
            if (XPlayerManager::GetInstance()->IsAvailable() && XPlayerManager::GetInstance()->m_cglLive)
                XPlayerManager::GetInstance()->m_cglLive->IsHandleEventBack(true);
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(CONFIRM_NO_WLAN);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
        } else {
            return false;
        }
    return true;
}


namespace Menus {

void MainMenuState::Update()
{
    MenuState::Update();


    if (CGameSettings::GetInstance()->m_unk_11) {
        CGameSettings::GetInstance()->m_unk_11 = false;
        FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
        FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(0xe);
        FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
    }
}

void SelectDifficultyMenu::GotFocus()
{
    MenuState::GotFocus();
    FlashManager::GetInstance()->SetVisible("widgetDifficulty", true, false);
    if (CGameSettings::GetInstance()->m_unk_5D)
        m_unk_D0->SetVisible(true);
    else
        m_unk_D0->SetVisible(false);
    m_unk_D4->SetVisible(true);

    char title[64];
    GXCharToChar(title, GetString(1056), true);
    if (Application::GetInstance()->m_unk_88 == LANGUAGE_9) {
        FlashManager::GetInstance()->SetTextScaled(m_unk_D8->GetName(), title, false, 0.6f);
        float scale = FlashManager::GetInstance()->m_unk_B8;
        int x;
        int y;
        FlashManager::GetInstance()->GetPosition(m_unk_D8->GetName(), x, y);
        FlashManager::GetInstance()->SetPosition(m_unk_D8->GetName(), x, y + static_cast<int>(15.0f / scale));
    } else {
        m_unk_D8->SetText(title, false, true);
    }
    m_unk_D8->SetVisible(true);
    GetFlashEventManager()->SetHandler(this);
}

void SelectDifficultyMenu::StartNewGame(int difficulty)
{
    if (CGameProgress::GetInstance()->m_unk_8[0]) {
        CGameSettings::GetInstance()->m_unk_58 = difficulty;
        LostFocus();

        GS_Loading *loading = new GS_Loading();
        loading->m_unk_18 = GetLevelInfoSP(0)->m_fileName;
        Application::GetInstance()->DeleteSaveGame();
        CGameProgress::GetInstance()->m_unk_0 = 0;
        CGameProgress::GetInstance()->m_unk_4 = 0;
        CGameProgress::GetInstance()->Save();
        CGameProgress::GetInstance()->m_trophyManager.OnSpLevelStart();
        CGameProgress::GetInstance()->m_upgradesManager.m_armorManager->ActivateArmor(true);
        FlashManager::GetInstance()->PopAll();
        Application::GetInstance()->m_gxStateStack.ClearStateStack();
        Application::GetInstance()->m_gxStateStack.PushState(loading);
    } else {
        FlashManager::GetInstance()->PopMenu(false);
    }
}

void MainMenuFlashScreen::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == EVENT_RELEASE)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_RELEASE && event.m_unk_20 == BUTTON_SPLASH) {
        FlashManager::GetInstance()->PopMenu(false);
        if (!Application::GetInstance()->ExistsSave())
            CGameProgress::GetInstance()->Reset();
        FlashManager::GetInstance()->PushMenu("MMIntro", false);
    }
}

MainMenuFlashScreen::MainMenuFlashScreen()
    : MenuState("MainMenuFlashScreen")
{
    m_unk_90.push_back(12);

    glitch::core::recti bounds(0, 0, 0, 0);
    FlashButton *button = new FlashButton(NULL, BUTTON_SPLASH, NULL, -1, false, false);
    FlashManager::GetInstance()->GetBounds(bounds, "widgetSplash");
    button->SetBounds(bounds);
    m_unk_5C.push_back(button);
}

MainMenuIntroState::MainMenuIntroState()
    : MenuState("MMIntro")
{
    m_unk_C1 = false;
    FlashManager::GetInstance();
    m_unk_90.push_back(0);
}

MainMenuState::MainMenuState()
    : MenuState("MainMenu")
{
    m_unk_C1 = false;
    m_unk_C2 = false;
    m_unk_C3 = false;
    m_unk_90.push_back(1);

    FlashButton *button = new FlashButton("btn_lok_continue", 0x10a, "txt_continue", 0x31c, false, false);
    SetAlternativeTouchZone(button, "continue_hitzone");
    m_unk_5C.push_back(button);

    button = new FlashButton("btn_lok_multiplayer", 0x105, "txt_multiplayer_main", 0x31e, true, false);
    SetAlternativeTouchZone(button, "multiplayer_hitzone");
    m_unk_5C.push_back(button);

    button = new FlashButton("btn_lok_newgame", 0x10c, "txt_newgame", 0x31d, true, false);
    SetAlternativeTouchZone(button, "newgame_hitzone");
    m_unk_5C.push_back(button);

    button = new FlashButton("btn_lok_levels", 0x10b, "txt_levels", 0x76, false, false);
    SetAlternativeTouchZone(button, "levels_hitzone");
    m_unk_5C.push_back(button);

    button = new FlashButton("btn_lok_options", 0x10d, "txt_options", 0x30a, false, false);
    SetAlternativeTouchZone(button, "options_hitzone");
    m_unk_5C.push_back(button);

    button = new FlashButton("btn_lok_exit", 0x118, "txt_exit", 799, false, false);
    SetAlternativeTouchZone(button, "exit_hitzone");
    m_unk_5C.push_back(button);

    m_unk_5C.push_back(new FlashButton("btn_gllive", 0x113, 0, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_info", 0x10f, "txt_i", 0x543, false, false));
    m_unk_5C.push_back(new FlashButton("btn_moregames", 0x10e, "txt_moregames", 0x385, false, false));

    m_unk_CC[0] = 0;
    m_unk_CC[1] = 1;
    m_unk_CC[2] = 2;
    m_unk_CC[3] = 3;
    m_unk_CC[4] = 4;
    m_unk_CC[5] = 5;
    m_unk_E4[0] = 6;
    m_unk_E4[1] = 7;
    m_unk_E4[2] = 8;
}

OptionsState::OptionsState()
    : MenuState("OptionsMenu")
{
    m_unk_D0 = false;
    m_unk_D1 = true;
    m_unk_90.push_back(2);

    FlashButton *button = new FlashButton(
        "btn_lok_mm_language", 0x119, "txt_language", 0x84, true, false);
    SetAlternativeTouchZone(button, "language_hitzone");
    m_unk_5C.push_back(button);

    button = new FlashButton(
        "btn_lok_mm_controls", 0x125, "txt_controls", 0x300, true, false);
    SetAlternativeTouchZone(button, "controls_hitzone");
    m_unk_5C.push_back(button);

    button = new FlashButton(
        "btn_lok_mm_sounds", 0x126, "txt_sound", 0x80, false, false);
    SetAlternativeTouchZone(button, "sounds_hitzone");
    m_unk_5C.push_back(button);

    button = new FlashButton(
        "btn_lok_mm_advanced", 0x127, "txt_display", 0x550, true, false);
    SetAlternativeTouchZone(button, "advanced_hitzone");
    m_unk_5C.push_back(button);

    button = new FlashButton(
        "btn_lok_mm_help", 0x12f, "txt_help", 0x87, false, false);
    SetAlternativeTouchZone(button, "help_hitzone");
    m_unk_5C.push_back(button);

    m_unk_5C.push_back(new FlashButton("btn_cheat1", 0x114, 0, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_cheat2", 0x115, 0, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_back", 0x104, "txt_back", 0x54, false, false));
}

MainMenuConfirm::MainMenuConfirm()
    : MenuState("MainMenuConfirm")
{
    m_unk_E0 = 0;
    m_unk_E4 = false;
    m_unk_C8 = false;
    resChangetimer = 0x14;
    m_unk_CC = 0;
    m_unk_90.push_back(0x15);

    m_unk_D4 = new FlashButton("btn_mm_no", 0x167, "txt_mm_no", 0x89, false, false);
    m_unk_5C.push_back(m_unk_D4);
    m_unk_D0 = new FlashButton("btn_mm_yes", 0x166, "txt_mm_yes", 0x88, false, false);
    m_unk_5C.push_back(m_unk_D0);
    m_unk_D8 = new FlashButton("btn_mm_later", 0x169, 0, -1, false, false);
    m_unk_5C.push_back(m_unk_D8);
    m_unk_DC = new FlashButton("btn_mm_ok", 0x168, "txt_mm_ok", 0x53, false, false);
    m_unk_5C.push_back(m_unk_DC);
}

SelectDifficultyMenu::SelectDifficultyMenu()
    : MenuState("SelectDifficultyMenu")
{
    m_unk_90.push_back(27);

    m_unk_C4 = new FlashButton("btn_easy", 0x106, "txt_easy", 0x422, false, false);
    m_unk_5C.push_back(m_unk_C4);
    m_unk_C8 = new FlashButton("btn_medium", 0x107, "txt_medium", 0x423, false, false);
    m_unk_5C.push_back(m_unk_C8);
    m_unk_CC = new FlashButton("btn_hard", 0x108, "txt_hard", 0x424, false, false);
    m_unk_5C.push_back(m_unk_CC);
    m_unk_D0 = new FlashButton("btn_hardcore", 0x109, "txt_hardcore", 0x4ed, false, false);
    m_unk_5C.push_back(m_unk_D0);
    m_unk_DC = new FlashButton("btn_back", 0x104, "txt_back", 0x54, false, false);
    m_unk_5C.push_back(m_unk_DC);

    m_unk_D4 = new FlashCharacter("btn_difficulty_title", false);
    m_unk_D8 = new FlashCharacter("txt_difficulty_title", false);
}

}

MenuState::MenuState(const char *name)
    : MenuFX::State(name)
{
    m_unk_9C = 0;
    m_unk_A0 = false;
    m_unk_A4 = -1;
    m_unk_A8 = -1;
    m_flashEventableObject = 0;
    m_unk_B0 = -1;
    m_unk_B4 = -1;
    m_unk_B8 = false;
    m_unk_BC = -1;
    m_unk_C0 = false;
    m_eventInfo.m_unk_4 = 0;
}

namespace Menus {

MainMenuFlashScreen::~MainMenuFlashScreen()
{
}

MainMenuIntroState::~MainMenuIntroState()
{
}

MainMenuState::~MainMenuState()
{
}

OptionsState::~OptionsState()
{
}

MainMenuConfirm::~MainMenuConfirm()
{
}

SelectDifficultyMenu::~SelectDifficultyMenu()
{
}

}

MenuState::~MenuState()
{
    GetFlashEventManager()->RemoveAllObjects();
    for (int i = 0; i < m_unk_5C.size(); ++i) {
        delete m_unk_5C[i];
    }
}

namespace Menus {

void OptionsState::GotFocus()
{
    MenuState::GotFocus();
    ShowTexts(false);
    m_unk_D0 = false;
    FlashManager::GetInstance()->SetVisible("mc_logo", false, false);

    Application *application = Application::GetInstance();
    char text[1024];
    GXCharToChar(text, application->m_unk_44->m_unk_0 + application->m_unk_44->m_unk_4[778], false);
    const bool highlighted = application->m_unk_88 == 5;
    FlashManager::GetInstance()->SetText("txt_options_title", text, false, highlighted);
    FlashManager::GetInstance()->SetVisible("btn_lok_options_title", true, false);

    for (int index = 0; index < m_unk_5C.size(); ++index)
        GetFlashEventManager()->Add(m_unk_5C[index]);
    GetFlashEventManager()->SetHandler(this);
}

void OptionsState::Update()
{
    MenuState::Update();
    if (m_unk_D0 && !WidgetAnimationPlaying())
        FlashManager::GetInstance()->PopMenu(false);
    if (m_unk_C0 && m_unk_D1 && !WidgetAnimationPlaying()) {
        ShowTexts(true);
        m_unk_D1 = false;
    }
}

void MainMenuConfirm::GotFocus()
{
    MenuState::GotFocus();
    FlashManager::GetInstance()->SetVisible("widgetMessage", true, false);
    FlashManager::GetInstance()->SetVisible("btn_back", false, false);
    m_unk_D0->SetVisible(false);
    m_unk_D4->SetVisible(false);
    m_unk_D8->SetVisible(false);
    m_unk_DC->SetVisible(false);
    GetFlashEventManager()->SetHandler(this);
}

void MainMenuConfirm::LostFocus()
{
    m_unk_C0 = false;
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    FlashManager::GetInstance()->SetVisible("widgetMessage", false, false);
    FlashManager::GetInstance()->SetVisible("txt_message", false, false);
    m_unk_D0->SetVisible(false);
    m_unk_D4->SetVisible(false);
    m_unk_D8->SetVisible(false);
    m_unk_DC->SetVisible(false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(0);
}

void SelectDifficultyMenu::LostFocus()
{
    m_unk_C0 = false;
    FlashManager::GetInstance()->SetVisible("widgetDifficulty", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void MainMenuFlashScreen::GotFocus()
{
    MenuState::GotFocus();
    HideGlobalButtons();

    if (Application::GetInstance()->m_unk_88 == 6) {
        FlashManager::GetInstance()->SetVisible("grb", true, false);
        FlashManager::GetInstance()->SetVisible("grb_splash1", true, false);
        FlashManager::GetInstance()->SetVisible("grb_splash2", true, false);
        FlashManager::GetInstance()->SetVisible("grb_splash3", true, false);
    } else {
        FlashManager::GetInstance()->SetVisible("grb", false, false);
        FlashManager::GetInstance()->SetVisible("grb_splash1", false, false);
        FlashManager::GetInstance()->SetVisible("grb_splash2", false, false);
        FlashManager::GetInstance()->SetVisible("grb_splash3", false, false);
    }

    static_cast<GS_FlashMainMenu *>(Application::GetInstance()->m_gxStateStack.CurrentState())->StopUpdateAndRender();

    FlashManager *flashManager = FlashManager::GetInstance();
    flashManager->SetVisible("mc_circle", false, false);
    flashManager->SetVisible("mc_lines", false, false);
    flashManager->SetVisible("mc_eagle", false, false);

    char buffer[1024];
    GXCharToChar(buffer, GetString(1), true);
    flashManager->SetText("txt_touch", buffer, false);
    flashManager->SetVisible("txt_touch", true, false);

    GXCharToChar(buffer, GetString(565), true);
    flashManager->SetText("txt_copyright", buffer, false);
    flashManager->SetVisible("txt_copyright", true, false);

    for (int i = 0; i < static_cast<int>(m_unk_5C.end() - m_unk_5C.begin()); ++i) {
        GetFlashEventManager()->Add(m_unk_5C[i]);
    }
    GetFlashEventManager()->SetHandler(this);
}

void MainMenuIntroState::Update()
{
    MenuState::Update();

    if (m_unk_C1 && !WidgetAnimationPlaying()) {
        FlashManager::GetInstance()->PopMenu(false);
        FlashManager::GetInstance()->PushMenu("MainMenu", false);
    }
}

void MainMenuState::LostFocus()
{
    m_unk_C0 = false;
    FlashManager::GetInstance();
    for (int i = 0; i < m_unk_5C.size(); ++i)
        m_unk_5C[i]->SetState(4);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

}

void MenuState::Hide()
{
    bool animationsEnabled = FlashManager::GetInstance()->AreAnimsEnabled();
    if (m_unk_9C == 1) {
        for (int index = 0;
             index < FlashManager::GetInstance()->GetWidgetsCount();
             ++index) {
            MenuWidget *widget = FlashManager::GetInstance()->GetWidget(index);
            if (widget != 0 && widget->IsVisible() && widget->AutoHide()) {
                widget->Hide(animationsEnabled);
            }
        }
    }

    m_unk_9C = 0;
}

bool MenuState::WidgetAnimationPlaying() const
{
    bool playing = false;
    for (int i = 0; i < FlashManager::GetInstance()->GetWidgetsCount(); ++i) {
        MenuWidget *widget = FlashManager::GetInstance()->GetWidget(i);
        if (widget->IsVisible()) {
            playing = widget->GetCharacter()->get_play_state() != 1;
            if (playing)
                break;
        }
    }
    return playing;
}

template<typename T, typename U> inline bool hIsLessRef(const T &a, const U &b) { return a < b; }

void MenuState::HideAllElements()
{
    gameswf::character *rootMovie = FlashManager::GetInstance()->GetFlashRoot()->m_root_movie.get_ptr();
    gameswf::array<gameswf::character *> &characters = *FlashManager::GetInstance()->FindCharacters(rootMovie, NULL, 0);
    for (int i = 0; hIsLessRef(i, characters.size()); ++i) {
        if (characters[i]->is(2) || characters[i]->is(0x20)) {
            gameswf::character *character = characters[i];
            const gameswf::tu_string &name = *character->m_tu_string;
            if (name.length() > 0 && name != "widgetHUD")
                character->m_unk_9B = false;
        }
    }
}

void MenuState::Show()
{
    m_unk_9C = FlashManager::GetInstance()->GetDepth();
}

void MenuState::Create()
{
}

void MenuState::OnEvent(RenderFX::Event &)
{
}

void MenuState::FocusButtonById(int id)
{
    if (m_unk_5C.begin() != m_unk_5C.end()) {
    int count = m_unk_5C.size();
    for (int i = 0; i < count; ++i) {
        if (m_unk_5C[i]->m_unk_8 == id) {
            FocusButton(i);
            break;
        }
    }
    }
}

void MenuState::FindAndRegisterBackButton()
{
    int index = 0;
    for (std::vector<FlashEventableObject *>::iterator it = m_unk_5C.begin(); m_unk_5C.end() != it; ++it) {
        if ((*it)->m_unk_8 == BUTTON_BACK || (*it)->m_unk_8 == 0x14 || (*it)->m_unk_8 == 0x55) {
            m_flashEventableObject = *it;
            m_unk_B0 = index;
            break;
        }
        ++index;
    }
}

bool MenuState::AllButtonsReady() const
{
    for (int i = 0; i != m_unk_5C.size(); ++i) {
        if (m_unk_5C[i]->m_unk_4 != 0 && m_unk_5C[i]->m_unk_4 != 1 && m_unk_5C[i]->m_unk_4 != 4 && m_unk_5C[i]->m_unk_4 != 8)
            return false;
    }
    return true;
}

void MenuState::FocusButton(int index)
{
    if (m_unk_5C.empty())
        return;

    if (index < 0)
        index = m_unk_5C.size() - 1;
    else if (index > m_unk_5C.size() - 1)
        index = 0;

    if (m_unk_A4 != -1 && m_unk_5C[m_unk_A4]->m_unk_4 == 8)
        m_unk_5C[m_unk_A4]->SetState(0);

    m_unk_A8 = m_unk_A4;
    m_unk_A4 = index;
    m_unk_5C[index]->SetState(8);
}

void MenuState::SetEnableOtherFlashObjects(bool enable) const
{
    for (int i = 0; i != static_cast<int>(m_unk_5C.size()); ++i) {
        if (m_unk_BC != i) {
            if (enable)
                m_unk_5C[i]->SetState(0);
            else
                m_unk_5C[i]->SetState(1);
        }
    }
}

namespace Menus {

void OptionsState::LostFocus()
{
    m_unk_C0 = false;
    ShowTexts(false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(0);
    m_unk_D1 = true;
}

void MainMenuFlashScreen::LostFocus()
{
    m_unk_C0 = false;
    static_cast<GS_FlashMainMenu *>(Application::GetInstance()->m_gxStateStack.CurrentState())->StartUpdateAndRender();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void MainMenuIntroState::LostFocus()
{
    m_unk_C0 = false;
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(0);
}

}

void MenuState::DoClickOnButton(FlashEventableObject *button)
{
    const int type = button ? button->m_unk_4 : 0;
    if (button && type != 1 && type != 4 && type != 3 && type != 5) {

    SEventInfo event;
    event.m_unk_8 = true;
    event.m_unk_C = EVENT_PRESS;
    event.m_unk_4 = 5;
    event.m_weaponSwitcher = button;
    event.m_unk_10 = event.m_unk_18 = button->GetPos().X;
    event.m_unk_14 = event.m_unk_1C = button->GetPos().Y;
    event.m_unk_20 = button->m_unk_8;
    event.m_unk_24 = false;
    HandleEvent(event);

    event.m_unk_C = EVENT_RELEASE;
    event.m_unk_8 = false;
    event.m_unk_4 = 5;
    HandleEvent(event);
    }
}

void MenuState::DoClickOnButton(FlashEventableObject *button, int x, int y)
{
    const int type = button ? button->m_unk_4 : 0;
    if (button && type != 1 && type != 4 && type != 3 && type != 5) {
    SEventInfo event;
    event.m_unk_8 = true;
    event.m_unk_C = EVENT_PRESS;
    event.m_unk_4 = 5;
    event.m_weaponSwitcher = button;
    event.m_unk_10 = event.m_unk_18 = x;
    event.m_unk_14 = event.m_unk_1C = y;
    event.m_unk_20 = button->m_unk_8;
    event.m_unk_24 = false;
    HandleEvent(event);

    event.m_unk_C = EVENT_RELEASE;
    event.m_unk_8 = false;
    event.m_unk_4 = 5;
    HandleEvent(event);
    }
}

void MenuState::FocusRightControl()
{
    if (m_unk_B0 == -1)
        return;

    if (m_unk_B0 == m_unk_A4) {
        if (m_unk_B0 != m_unk_A8)
            FocusButton(m_unk_A8);
        else
            FocusButton(m_unk_B4);
    } else {
        if (!IsButtonDisabled(m_unk_5C[m_unk_B0]))
            FocusButton(m_unk_B0);
    }
}

void MenuState::FocusLeftControl()
{
    int index = m_unk_B0;
    if (m_unk_B0 == -1 || m_unk_A4 == -1)
        return;

    if (m_unk_B0 == m_unk_A4) {
        if (m_unk_B0 != m_unk_A8)
            FocusButton(m_unk_A8);
        else
            FocusButton(m_unk_B4);
    } else {
        if (!IsButtonDisabled(m_unk_5C[index]))
            FocusButton(index);
    }
}

void MenuState::FocusFirstButton()
{
    int index = 0;
    for (std::vector<FlashEventableObject *>::iterator it = m_unk_5C.begin();
         m_unk_5C.end() != it; ++it) {
        if (*it != 0 && (*it)->m_unk_4 == FlashEventableObject::E_STATE_0) {
            m_unk_A4 = index;
            m_unk_B4 = index;
            m_unk_A8 = -1;
            break;
        }
        ++index;
    }
}

namespace Menus {

void MainMenuFlashScreen::HandleKeyboardEvent(EvKeyboard *)
{
    DoClickOnButton(m_unk_5C[0]);
}

}

void MenuState::GotFocus()
{
    m_unk_C0 = true;
    int widgetIdCount = m_unk_90.size();
    bool animsEnabled = FlashManager::GetInstance()->AreAnimsEnabled();

    for (int i = 0; i < FlashManager::GetInstance()->GetWidgetsCount(); ++i) {
        MenuWidget *widget = FlashManager::GetInstance()->GetWidget(i);
        if (!widget->IsVisible())
            continue;

        bool found = false;
        for (int j = 0; j < widgetIdCount; ++j) {
            if (m_unk_90[j] == i) {
                widget->Enable();
                found = true;
                break;
            }
        }
        if (!found) {
            if (IsModal())
                widget->Disable();
            else if (widget->AutoHide())
                widget->Hide(animsEnabled);
        }
    }

    for (int i = 0; i < widgetIdCount; ++i) {
        MenuWidget *widget = FlashManager::GetInstance()->GetWidget(m_unk_90[i]);
        if (!widget->IsVisible())
            widget->Show();
    }

    for (int i = 0; i < m_unk_5C.size(); ++i) {
        GetFlashEventManager()->Add(m_unk_5C[i]);
        if (m_unk_5C[i]->m_unk_8 == 0x10) {
            if (CLevel::GetLevel()
            && CLevel::GetLevel()->m_weaponManager
            && CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent()
            && !CLevel::GetLevel()->m_weaponManager->CurrentWeaponIsSniper()) {
                m_unk_5C[i]->SetState(4);
                continue;
            }
        }
            int state = m_unk_5C[i]->m_unk_4;
            if (state != 1 && state != 4)
                state = 0;
            m_unk_5C[i]->SetState(1);
            m_unk_5C[i]->SetState(state);
    }
}

namespace Menus {

void MainMenuFlashScreen::Update()
{
    MenuState::Update();
}

void SelectDifficultyMenu::Update()
{
    MenuState::Update();
}

}

void MenuState::Update()
{
    if (m_unk_A4 == -1)
        FocusFirstButton();

    if (m_unk_A4 > -1 &&
        m_unk_A4 < m_unk_5C.size() &&
        m_unk_5C[m_unk_A4]->m_unk_4 != FlashEventableObject::E_STATE_8) {
        FlashManager *manager = FlashManager::GetInstance();
        if (manager->ConfrimForActionMenu() == 0)
            m_unk_5C[m_unk_A4]->SetState(FlashEventableObject::E_STATE_8);
    }

    if (m_eventInfo.m_unk_4 != 0)
        HandleEvent(m_eventInfo);
}

namespace Menus {

void SetAlternativeTouchZone(FlashButton *flashButton, const char *text)
{
    glitch::core::rect<int> a_rect;
    int number = 0;
    int number2 = 0;
    a_rect.UpperLeftCorner.X = 0;
    a_rect.UpperLeftCorner.Y = 0;
    a_rect.LowerRightCorner.X = 0;
    a_rect.LowerRightCorner.Y = 0;
    FlashManager::GetInstance()->GetBounds(a_rect, text);
    int number3 = a_rect.LowerRightCorner.X - a_rect.UpperLeftCorner.X;
    int number4 = a_rect.LowerRightCorner.Y - a_rect.UpperLeftCorner.Y;
    flashButton->GetPos(*&number, number2);
    number = a_rect.UpperLeftCorner.X + number + (a_rect.LowerRightCorner.X - a_rect.UpperLeftCorner.X) / 2;
    number2 = a_rect.UpperLeftCorner.Y + number2 + (a_rect.LowerRightCorner.Y - a_rect.UpperLeftCorner.Y) / 2;
    flashButton->SetBounds(number, number2, number3, number4, 0);
}

void MainMenuConfirm::ShowConfirmText()
{

    m_unk_C4 = Application::GetInstance()->m_unk_70;

    switch (m_unk_CC) {
    case CONFIRM_RESTART_LEVEL: {
        char text[1024];
        GXCharToChar(text, GetString(120), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_RESTART_CHECKPOINT: {
        char text[1024];
        GXCharToChar(text, GetString(121), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_MAIN_MENU: {
        char text[1024];
        GXCharToChar(text, GetString(119), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_4: {
        char text[1024];
        GXCharToChar(text, GetString(829), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_SEARCHING: {
        char text[1024];
        GXCharToChar(text, GetString(1042), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_CONNECTING: {
        char text[1024];
        GXCharToChar(text, GetString(1043), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_NO_GAMES: {
        char text[] = "TO DO LOCALIZATION - No games were found. Do you want to host one?";
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_ERROR: {
        char text[] = "TO DO LOCALIZATION - ERROR!!!";
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_SERVER_FULL: {
        char text[1024];
        GXCharToChar(text, GetString(453), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_SERVER_QUITTED: {
        char text[1024];
        GXCharToChar(text, GetString(248), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_NO_USERNAME: {
        char text[1024];
        GXCharToChar(text, GetString(1267), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_12: {
        char text[1024];
        GXCharToChar(text, GetString(1268), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_13:
    case CONFIRM_14: {
        char text[1024];
        GXCharToChar(text, GetString(1258), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_ONLINE_15: {
        char text[1024];
        GXCharToChar(text, GetString(1269), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_ONLINE_16: {
        char text[1024];
        GXCharToChar(text, GetString(789), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_ONLINE_17: {
        char text[1024];
        GXCharToChar(text, GetString(1270), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_ONLINE_18: {
        char text[1024];
        GXCharToChar(text, GetString(1271), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_ROOM_21: {
        char text[1024];
        GXCharToChar(text, GetString(1274), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_ROOM_22: {
        char text[1024];
        GXCharToChar(text, GetString(1273), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_LOBBY_LOST:
    case CONFIRM_LOBBY_LOST_2: {
        char text[1024];
        GXCharToChar(text, GetString(1272), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_NO_WLAN:
    case CONFIRM_NO_WLAN_2: {
        char text[1024];
        GXCharToChar(text, GetString(158), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_KICKED: {
        char text[1024];
        GXCharToChar(text, GetString(1047), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_26: {
        char text[1024];
        GXCharToChar(text, GetString(1048), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_NEW_GAME: {
        char text[1024];
        GXCharToChar(text, GetString(1053), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_NEW_GAME_OPTION: {
        char text[1024];
        bool isFrench = Application::GetInstance()->m_unk_88 == LANGUAGE_FRENCH;
        GXCharToChar(text, GetString(1187), isFrench);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_29: {
        char text[1024];
        GXCharToChar(text, GetString(1163), false);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_LOGIN: {
        char text[1024];
        char secondText[1024];
        GXCharToChar(text, GetString(1278), false);
        GXCharToChar(secondText, GetString(1277), false);
        strcat(text, " ");
        strcat(text, secondText);
        FlashManager::GetInstance()->SetText("txt_message", text, false);
        break;
    }
    case CONFIRM_EXIT: {
        char secondText[1024];
        GXCharToChar(secondText, GetString(1054), false);
        FlashManager::GetInstance()->SetText("txt_message", secondText, false);
        break;
    }
    case CONFIRM_RESOLUTION: {
        char secondText[1024];
        GXCharToChar(secondText, GetString(1055), false);
        FlashManager::GetInstance()->SetText("txt_message", secondText, false);
        break;
    }
    }

    int textHeight = FlashManager::GetInstance()->GetTextHeight("txt_message");
    glitch::core::recti bounds(0, 0, 0, 0);
    FlashManager::GetInstance()->GetBounds(bounds, "messagebox_bg");
    int backgroundX = 0;
    int backgroundY = 0;
    FlashManager::GetInstance()->GetPosition("messagebox_bg", backgroundX, backgroundY);
    int textX = 0;
    int textY = 0;
    FlashManager::GetInstance()->GetPosition("txt_message", textX, textY);
    FlashManager::GetInstance()->SetPosition("txt_message", textX, bounds.UpperLeftCorner.Y + (bounds.LowerRightCorner.Y - bounds.UpperLeftCorner.Y - textHeight) / 2);
    FlashManager::GetInstance()->SetVisible("txt_message", true, false);
}

void MainMenuConfirm::SetConfirmActionType(int type)
{
    m_unk_CC = type;

    int confirmText = TEXT_CONFIRM;
    int cancelText = TEXT_CANCEL;
    if (type == 30) {
        confirmText = TEXT_CONTINUE;
        cancelText = TEXT_BACK;
    }
    m_unk_D0->SetText(confirmText);
    m_unk_D4->SetText(cancelText);

    FocusButton(0);
    m_unk_D0->SetVisible(false);
    m_unk_D4->SetVisible(false);
    m_unk_DC->SetVisible(false);
    m_unk_D8->SetVisible(false);

    switch (m_unk_CC) {
    case 8: case 9: case 10: case 11: case 12: case 13:
    case 15: case 16: case 17: case 18: case 19: case 20:
    case 21: case 22: case 23: case 24: case 25: case 29:
        m_unk_DC->SetVisible(true);
        FocusButton(3);
        break;

    case 14:
        m_unk_D0->SetVisible(true);
        m_unk_D4->SetVisible(true);
        m_unk_DC->SetVisible(false);
        break;

    case 5:
    case 6:
    case 26:
        m_unk_D0->SetVisible(false);
        m_unk_D4->SetVisible(false);
        break;

    case 27:
    case 28:
    case 30:
    case 31:
    case 32:
        m_unk_D0->SetVisible(true);
        m_unk_D4->SetVisible(true);
        break;
    }
}

void OptionsState::ShowTexts(bool visible)
{
    FlashManager::GetInstance()->SetVisible("btn_lok_options_title", visible, false);
    for (int index = 0; index < m_unk_5C.size(); ++index)
        static_cast<FlashButton *>(m_unk_5C[index])->SetVisible(visible);
}

bool SelectDifficultyMenu::Notify(const MenuWidget *, int)
{
    return false;
}

void MainMenuConfirm::FocusLeftControl()
{
    MenuState::FocusUpperControl();
}

void MainMenuConfirm::FocusRightControl()
{
    MenuState::FocusLowerControl();
}

void MainMenuConfirm::FocusLowerControl()
{
}

void MainMenuConfirm::FocusUpperControl()
{
}

bool MainMenuConfirm::Notify(const MenuWidget *, int)
{
    return false;
}

bool OptionsState::Notify(const MenuWidget *, int)
{
    return false;
}

bool MainMenuState::Notify(const MenuWidget *, int)
{
    return false;
}

void MainMenuIntroState::HandleEvent(const SEventInfo &event)
{
    if (!m_unk_C1) {
        if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2)
            m_eventInfo = event;

        m_eventInfo.m_unk_4 = 0;
    }
}

bool MainMenuIntroState::Notify(const MenuWidget *, int)
{
    return false;
}

bool MainMenuFlashScreen::Notify(const MenuWidget *menuWidget, int value)
{
    return 0;
}

}

void MenuState::UpdateFocusedSlider(int, int, int)
{
}

void MenuState::SetupMenuForInput()
{
    FocusFirstButton();
    FindAndRegisterBackButton();
    m_unk_B8 = false;
    m_unk_BC = -1;
}

void MenuState::FocusLowerControl()
{
    int currentIndex = m_unk_A4;
    int excludedIndex = m_unk_B0;
    if (excludedIndex != currentIndex) {
        int index = currentIndex;
        do {
            ++index;
            if (index > m_unk_5C.size() - 1)
                index = 0;
        } while ((excludedIndex != -1 && index == excludedIndex) ||
                 (m_unk_5C[index]->m_unk_4 != FlashEventableObject::E_STATE_0 &&
                  index != currentIndex) ||
                 m_unk_5C[index]->m_unk_8 == 0x114 ||
                 m_unk_5C[index]->m_unk_8 == 0x115 ||
                 m_unk_5C[index]->m_unk_8 == 0x116 ||
                 m_unk_5C[index]->m_unk_C == 0xF);

        if (index != currentIndex)
            FocusButton(index);
    }
}

void MenuState::FocusUpperControl()
{
    int currentIndex = m_unk_A4;
    int excludedIndex = m_unk_B0;
    if (excludedIndex != currentIndex) {
        int index = currentIndex;
        do {
            --index;
            if (index < 0)
                index = m_unk_5C.size() - 1;
        } while ((excludedIndex != -1 && index == excludedIndex) ||
                 (IsButtonDisabled(m_unk_5C[index]) &&
                  index != currentIndex) ||
                 m_unk_5C[index]->m_unk_8 == 0x114 ||
                 m_unk_5C[index]->m_unk_8 == 0x115 ||
                 m_unk_5C[index]->m_unk_8 == 0x116 ||
                 m_unk_5C[index]->m_unk_C == 0xF);

        if (index != currentIndex)
            FocusButton(index);
    }
}

void MenuState::OnBoundsTaken()
{
}

void MenuState::UpdateLocalization()
{
}

bool MenuState::Notify(const MenuWidget *, int)
{
    return false;
}

void MenuState::LostFocus()
{
    m_unk_C0 = false;
}

void MenuState::ConsumeEvent()
{
    m_eventInfo.m_unk_4 = 0;
}

void MenuState::HandleEvent(const SEventInfo &)
{
}
