#include "glitch/ps/PSConstants.h"

#include "Menus/CustomizeGamepad.h"

#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/EvJoystick.h"
#include "game/EvKeyboard.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GlobalEventManager.h"
#include "game/IEvent.h"
#include "game/MenuWidget.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

#include <boost/lexical_cast.hpp>
#include <cstdio>
#include <cstring>
#include <string>

void GXCharToChar(char *, const char *, bool);

enum
{
    ACTION_COUNT = 10,
    GAMEPAD_CONTROL_COUNT = 16,

    // the d-pad axes have no picture and cannot be assigned
    CONTROL_AXIS_FIRST = 8,
    CONTROL_AXIS_LAST = 9,

    NO_SELECTION = -1,
    OUTSIDE = -1000,

    STATE_IN_GAME_MENU = 0x22,

    EVENT_CLICK = 2,

    EVENT_LISTENER_JOYSTICK = 0,
    EVENT_LISTENER_KEYBOARD = 4,

    KEY_ESCAPE = 27,

    // the menu exists twice: in the game and in the main menu
    BUTTON_IGM_BACK = 0x14,
    BUTTON_IGM_FIRST_ACTION = 0x47,
    BUTTON_IGM_LAST_ACTION = 0x50,
    BUTTON_IGM_DEFAULT = 0x51,
    BUTTON_IGM_SCREEN_1 = 0x52,
    BUTTON_IGM_SCREEN_2 = 0x53,

    BUTTON_BACK = 0x104,
    BUTTON_FIRST_ACTION = 0x147,
    BUTTON_LAST_ACTION = 0x150,
    BUTTON_DEFAULT = 0x151,
    BUTTON_SCREEN_1 = 0x152,
    BUTTON_SCREEN_2 = 0x153,

