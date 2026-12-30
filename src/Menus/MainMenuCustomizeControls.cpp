#include "glitch/ps/PSConstants.h"

#include "Menus/MainMenuCustomizeControls.h"

#include "game/Application.h"

#include "game/CGameSettings.h"

#include "game/CStrings.h"

#include "game/EvKeyboard.h"

#include "game/FlashButton.h"

#include "game/FlashEventManager.h"

#include "game/FlashManager.h"

#include "game/GlobalEventManager.h"

#include "game/MenuWidget.h"

#include "game/VoxSoundManager.h"

#include "glitch/core/vector3d.h"

#include <cstdio>

#include <cstring>

void GXCharToChar(char *, const char *, bool);

void GetStringForKeycode(char *, int);

enum
{
    KEY_COUNT = 14,

    KEY_RETURN = 13,
    KEY_ESCAPE = 27,
    KEY_SPACE = 32,
    KEY_LEFT = 37,
    KEY_UP = 38,
    KEY_RIGHT = 39,
    KEY_DOWN = 40,

    EVENT_NONE = 0,
    EVENT_CLICK = 2,

    BUTTON_FIRE_WEAPON = 309,
    BUTTON_RELOAD = 310,
    BUTTON_AIM_WEAPON = 311,
    BUTTON_SLOW_MOTION = 312,
    BUTTON_MELEE = 313,
    BUTTON_RUN = 314,
    BUTTON_CROUCH = 315,
    BUTTON_INTERACT = 316,
    BUTTON_CHANGE_WEAPON_LEFT = 317,
    BUTTON_CHANGE_WEAPON_RIGHT = 318,
    BUTTON_MOVE_FORWARD = 319,
    BUTTON_MOVE_BACKWARD = 320,
    BUTTON_MOVE_LEFT = 321,
    BUTTON_MOVE_RIGHT = 322,
    BUTTON_FIRST_KEY = BUTTON_FIRE_WEAPON,
    BUTTON_LAST_KEY = BUTTON_MOVE_RIGHT,
    BUTTON_DEFAULT = 323,
    BUTTON_SCREEN_1 = 324,
    BUTTON_SCREEN_2 = 325,
    BUTTON_BACK = 260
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
bool MainMenuCustomizeControls::Notify(const MenuWidget *, int)
{
    return true;
}
}

namespace Menus {
bool MainMenuCustomizeControls::IsValidKeycode(int keycode) const
{
    return (keycode >= 'A' && keycode <= 'Z') || (keycode >= '0' && keycode <= '9')
        || keycode == 0x8b || keycode == 0x8c || keycode == 0x8d || keycode == 0x8e
        || keycode == 0x10 || keycode == KEY_SPACE || keycode == 0x8f || keycode == 0x90
        || keycode == 3 || keycode == KEY_RETURN || keycode == 0x11 || keycode == 8
        || keycode == 9 || keycode == 0xa6;
}
}

namespace Menus {
void MainMenuCustomizeControls::FocusUpperControl()
{
    int next;
    if ((m_unk_A4 >= 1 && m_unk_A4 <= 6) || (m_unk_A4 >= 8 && m_unk_A4 <= 13))
        next = m_unk_A4 - 1;
    else if (m_unk_A4 == 0 || m_unk_A4 == 7)
        next = 14;
    else if (m_unk_A4 == 17)
        next = 6;
    else if (m_unk_A4 == 16)
        next = 13;
    else
        return;
    FocusButton(next);
}
}

namespace Menus {
void MainMenuCustomizeControls::FocusLowerControl()
{
    int next;
    if ((m_unk_A4 >= 0 && m_unk_A4 <= 5) || (m_unk_A4 >= 7 && m_unk_A4 <= 12))
        next = m_unk_A4 + 1;
    else if (m_unk_A4 == 6)
        next = 17;
    else if (m_unk_A4 == 13)
        next = 16;
    else if (m_unk_A4 == 14 || m_unk_A4 == 15)
        next = 7;
    else
        return;
    FocusButton(next);
}
}

