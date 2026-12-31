#include "glitch/ps/PSConstants.h"

#include "game/GS_MissionFailed.h"

#include "functions.h"

#include "globals.h"

#include "Menus/ConfrimForActionMenuState.h"

#include "Menus/HudState.h"

#include "game/Application.h"

#include "game/CArmorManager.h"

#include "game/CGameProgress.h"

#include "game/CGameSettings.h"

#include "game/CLevel.h"

#include "game/COnline.h"

#include "game/CStrings.h"

#include "game/EvJoystick.h"

#include "game/EvKeyboard.h"

#include "game/EvMouseMove.h"

#include "game/EvTouchScreenPress.h"

#include "game/FlashButton.h"

#include "game/FlashCharacter.h"

#include "game/FlashEventManager.h"

#include "game/FlashManager.h"

#include "game/GlobalEventManager.h"

#include "game/MpManager.h"

#include "game/MpProfile.h"

#include "game/MyMenuFX.h"

#include "game/TrackingLog.h"

#include "game/VoxSoundManager.h"

#include "game/XPlayerLeaderBoard.h"

#include "game/XPlayerManager.h"

#include "glitch/IDevice.h"

#include "glitch/core/rect.h"

#include "glitch/video/CNullDriver.h"

#include <cmath>

#include <string.h>

extern "C" unsigned int CGMainDisplayID();

extern "C" int CGDisplayHideCursor(unsigned int display);

extern "C" int CGDisplayShowCursor(unsigned int display);

bool g_bFailedMinigame = false;

namespace {
enum
{
    ACTION_NONE = 0,
    ACTION_MAIN_MENU = 1,
    ACTION_RETRY = 2,

    BUTTON_MAIN_MENU = 0x201,
    BUTTON_RETRY = 0x202,

    CONFIRM_MAIN_MENU = 3,

    STR_RETRY = 416,
    STR_MAIN_MENU = 779,
    STR_MISSION_FAILED = 1276,

    TRACK_MISSION_FAILED = 0xA34,
    TRACK_RETRY = 0xA38,

    PAD_START = 0,
    PAD_BACK = 1,
    PAD_UP = 12,
    PAD_DOWN = 13,
    PAD_LEFT = 14,
    PAD_RIGHT = 15,
    PAD_AXIS_X = 20,
    PAD_AXIS_Y = 21,

    KEY_RETURN = 0x0D,
    KEY_ESCAPE = 0x1B,
    KEY_SPACE = 0x20,
    KEY_LEFT = 0x25,
    KEY_UP = 0x26,
    KEY_RIGHT = 0x27,
    KEY_DOWN = 0x28
};
}

namespace {
enum
{
    E_STATE_NORMAL = 0,
    E_STATE_PRESSED = 2,
    E_STATE_RELEASED = 3,
    E_STATE_SELECTED = 8
};
}

namespace {
const float ZOOM_TIME = 4000.0f;
}

static inline const char *GetString(int id)
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    return strings->m_unk_0 + strings->m_unk_4[id];
}

void GS_MissionFailed::Resume()
{
}

void GS_MissionFailed::Render()
{
    if (GetParent(0))
        GetParent(0)->Render();

    glitch::video::CNullDriver *driver = g_device->m_nullDriver;
    driver->beginScene2D();
    glitch::core::rect<int> screen(0, 0, g_ScreenW, g_ScreenH);
    Application::GetInstance()->DrawRectangle(m_unk_1C.getInterpolated(m_unk_20, m_unk_28 / ZOOM_TIME), screen);
    driver->endScene2D();
}

GS_MissionFailed::~GS_MissionFailed()
{
    CGDisplayHideCursor(CGMainDisplayID());
    if (m_flashCharacter) {
        delete m_flashCharacter;
        m_flashCharacter = NULL;
    }
}

GS_MissionFailed::GS_MissionFailed()
    : m_unk_28(ZOOM_TIME)
    , m_unk_30(ACTION_NONE)
    , m_unk_34(false)
    , m_unk_35(false)
    , m_unk_38(0)
{
    m_flashCharacter = new FlashCharacter("txt_fail", false);
    m_unk_20 = glitch::video::SColor(0xC0, 0, 0, 0);
    m_unk_1C = glitch::video::SColor(0, 0, 0, 0);
}