    // positions in the list of focusable objects, after the ten actions
    FOCUS_SCREEN_1 = 10,
    FOCUS_SCREEN_2 = 11,
    FOCUS_DEFAULT = 12,
    FOCUS_BACK = 13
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

namespace Menus {

bool CustomizeGamepad::Notify(const MenuWidget *, int)
{
    return false;
}

void CustomizeGamepad::FocusUpperControl()
{
    int next;
    if ((m_unk_A4 >= 1 && m_unk_A4 <= 4) || (m_unk_A4 >= 6 && m_unk_A4 <= 9))
        next = m_unk_A4 - 1;
    else if (m_unk_A4 == 0 || m_unk_A4 == 5)
        next = FOCUS_SCREEN_1;
    else if (m_unk_A4 == FOCUS_BACK)
        next = 4;
    else if (m_unk_A4 == FOCUS_DEFAULT)
        next = 9;
    else
        return;

    FocusButton(next);
}

void CustomizeGamepad::FocusLowerControl()
{
    int next;
    if ((m_unk_A4 >= 0 && m_unk_A4 <= 3) || (m_unk_A4 >= 5 && m_unk_A4 <= 8))
        next = m_unk_A4 + 1;
    else if (m_unk_A4 == 4)
        next = FOCUS_BACK;
    else if (m_unk_A4 == 9)
        next = FOCUS_DEFAULT;
    else if (m_unk_A4 == FOCUS_SCREEN_1 || m_unk_A4 == FOCUS_SCREEN_2)
        next = 5;
    else
        return;

    FocusButton(next);
}

void CustomizeGamepad::FocusRightControl()
{
    int next;
    if (m_unk_A4 >= 0 && m_unk_A4 <= 4)
        next = m_unk_A4 + 5;
    else if (m_unk_A4 >= 5 && m_unk_A4 <= 9)
        next = m_unk_A4 - 5;
    else if (m_unk_A4 == FOCUS_SCREEN_1)
        next = FOCUS_SCREEN_2;
    else if (m_unk_A4 == FOCUS_SCREEN_2)
        next = FOCUS_SCREEN_1;
    else if (m_unk_A4 == FOCUS_BACK)
        next = FOCUS_DEFAULT;
    else if (m_unk_A4 == FOCUS_DEFAULT)
        next = FOCUS_BACK;
    else
        return;

    FocusButton(next);
}

void CustomizeGamepad::FocusLeftControl()
{
    FocusRightControl();
}

void CustomizeGamepad::HandleKeyboardEvent(EvKeyboard *event)
{
    if (!m_unk_134)
        MenuState::HandleKeyboardEvent(event);
}

void CustomizeGamepad::UpdateButtonImage(int action)
{
    if (action == NO_SELECTION)
        return;

    int x;
    int y;
    m_unk_D8[action]->GetPosition(x, y);
    if (m_unk_F8[action] != NO_SELECTION)
        m_unk_E4[m_unk_F8[action]]->SetPosition(x, y);
}

void CustomizeGamepad::UpdateButtonsImages()
{
    for (int i = 0; i < GAMEPAD_CONTROL_COUNT; ++i) {
        if (m_unk_E4[i])
            m_unk_E4[i]->SetPosition(OUTSIDE, OUTSIDE);
    }

    for (int i = 0; i < ACTION_COUNT; ++i)
        UpdateButtonImage(i);
}

void CustomizeGamepad::Update()
{
    MenuState::Update();
}

}


namespace Menus {

CustomizeGamepad::~CustomizeGamepad()
{
}

void CustomizeGamepad::EnterListenerMode()
{
    if (m_unk_F4 == NO_SELECTION) {
        return;
    }

    IEventRecv *receiver = this;

    GlobalEventManager::GetInstance()->attach(EVENT_LISTENER_KEYBOARD, receiver);

    GlobalEventManager::GetInstance()->attach(EVENT_LISTENER_JOYSTICK, receiver);

    for (int i = 0; i < static_cast<int>(m_unk_5C.size()); ++i) {
        if (m_unk_F4 != i) {
            m_unk_5C[i]->SetState(1);
        }
    }

    m_unk_134 = true;
    FlashManager::GetInstance()->m_unk_284 = true;

    if (m_unk_F8[m_unk_F4] != NO_SELECTION) {
        m_unk_E4[m_unk_F8[m_unk_F4]]->SetPosition(OUTSIDE, OUTSIDE);
    }
    static_cast<FlashButton *>(m_unk_5C[m_unk_F4])->m_unk_14.GotoFrame("waiting", true);

    char hint[512];
    GXCharToChar(hint, GetString(1400), false);
    FlashManager::GetInstance()->SetText("txt_cg_hint", hint, false, true);
    FlashManager::GetInstance()->SetVisible("txt_cg_hint", true, false);
}

bool CustomizeGamepad::IsValidButton(int button) const
{
    int control = CGameSettings::GetInstance()->GetBtnIDfromCurrentGamepad(button);
    return control != CONTROL_AXIS_FIRST && control != CONTROL_AXIS_LAST;
}

void CustomizeGamepad::Save()
{
    memcpy(&CGameSettings::GetInstance()->m_unk_52C, m_unk_F8, sizeof(m_unk_F8));
}

void CustomizeGamepad::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->m_unk_284 = false;

    if (m_unk_F0 == STATE_IN_GAME_MENU)
        FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);