namespace Menus {
void MainMenuCustomizeControls::FocusRightControl()
{
    int next;
    if (m_unk_A4 >= 0 && m_unk_A4 <= 6)
        next = m_unk_A4 + 7;
    else if (m_unk_A4 >= 7 && m_unk_A4 <= 13)
        next = m_unk_A4 - 7;
    else if (m_unk_A4 == 14)
        next = 15;
    else if (m_unk_A4 == 15)
        next = 14;
    else if (m_unk_A4 == 17)
        next = 16;
    else if (m_unk_A4 == 16)
        next = 17;
    else
        return;
    FocusButton(next);
}
}

namespace Menus {
void MainMenuCustomizeControls::FocusLeftControl()
{
    FocusRightControl();
}
}

namespace Menus {
void MainMenuCustomizeControls::UpdateButtonText(int index, const char *text)
{
    char keyName[32] = "";
    int keycode = m_unk_104[index];
    if (text)
    {
        FlashManager::GetInstance()->SetText(m_unk_C8[index], text, false);
    }
    else
    {
        GetStringForKeycode(keyName, keycode);
        FlashManager::GetInstance()->SetText(m_unk_C8[index], keyName, false);
        FlashManager::GetInstance()->SetVisible(m_unk_C8[index], true, false);
    }
}
}

namespace Menus {
void MainMenuCustomizeControls::Load()
{
    memcpy(m_unk_104, &CGameSettings::GetInstance()->m_unk_4F0, sizeof(m_unk_104));
}
}

namespace Menus {
void MainMenuCustomizeControls::Update()
{
    MenuState::Update();
}
}

namespace Menus {
MainMenuCustomizeControls::~MainMenuCustomizeControls()
{
}
}

namespace Menus {
MainMenuCustomizeControls::MainMenuCustomizeControls()
    : MenuState("MainMenuCustomizeControls")
{
    m_unk_140 = -1;
    m_unk_144 = false;
    m_unk_145 = false;
    m_unk_90.push_back(33);
    Load();

    m_unk_5C.push_back(new FlashButton("fire_weapon_button", BUTTON_FIRE_WEAPON, "fire_weapon_button_text", -1, false, false));
    m_unk_5C.push_back(new FlashButton("reload_button", BUTTON_RELOAD, "reload_button_text", -1, false, false));
    m_unk_5C.push_back(new FlashButton("aim_weapon_button", BUTTON_AIM_WEAPON, "aim_weapon_button_text", -1, false, false));
    m_unk_5C.push_back(new FlashButton("slow_motion_button", BUTTON_SLOW_MOTION, "slow_motion_button_text", -1, false, false));
    m_unk_5C.push_back(new FlashButton("melee_button", BUTTON_MELEE, "melee_button_text", -1, false, false));
    m_unk_5C.push_back(new FlashButton("run_button", BUTTON_RUN, "run_button_text", -1, false, false));
    m_unk_5C.push_back(new FlashButton("crouch_button", BUTTON_CROUCH, "crouch_button_text", -1, false, false));
    m_unk_5C.push_back(new FlashButton("interact_button", BUTTON_INTERACT, "interact_button_text", -1, false, false));
    m_unk_5C.push_back(new FlashButton("change_weapon_left_button", BUTTON_CHANGE_WEAPON_LEFT, "change_weapon_left_button_text", -1, false, false));
    m_unk_5C.push_back(new FlashButton("change_weapon_right_button", BUTTON_CHANGE_WEAPON_RIGHT, "change_weapon_right_button_text", -1, false, false));
    m_unk_5C.push_back(new FlashButton("move_forward_button", BUTTON_MOVE_FORWARD, "move_forward_button_text", -1, false, false));
    m_unk_5C.push_back(new FlashButton("move_backward_button", BUTTON_MOVE_BACKWARD, "move_backward_button_text", -1, false, false));
    m_unk_5C.push_back(new FlashButton("move_left_button", BUTTON_MOVE_LEFT, "move_left_button_text", -1, false, false));
    m_unk_5C.push_back(new FlashButton("move_right_button", BUTTON_MOVE_RIGHT, "move_right_button_text", -1, false, false));

    const char *textNames[KEY_COUNT] = {
        "fire_weapon_button_text",
        "reload_button_text",
        "aim_weapon_button_text",
        "slow_motion_button_text",
        "melee_button_text",
        "run_button_text",
        "crouch_button_text",
        "interact_button_text",
        "change_weapon_left_button_text",
        "change_weapon_right_button_text",
        "move_forward_button_text",
        "move_backward_button_text",
        "move_left_button_text",
        "move_right_button_text",
    };
    memcpy(m_unk_C8, textNames, sizeof(textNames));

    m_unk_148 = new FlashButton("btn_default", BUTTON_DEFAULT, "txt_default", 1361, false, false);
    m_unk_14C = new FlashButton("btn_ck_cscreen1", BUTTON_SCREEN_1, NULL, -1, false, false);
    m_unk_150 = new FlashButton("btn_ck_cscreen2", BUTTON_SCREEN_2, NULL, -1, false, false);
    m_unk_5C.push_back(m_unk_14C);
    m_unk_5C.push_back(m_unk_150);
    m_unk_5C.push_back(m_unk_148);
    m_unk_5C.push_back(new FlashButton("btn_back", BUTTON_BACK, "txt_back", 84, false, false));
}
}