void GS_MissionFailed::Update()
{
    m_unk_14->Update();
    m_unk_18->Update();

    if (m_unk_28 <= 0.0f) {
        m_unk_28 = 0.0f;
    } else {
        m_unk_28 -= static_cast<float>(Application::GetInstance()->m_unk_74);
        float scale = (m_unk_28 - ZOOM_TIME) / -ZOOM_TIME * -3.7f + 5.0f;
        m_flashCharacter->SetScaleAndRotation(scale, scale, 0.0f);
        glitch::core::rect<int> bounds;
        m_flashCharacter->GetBounds(bounds);
        m_flashCharacter->SetPosition(g_ScreenW / 2 - bounds.getWidth() / 2, g_ScreenH / 2 - bounds.getHeight() / 2);
    }

    if (m_unk_2C
        && !strstr(FlashManager::GetInstance()->m_myMenuFX->GetCurrentState()->pad_8, "ConfrimForActionMenuState")) {
        char text[128];
        memset(text, 0, sizeof(text));
        GXCharToChar(text, GetString(STR_MAIN_MENU), false);
        FlashManager::GetInstance()->SetText("txt_mainmenu_HUD", text, false);
        FlashManager::GetInstance()->SetVisible("txt_mainmenu_HUD", true, false);
        GXCharToChar(text, GetString(STR_RETRY), false);
        FlashManager::GetInstance()->SetText("txt_retry_HUD", text, false);
        FlashManager::GetInstance()->SetVisible("txt_retry_HUD", true, false);
    }

    if (m_unk_30 == ACTION_MAIN_MENU) {
        if (m_unk_14->m_unk_4 == E_STATE_PRESSED && !m_unk_14->AnimationPlaying()) {
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            m_unk_14->SetState(E_STATE_RELEASED);
        } else if (m_unk_14->m_unk_4 == E_STATE_NORMAL && !m_unk_14->AnimationPlaying()) {
            MenuFX::State *state = FlashManager::GetInstance()->m_myMenuFX->GetCurrentState();
            if (state && !strstr(state->pad_8, "ConfrimForActionMenuState")) {
                FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
                FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(CONFIRM_MAIN_MENU);
                FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
                m_unk_30 = ACTION_NONE;
                m_unk_35 = false;
                m_unk_34 = false;
                m_unk_38 = BUTTON_MAIN_MENU;
                m_unk_14->SetState(E_STATE_SELECTED);
            }
        }
        m_unk_2C = true;
    } else if (m_unk_30 == ACTION_RETRY) {
        if (m_unk_18->m_unk_4 == E_STATE_PRESSED && !m_unk_18->AnimationPlaying()) {
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            m_unk_18->SetState(E_STATE_RELEASED);
        } else if (m_unk_18->m_unk_4 == E_STATE_NORMAL && !m_unk_18->AnimationPlaying()
            && !VoxSoundManager::GetInstance()->IsPlaying("sfx_menu_confirm")) {
            FlashManager::GetInstance()->SetVisible("mission_failed", false, false);
            m_flashCharacter->SetVisible(false);
            m_unk_14->SetVisible(false);
            m_unk_18->SetVisible(false);
            Application::GetInstance()->m_gxStateStack.PopState();

            // the armor lost in a failed minigame is given back
            CArmorManager *armorManager = CGameProgress::GetInstance()->m_upgradesManager.m_armorManager;
            if (armorManager->IsArmorActive() && g_bFailedMinigame) {
                int type = armorManager->GetActiveArmorType();
                armorManager->SetArmorCount(type, armorManager->GetArmorCount(type) + 1);
                g_bFailedMinigame = false;
            }

            TrackingLog::GetInstance()->AddEntry(TRACK_MISSION_FAILED, CGameProgress::GetInstance()->m_unk_0, -1, -1,
                CGameProgress::GetInstance()->m_trophyManager.GetLevelStatistics()[0],
                MpManager::GetInstance()->MP_GetPlayerLevel(MpManager::GetInstance()->IsOnline()
                        ? XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardXP()
                        : MpProfile::GetInstance()->m_unk_20),
                -1, -1, -1, -1, -1, CGameProgress::GetInstance()->m_trophyManager.GetLevelStatistics()[7], TRACK_RETRY);
            CLevel::GetLevel()->RestartLevel(true);
        }
    }
}