    FlashManager::GetInstance()->SetVisible("txt_default", false, false);
    FlashManager::GetInstance()->SetVisible("btn_default", false, false);
    Save();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void CustomizeGamepad::Load()
{

    memcpy(m_unk_F8, &CGameSettings::GetInstance()->m_unk_52C,
                     sizeof(m_unk_F8));
}

void CustomizeGamepad::SetDefaultControls()
{

    CGameSettings::GetInstance()->SetDefaultGamepadControls();
    Load();
    UpdateButtonsImages();
    m_unk_134 = false;
    m_unk_F4 = NO_SELECTION;
}

void CustomizeGamepad::GotFocus()
{
    MenuState::GotFocus();

    if (m_unk_F0 == STATE_IN_GAME_MENU)
        FlashManager::GetInstance()->SetVisible("widgetIGM", true, false);

    char text[128];
    GXCharToChar(text, GetString(753), false);
    FlashManager::GetInstance()->SetText("txt_title_customize_gamepad", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_title_customize_gamepad", true, false);
    GXCharToChar(text, GetString(1363), false);
    FlashManager::GetInstance()->SetText("txt_cg_fire", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_cg_fire", true, false);
    GXCharToChar(text, GetString(1364), false);
    FlashManager::GetInstance()->SetText("txt_cg_reload", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_cg_reload", true, false);
    GXCharToChar(text, GetString(1365), false);
    FlashManager::GetInstance()->SetText("txt_cg_aimweapon", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_cg_aimweapon", true, false);
    GXCharToChar(text, GetString(1366), false);
    FlashManager::GetInstance()->SetText("txt_cg_slowmo", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_cg_slowmo", true, false);
    GXCharToChar(text, GetString(1367), false);
    FlashManager::GetInstance()->SetText("txt_cg_melee", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_cg_melee", true, false);
    GXCharToChar(text, GetString(1368), false);
    FlashManager::GetInstance()->SetText("txt_cg_run", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_cg_run", true, false);
    GXCharToChar(text, GetString(1369), false);
    FlashManager::GetInstance()->SetText("txt_cg_crouch", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_cg_crouch", true, false);
    GXCharToChar(text, GetString(1370), false);
    FlashManager::GetInstance()->SetText("txt_cg_interact", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_cg_interact", true, false);
    GXCharToChar(text, GetString(1371), false);
    FlashManager::GetInstance()->SetText("txt_cg_change_weapon_left", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_cg_change_weapon_left", true, false);
    GXCharToChar(text, GetString(1372), false);
    FlashManager::GetInstance()->SetText("txt_cg_change_weapon_right", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_cg_change_weapon_right", true, false);
    GXCharToChar(text, GetString(1358), false);
    FlashManager::GetInstance()->SetText("txt_cg_gamepad", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_cg_gamepad", true, false);
    GXCharToChar(text, GetString(1379), false);
    FlashManager::GetInstance()->SetText("txt_cg_hint", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_cg_hint", true, false);
    FlashManager::GetInstance()->SetVisible("txt_default", true, false);

    for (int i = 0; i < ACTION_COUNT; ++i)
        m_unk_D8[i]->SetVisible(false);
    for (int i = 0; i < GAMEPAD_CONTROL_COUNT; ++i) {
        if (m_unk_E4[i])
            m_unk_E4[i]->SetVisible(true);
    }

    Load();
    UpdateButtonsImages();
    m_unk_134 = false;
    m_unk_F4 = NO_SELECTION;
    GetFlashEventManager()->SetHandler(this);
}

void CustomizeGamepad::ExitListenerMode()
{
    if (m_unk_F4 == NO_SELECTION) {
        return;
    }

    IEventRecv *receiver = this;

    GlobalEventManager::GetInstance()->detach(EVENT_LISTENER_KEYBOARD, receiver);

    GlobalEventManager::GetInstance()->detach(EVENT_LISTENER_JOYSTICK, receiver);

    for (int i = 0; i < static_cast<int>(m_unk_5C.size()); ++i) {
        if (m_unk_F4 != i) {
            m_unk_5C[i]->SetState(0);
        }
    }

    static_cast<FlashButton *>(m_unk_5C[m_unk_F4])->m_unk_14.GotoFrame("pressed", true);
    FlashManager::GetInstance()->m_unk_284 = false;
    m_unk_134 = false;
    m_unk_F4 = NO_SELECTION;

    VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);

    char hint[512];
    GXCharToChar(hint, GetString(1379), false);
    FlashManager::GetInstance()->SetText("txt_cg_hint", hint, false, true);
    FlashManager::GetInstance()->SetVisible("txt_cg_hint", true, false);
}

void CustomizeGamepad::onEvent(const IEvent *event, const EventManager *)
{
    if (static_cast<unsigned int>(m_unk_F4) >= ACTION_COUNT)
        return;

    if (event->m_unk_4 == EVENT_JOYSTICK) {
        const EvJoystick *joystick = static_cast<const EvJoystick *>(event);
        if (joystick->m_value != 1.0f)
            return;
        if (!IsValidButton(joystick->m_control))
            return;

        int selectedIndex = m_unk_F4;
        int control = joystick->m_control;
        m_unk_F8[selectedIndex] =
            CGameSettings::GetInstance()->GetBtnIDfromCurrentGamepad(control);

        UpdateButtonImage(m_unk_F4);
        selectedIndex = m_unk_F4;
        int buttonId = m_unk_F8[selectedIndex];
        for (int index = 0; index < ACTION_COUNT; ++index) {
            if (index != selectedIndex && m_unk_F8[index] == buttonId) {
                m_unk_F8[index] = NO_SELECTION;
                break;
            }
        }

        ExitListenerMode();
    } else if (event->m_unk_4 == EVENT_KEYBOARD) {
        const EvKeyboard *keyboard = static_cast<const EvKeyboard *>(event);
        if (keyboard->m_keycode != KEY_ESCAPE || keyboard->m_pressed)
            return;

        UpdateButtonImage(m_unk_F4);
        ExitListenerMode();
    }
}

void CustomizeGamepad::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_CLICK)
        return;

    if (event.m_unk_20 >= BUTTON_FIRST_ACTION && event.m_unk_20 <= BUTTON_LAST_ACTION) {
        if (!m_unk_134) {
            VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            m_unk_F4 = event.m_unk_20 - BUTTON_FIRST_ACTION;
            EnterListenerMode();
        }
        return;
    }
    if (event.m_unk_20 >= BUTTON_IGM_FIRST_ACTION && event.m_unk_20 <= BUTTON_IGM_LAST_ACTION) {
        if (!m_unk_134) {
            VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            m_unk_F4 = event.m_unk_20 - BUTTON_IGM_FIRST_ACTION;
            EnterListenerMode();
        }
        return;
    }

    switch (event.m_unk_20) {
    case BUTTON_SCREEN_1:
    case BUTTON_SCREEN_2:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        FlashManager::GetInstance()->PushMenu("MainMenuCustomizeControls", false);
        break;
    case BUTTON_IGM_SCREEN_1:
    case BUTTON_IGM_SCREEN_2:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        FlashManager::GetInstance()->PushMenu("IgmCustomizeControls", false);
        break;
    case BUTTON_DEFAULT:
    case BUTTON_IGM_DEFAULT:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        SetDefaultControls();
        break;
    case BUTTON_BACK:
        VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        break;
    case BUTTON_IGM_BACK:
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        break;
    }
}

CustomizeGamepad::CustomizeGamepad(int stateId)
    : MenuState("CustomizeGamepad")
{
    m_unk_F0 = stateId;
    m_unk_90.push_back(m_unk_F0);

    int firstAction;
    if (m_unk_F0 == STATE_IN_GAME_MENU) {
        m_unk_C8 = new FlashButton("btn_igmback", BUTTON_IGM_BACK, "txt_back", 764, false, false);
        m_unk_CC = new FlashButton("btn_default", BUTTON_IGM_DEFAULT, "txt_default", 1361, false, false);
        m_unk_D0 = new FlashButton("btn_cg_cscreen1", BUTTON_IGM_SCREEN_1, NULL, -1, false, false);
        m_unk_D4 = new FlashButton("btn_cg_cscreen2", BUTTON_IGM_SCREEN_2, NULL, -1, false, false);
        firstAction = BUTTON_IGM_FIRST_ACTION;
    } else {
        m_unk_C8 = new FlashButton("btn_back", BUTTON_BACK, "txt_back", 84, false, false);
        m_unk_CC = new FlashButton("btn_default", BUTTON_DEFAULT, "txt_default", 1361, false, false);
        m_unk_D0 = new FlashButton("btn_cg_cscreen1", BUTTON_SCREEN_1, NULL, -1, false, false);
        m_unk_D4 = new FlashButton("btn_cg_cscreen2", BUTTON_SCREEN_2, NULL, -1, false, false);
        firstAction = BUTTON_FIRST_ACTION;
    }

    FlashCharacter *character = NULL;
    std::string anchorPrefix("anchor_c_gamepad_");
    std::string buttonPrefix("btn_cg_button_");
    std::string name;
    for (int i = 0; i < ACTION_COUNT; ++i) {
        std::string number = boost::lexical_cast<std::string>(static_cast<int>(i));
        name = anchorPrefix + number;
        character = new FlashCharacter(name.c_str(), false);
        m_unk_D8.push_back(character);
        name = buttonPrefix + number;
        FlashButton *button = new FlashButton(name.c_str(), firstAction + i, NULL, -1, false, false);
        m_unk_5C.push_back(button);
    }
    m_unk_5C.push_back(m_unk_D0);
    m_unk_5C.push_back(m_unk_D4);
    m_unk_5C.push_back(m_unk_CC);
    m_unk_5C.push_back(m_unk_C8);

    std::string controlPrefix("control_button_");
    for (int i = 0; i < GAMEPAD_CONTROL_COUNT; ++i) {
        std::string number = boost::lexical_cast<std::string>(static_cast<int>(i));
        name = controlPrefix + number;
        if (i == CONTROL_AXIS_FIRST || i == CONTROL_AXIS_LAST)
            character = NULL;
        else
            character = new FlashCharacter(name.c_str(), false);
        m_unk_E4.push_back(character);
    }
}

}