namespace Menus {
void MainMenuCustomizeControls::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("txt_default", false, false);
    FlashManager::GetInstance()->SetVisible("btn_default", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}
}

namespace Menus {
void MainMenuCustomizeControls::EnterKeyMode()
{
    if (m_unk_140 == -1)
        return;

    GlobalEventManager::GetInstance()->attach(0, this);
    for (int i = 0; i < (int)m_unk_5C.size(); ++i)
    {
        if (m_unk_140 != i)
            m_unk_5C[i]->SetState(1);
    }
    m_unk_145 = true;
    UpdateButtonText(m_unk_140, "_");

    char hint[512];
    GXCharToChar(hint, GetString(1380), false);
    FlashManager::GetInstance()->SetText("txt_ck_hint", hint, false);
    FlashManager::GetInstance()->SetVisible("txt_ck_hint", true, false);
}
}

namespace Menus {
void MainMenuCustomizeControls::Save()
{
    memcpy(&CGameSettings::GetInstance()->m_unk_4F0, m_unk_104, sizeof(m_unk_104));
}
}

namespace Menus {
void MainMenuCustomizeControls::HandleKeyboardEvent(EvKeyboard *event)
{
    if (m_unk_145 || !event->m_pressed)
        return;

    switch (event->m_keycode)
    {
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
        if (m_unk_A4 < 0 || m_unk_A4 > (int)m_unk_5C.size() - 1 || m_unk_5C.size() == 0)
            break;
        m_unk_144 = true;
        DoClickOnButton(m_unk_5C[m_unk_A4]);
        break;
    case KEY_ESCAPE:
        if (m_flashEventableObject)
            DoClickOnButton(m_flashEventableObject);
        break;
    }
}
}

namespace Menus {
void MainMenuCustomizeControls::ExitKeyMode()
{
    if (m_unk_140 == -1)
        return;

    GlobalEventManager::GetInstance()->detach(0, this);
    for (int i = 0; i < (int)m_unk_5C.size(); ++i)
    {
        if (m_unk_140 != i)
            m_unk_5C[i]->SetState(0);
    }
    m_unk_145 = false;
    m_unk_140 = -1;

    char hint[512];
    GXCharToChar(hint, GetString(1379), false);
    FlashManager::GetInstance()->SetText("txt_ck_hint", hint, false, true);
    FlashManager::GetInstance()->SetVisible("txt_ck_hint", true, false);
    VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
}
}

namespace Menus {
void MainMenuCustomizeControls::onEvent(const IEvent *event, const EventManager *)
{
    unsigned int index = static_cast<unsigned int>(m_unk_140);
    if (index >= KEY_COUNT)
        return;

    if (m_unk_144)
    {
        m_unk_144 = false;
        return;
    }

    const EvKeyboard *keyboard = static_cast<const EvKeyboard *>(event);
    if (keyboard->m_pressed)
        return;

    int keycode = keyboard->m_keycode;
    if (IsValidKeycode(keycode))
    {
        m_unk_104[index] = keycode;
        UpdateButtonText(index, NULL);

        int selectedIndex = m_unk_140;
        int selectedKey = m_unk_104[selectedIndex];
        for (int entry = 0; entry < KEY_COUNT; ++entry)
        {
            if (entry != selectedIndex && m_unk_104[entry] == selectedKey)
            {
                m_unk_104[entry] = -1;
                UpdateButtonText(entry, "???");
                ExitKeyMode();
                return;
            }
        }
    }
    else
    {
        if (keycode != KEY_ESCAPE)
            return;
        UpdateButtonText(index, NULL);
    }

    ExitKeyMode();
}
}