void GS_MissionFailed::onEvent(const IEvent *event, const EventManager *)
{
    MenuFX::State *state = FlashManager::GetInstance()->m_myMenuFX->GetCurrentState();
    if (state && strstr(state->pad_8, "ConfrimForActionMenuState"))
        return;

    if (event->m_unk_4 == EVENT_TOUCH_PRESS) {
        const EvTouchScreenPress *touch = static_cast<const EvTouchScreenPress *>(event);
        if (touch->m_isPressed) {
            if (m_unk_14->IsPointIn(touch->m_x, touch->m_y)) {
                if (!m_unk_35)
                    m_unk_14->SetState(E_STATE_PRESSED);
            } else if (m_unk_18->IsPointIn(touch->m_x, touch->m_y)) {
                if (!m_unk_34)
                    m_unk_18->SetState(E_STATE_PRESSED);
            }
        } else {
            if (m_unk_14->IsPointIn(touch->m_x, touch->m_y)) {
                if (!m_unk_35) {
                    m_unk_14->SetState(E_STATE_RELEASED);
                    m_unk_30 = ACTION_MAIN_MENU;
                    m_unk_35 = true;
                    VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                }
            } else if (m_unk_18->IsPointIn(touch->m_x, touch->m_y)) {
                if (!m_unk_34) {
                    m_unk_18->SetState(E_STATE_RELEASED);
                    m_unk_30 = ACTION_RETRY;
                    m_unk_34 = true;
                    VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                }
            }
        }
    } else if (event->m_unk_4 == EVENT_MOUSE_MOVE) {
        const EvMouseMove *mouse = static_cast<const EvMouseMove *>(event);
        GetDeviceScaleFactor();
        GetDeviceScaleFactor();
        if (m_unk_14->IsPointIn(mouse->m_x, mouse->m_y)) {
            if (m_unk_38 != BUTTON_MAIN_MENU) {
                VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                m_unk_14->SetState(E_STATE_SELECTED);
                m_unk_18->SetState(E_STATE_NORMAL);
            }
            m_unk_38 = BUTTON_MAIN_MENU;
        } else if (m_unk_18->IsPointIn(mouse->m_x, mouse->m_y)) {
            if (m_unk_38 != BUTTON_RETRY) {
                VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                m_unk_18->SetState(E_STATE_SELECTED);
                m_unk_14->SetState(E_STATE_NORMAL);
            }
            m_unk_38 = BUTTON_RETRY;
        }
    } else if (event->m_unk_4 == EVENT_KEYBOARD) {
        const EvKeyboard *key = static_cast<const EvKeyboard *>(event);
        if (key->m_pressed) {
            switch (key->m_keycode) {
            case KEY_LEFT:
            case KEY_RIGHT:
                if (m_unk_38 == BUTTON_MAIN_MENU) {
                    VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                    m_unk_18->SetState(E_STATE_SELECTED);
                    m_unk_14->SetState(E_STATE_NORMAL);
                    m_unk_38 = BUTTON_RETRY;
                } else {
                    VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                    m_unk_14->SetState(E_STATE_SELECTED);
                    m_unk_18->SetState(E_STATE_NORMAL);
                    m_unk_38 = BUTTON_MAIN_MENU;
                }
                break;
            case KEY_RETURN:
            case KEY_SPACE:
                if (m_unk_38 == BUTTON_MAIN_MENU) {
                    if (!m_unk_35) {
                        m_unk_14->SetState(E_STATE_PRESSED);
                        m_unk_30 = ACTION_MAIN_MENU;
                        m_unk_35 = true;
                    }
                } else {
                    if (!m_unk_34) {
                        m_unk_18->SetState(E_STATE_PRESSED);
                        m_unk_30 = ACTION_RETRY;
                        m_unk_34 = true;
                    }
                }
                break;
            }
        }
    } else if (Application::GetInstance()->CanUseGamepad() && event->m_unk_4 == EVENT_JOYSTICK) {
        // the gamepad works like the keyboard
        const EvJoystick *joystick = static_cast<const EvJoystick *>(event);
        int key = 0;
        if (joystick->m_control == PAD_AXIS_X) {
            if (std::fabs(joystick->m_value) == 1.0f)
                key = joystick->m_value > 0.0f ? KEY_RIGHT : KEY_LEFT;
        } else if (joystick->m_control == PAD_AXIS_Y) {
            if (std::fabs(joystick->m_value) == 1.0f)
                key = joystick->m_value > 0.0f ? KEY_DOWN : KEY_UP;
        } else if (joystick->m_value == 1.0f) {
            int button = CGameSettings::GetInstance()->GetBtnIDfromCurrentGamepad(joystick->m_control);
            if (button == PAD_START)
                key = KEY_RETURN;
            else if (button == PAD_BACK)
                key = KEY_ESCAPE;
            else if (button == PAD_LEFT)
                key = KEY_LEFT;
            else if (button == PAD_RIGHT)
                key = KEY_RIGHT;
            else if (button == PAD_UP)
                key = KEY_UP;
            else if (button == PAD_DOWN)
                key = KEY_DOWN;
        }

        EvKeyboard pressed(key, true);
        EvKeyboard released(key, false);
        GlobalEventManager::GetInstance()->raiseSync(pressed);
        GlobalEventManager::GetInstance()->raiseSync(released);
    }
}

