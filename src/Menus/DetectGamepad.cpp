#include "glitch/ps/PSConstants.h"

#include "Menus/DetectGamepad.h"

#include "game/Application.h"

#include "game/CGameSettings.h"

#include "game/CStrings.h"

#include "game/EvJoystick.h"

#include "game/FlashButton.h"

#include "game/FlashEventManager.h"

#include "game/FlashManager.h"

#include "game/GlobalEventManager.h"

#include "game/IEvent.h"

#include "game/MenuWidget.h"

#include "game/VoxSoundManager.h"

#include "glitch/core/vector3d.h"

#include <cmath>

void GXCharToChar(char *, const char *, bool);

enum
{
    MENU_IN_GAME = 33,

    EVENT_PRESS = 0,
    EVENT_CLICK = 2,
    BUTTON_IGM_BACK = 20,
    BUTTON_BACK = 260,

    // the steps of the detection: first the buttons, then the axes of the right stick
    BUTTON_COUNT = 12,
    STEP_AXIS_X = 12,
    AXIS_X = 0,
    AXIS_Y = 1,
    STEP_FINISHED = 14,

    CONTROL_AXIS = 25,
    AXIS_NONE = -1,

    STRING_MOVE_RIGHT = 1403,
    STRING_MOVE_LEFT = 1404
};

int g_BtnsSequence[BUTTON_COUNT] = { 9, 8, 3, 0, 1, 2, 4, 5, 6, 7, 10, 11 };

const char *g_buttonsNames[BUTTON_COUNT] = {
    "Button_4",
    "Button_3",
    "Button_2",
    "Button_1",
    "Trigger_L2",
    "Trigger_R2",
    "Trigger_L1",
    "Trigger_R1",
    "Button_select",
    "Button_start",
    "Stick_left",
    "Stick_right",
};

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

namespace Menus {
int g_axisDetected = AXIS_NONE;
}

namespace Menus {
int g_axisMove = 0;
}

namespace Menus {
bool DetectGamepad::Notify(const MenuWidget *, int)
{
    return false;
}
}

namespace Menus {
DetectGamepad::~DetectGamepad()
{
}
}

namespace Menus {
DetectGamepad::DetectGamepad(int stateId)
    : MenuState("DetectGamepad")
    , m_unk_C8(stateId)
{
    m_unk_90.push_back(m_unk_C8);

    if (m_unk_C8 == MENU_IN_GAME) {
        m_flashButton = new FlashButton("btn_igmback", BUTTON_IGM_BACK, "txt_back", 0x2fc, false, false);
    } else {
        m_flashButton = new FlashButton("btn_back", BUTTON_BACK, "txt_back", 0x54, false, false);
    }
    m_unk_5C.push_back(m_flashButton);
}
}

namespace Menus {
void DetectGamepad::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->m_unk_284 = false;

    if (m_unk_C8 == MENU_IN_GAME)
        FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);

    EvJoystick::s_sendOnlyAxis = 0;
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);

    GlobalEventManager::GetInstance()->detach(EVENT_JOYSTICK, this);
}
}

namespace Menus {
void DetectGamepad::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_PRESS)
        return;

    switch (event.m_unk_20) {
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
}