namespace Menus {
void MainMenuCustomizeControls::SetDefaultControls()
{
    CGameSettings::GetInstance()->SetDefaultKeyboardControls();
    Load();
    for (int i = 0; i < KEY_COUNT; ++i)
        UpdateButtonText(i, NULL);

    m_unk_145 = false;
    m_unk_140 = -1;
}
}

namespace Menus {
void MainMenuCustomizeControls::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_NONE)
        return;
    if (event.m_unk_C != EVENT_CLICK)
        return;

    if (event.m_unk_20 >= BUTTON_FIRST_KEY && event.m_unk_20 <= BUTTON_LAST_KEY)
    {
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        m_unk_140 = event.m_unk_20 - BUTTON_FIRST_KEY;
        EnterKeyMode();
        return;
    }

    switch (event.m_unk_20)
    {
    case BUTTON_SCREEN_1:
    case BUTTON_SCREEN_2:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        FlashManager::GetInstance()->PushMenu("CustomizeGamepad", false);
        break;
    case BUTTON_DEFAULT:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        SetDefaultControls();
        break;
    case BUTTON_BACK:
        Save();
        VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        break;
    }
}
}

// place unknown

namespace Menus {
void MainMenuCustomizeControls::GotFocus()
{
    MenuState::GotFocus();

    char text[128];
    GXCharToChar(text, GetString(753), false);
    FlashManager::GetInstance()->SetText("txt_title_customize_keyboard", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_title_customize_keyboard", true, false);
    GXCharToChar(text, GetString(1363), false);
    FlashManager::GetInstance()->SetText("txt_fire_weapon", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_fire_weapon", true, false);
    GXCharToChar(text, GetString(1364), false);
    FlashManager::GetInstance()->SetText("txt_reload", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_reload", true, false);
    GXCharToChar(text, GetString(1365), false);
    FlashManager::GetInstance()->SetText("txt_aim_weapon", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_aim_weapon", true, false);
    GXCharToChar(text, GetString(1366), false);
    FlashManager::GetInstance()->SetText("txt_slowmo", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_slowmo", true, false);
    GXCharToChar(text, GetString(1367), false);
    FlashManager::GetInstance()->SetText("txt_melee", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_melee", true, false);
    GXCharToChar(text, GetString(1368), false);
    FlashManager::GetInstance()->SetText("txt_run", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_run", true, false);
    GXCharToChar(text, GetString(1369), false);
    FlashManager::GetInstance()->SetText("txt_crouch", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_crouch", true, false);
    GXCharToChar(text, GetString(1370), false);
    FlashManager::GetInstance()->SetText("txt_interact", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_interact", true, false);
    GXCharToChar(text, GetString(1371), false);
    FlashManager::GetInstance()->SetText("txt_change_weapon_left", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_change_weapon_left", true, false);
    GXCharToChar(text, GetString(1372), false);
    FlashManager::GetInstance()->SetText("txt_change_weapon_right", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_change_weapon_right", true, false);
    GXCharToChar(text, GetString(1373), false);
    FlashManager::GetInstance()->SetText("txt_move_forward", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_move_forward", true, false);
    GXCharToChar(text, GetString(1374), false);
    FlashManager::GetInstance()->SetText("txt_move_backward", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_move_backward", true, false);
    GXCharToChar(text, GetString(1375), false);
    FlashManager::GetInstance()->SetText("txt_move_left", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_move_left", true, false);
    GXCharToChar(text, GetString(1376), false);
    FlashManager::GetInstance()->SetText("txt_move_right", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_move_right", true, false);
    GXCharToChar(text, GetString(1377), false);
    FlashManager::GetInstance()->SetText("txt_ck_keyboard", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_ck_keyboard", true, false);
    FlashManager::GetInstance()->SetVisible("txt_default", true, false);
    GXCharToChar(text, GetString(1379), false);
    FlashManager::GetInstance()->SetText("txt_ck_hint", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_ck_hint", true, false);

    for (int i = 0; i < KEY_COUNT; ++i)
        UpdateButtonText(i, NULL);

    GetFlashEventManager()->SetHandler(this);
}
}