void GS_MissionFailed::Release()
{
    GlobalEventManager::GetInstance()->detach(EVENT_TOUCH_MOVE, this);
    GlobalEventManager::GetInstance()->detach(EVENT_TOUCH_PRESS, this);
    GlobalEventManager::GetInstance()->detach(EVENT_MOUSE_MOVE, this);
    GlobalEventManager::GetInstance()->detach(EVENT_KEYBOARD, this);
    GlobalEventManager::GetInstance()->detach(EVENT_JOYSTICK, this);

    Application::GetInstance()->m_unk_AE = false;
    Application::GetInstance()->m_unk_99 = true;

    if (m_unk_14) {
        delete m_unk_14;
        m_unk_14 = NULL;
    }
    if (m_unk_18) {
        delete m_unk_18;
        m_unk_18 = NULL;
    }
}

int GS_MissionFailed::Create()
{
    CGDisplayShowCursor(CGMainDisplayID());
    CLevel::GetLevel()->StopPostEffect(false, -1);
    FlashManager::GetInstance()->GetEvManager()->SetMenuBehavior(FlashEventManager::MENU_BEHAVIOR_1);
    m_unk_2C = false;

    if (CLevel::GetLevel()->m_unk_6C != "us_level_004.lvc")
        VoxSoundManager::GetInstance()->Play("m_mission_failed", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);

    m_unk_28 = ZOOM_TIME;
    m_unk_30 = ACTION_NONE;
    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->HideAll();
    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->HideTextHint();

    m_unk_14 = new FlashButton("btn_mainmenu_HUD", BUTTON_MAIN_MENU, "txt_mainmenu_HUD", STR_MAIN_MENU, false, false);
    m_unk_18 = new FlashButton("btn_retry_HUD", BUTTON_RETRY, "txt_retry_HUD", STR_RETRY, false, false);
    m_unk_18->FillCache();
    m_unk_14->SetVisible(true);
    m_unk_18->SetVisible(true);

    FlashManager::GetInstance()->SetVisible("mission_failed", true, false);
    FlashManager::GetInstance()->GotoFrame("mission_failed", 1, true);

    char text[128];
    memset(text, 0, sizeof(text));
    GXCharToChar(text, GetString(STR_MISSION_FAILED), false);
    m_flashCharacter->SetText(text, false);
    m_flashCharacter->SetVisible(true);

    GlobalEventManager::GetInstance()->attach(EVENT_TOUCH_PRESS, this);
    GlobalEventManager::GetInstance()->attach(EVENT_TOUCH_MOVE, this);
    GlobalEventManager::GetInstance()->attach(EVENT_MOUSE_MOVE, this);
    GlobalEventManager::GetInstance()->attach(EVENT_KEYBOARD, this);
    GlobalEventManager::GetInstance()->attach(EVENT_JOYSTICK, this);

    m_unk_38 = BUTTON_RETRY;
    m_unk_18->SetState(E_STATE_SELECTED);
    FlashManager::GetInstance()->SetButtonVisible(2, false);
    FlashManager::GetInstance()->SetVisible("txt_mainmenu_HUD", true, false);
    FlashManager::GetInstance()->SetVisible("txt_retry_HUD", true, false);
    m_unk_34 = false;
    m_unk_35 = false;

    if (FlashManager::GetInstance()->GetHud()) {
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->m_unk_AE0.SetVisible(false);
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->m_unk_B08.SetVisible(false);
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->m_unk_B30.SetVisible(false);
    }

    Application::GetInstance()->m_unk_AE = true;
    Application::GetInstance()->m_unk_99 = false;
    return 1;
}

// place unknown

bool GS_MissionFailed::isKindOf(int kind)
{
    return kind == 0x23;
}