namespace Menus {
void DetectGamepad::onEvent(const IEvent *event, const EventManager *)
{
    if (event->m_unk_4 != EVENT_JOYSTICK)
        return;

    const EvJoystick *joystick = static_cast<const EvJoystick *>(event);
    int axis = m_unk_D4 - STEP_AXIS_X;
    if (axis == AXIS_X || axis == AXIS_Y) {
        if (joystick->m_control == CONTROL_AXIS && std::fabs(joystick->m_value) == 1.0f) {
            if (g_axisDetected == AXIS_NONE) {
                g_axisDetected = EvJoystick::s_currentAxis;
                g_axisMove = static_cast<int>(joystick->m_value);
            } else if (g_axisDetected != EvJoystick::s_currentAxis) {
                g_axisDetected = AXIS_NONE;
                g_axisMove = 0;
            } else if (joystick->m_value != g_axisMove) {
                if (axis == AXIS_X) {
                    FlashManager::GetInstance()->SetVisible("Stick_anim_left", false, false);
                    FlashManager::GetInstance()->SetVisible("Stick_anim_right", true, false);
                    char text[1024];
                    CStrings *strings = Application::GetInstance()->m_unk_44;
                    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[STRING_MOVE_RIGHT], false);
                    FlashManager::GetInstance()->SetText("Gamepad_text", text, false);
                    FlashManager::GetInstance()->SetVisible("Gamepad_text", true, false);
                }
                CGameSettings::GetInstance()->SetGamepadAxis(m_unk_D0, axis, g_axisDetected);
                g_axisDetected = AXIS_NONE;
                g_axisMove = 0;
                ++m_unk_D4;
                VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            }
        }
    } else if (m_unk_D4 < BUTTON_COUNT && joystick->m_value == 1.0f) {
        CGameSettings::GetInstance()->SetGamepadButton(m_unk_D0, g_BtnsSequence[m_unk_D4], joystick->m_control);
        FlashManager::GetInstance()->SetVisible(g_buttonsNames[g_BtnsSequence[m_unk_D4]], false, false);
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ++m_unk_D4;
        if (m_unk_D4 < BUTTON_COUNT) {
            FlashManager::GetInstance()->SetVisible(g_buttonsNames[g_BtnsSequence[m_unk_D4]], true, false);
        } else {
            FlashManager::GetInstance()->SetVisible("Stick_anim_left", true, false);
            char text[1024];
            CStrings *strings = Application::GetInstance()->m_unk_44;
            GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[STRING_MOVE_LEFT], false);
            FlashManager::GetInstance()->SetText("Gamepad_text", text, false);
            FlashManager::GetInstance()->SetVisible("Gamepad_text", true, false);
            EvJoystick::s_sendOnlyAxis = true;
        }
    }
}
}

namespace Menus {
void DetectGamepad::GotFocus()
{
    MenuState::GotFocus();
    FlashManager::GetInstance()->m_unk_284 = true;

    if (m_unk_C8 == MENU_IN_GAME) {
        FlashManager::GetInstance()->SetVisible("widgetIGM", true, false);
        FlashManager::GetInstance()->SetVisible("Gamepad_menu_BG", true, false);
    }

    char text[1024];
    CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0x153c / 4], false);
    FlashManager::GetInstance()->SetText("txt_title_detect", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_title_detect", true, false);

    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0x15e8 / 4], false);
    FlashManager::GetInstance()->SetText("Gamepad_text", text, false);
    FlashManager::GetInstance()->SetVisible("Gamepad_text", true, false);

    m_unk_D0 = CGameSettings::GetInstance()->FindGamepadMapSlot(Application::GetInstance()->m_unk_B0);
    if (m_unk_D0 == -1) {
        m_unk_D0 = CGameSettings::GetInstance()->FindGamepadMapFreeSlot();
        if (m_unk_D0 == -1) {
            m_unk_D0 = 0;
            CGameSettings::GetInstance()->EraseGamepadMappingSlot(0);
        }
    }

    for (int i = 0; i < BUTTON_COUNT; ++i)
        FlashManager::GetInstance()->SetVisible(g_buttonsNames[i], false, false);
    FlashManager::GetInstance()->SetVisible("Stick_anim_right", false, false);
    FlashManager::GetInstance()->SetVisible("Stick_anim_left", false, false);
    m_unk_D4 = 0;
    FlashManager::GetInstance()->SetVisible(g_buttonsNames[g_BtnsSequence[0]], true, false);

    GetFlashEventManager()->SetHandler(this);
    GlobalEventManager::GetInstance()->attach(EVENT_JOYSTICK, this);
}
}

namespace Menus {
void DetectGamepad::Update()
{
    MenuState::Update();
    if (m_unk_D4 != STEP_FINISHED)
        return;

    CGameSettings::GetInstance()->SetGamepadButton(m_unk_D0, 12, 12);
    CGameSettings::GetInstance()->SetGamepadButton(m_unk_D0, 13, 13);
    CGameSettings::GetInstance()->SetGamepadButton(m_unk_D0, 15, 15);
    CGameSettings::GetInstance()->SetGamepadButton(m_unk_D0, 14, 14);

    bool complete = true;
    for (int i = 0; i < 16; ++i) {
        if (CGameSettings::GetInstance()->GetGamepadButton(m_unk_D0, i) == -1) {
            complete = false;
            break;
        }
    }

    if (complete) {
        CGameSettings::GetInstance()->SetGamepadId(m_unk_D0, Application::GetInstance()->m_unk_B0);
        CGameSettings::GetInstance()->m_unk_78 = m_unk_D0;
        CGameSettings::GetInstance()->Save();
        VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        EvJoystick::s_sendOnlyAxis = false;
    }
}
}
