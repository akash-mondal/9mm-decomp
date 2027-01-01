// The player's controls: keyboard, gamepad, touch and the values they produce for PlayerComponent
#include "game/CPlayerControl.h"

#include "functions.h"
#include "globals.h"
#include "game/Application.h"
#include "game/CBulletTime.h"
#include "game/CComponentPlayerControl.h"
#include "game/CComponentWeapon.h"
#include "game/CGameCamera.h"
#include "game/CGameObject.h"
#include "game/CGameObjectManager.h"
#include "game/CGameSettings.h"
#include "game/CGesture.h"
#include "game/CLevel.h"
#include "game/CMinigameControls.h"
#include "game/CWeaponComponent.h"
#include "game/CWeaponManager.h"
#include "game/EvAcceleration.h"
#include "game/EvJoystick.h"
#include "game/EvKeyboard.h"
#include "game/EvMouseButton.h"
#include "game/EvMouseMove.h"
#include "game/EvMouseWheel.h"
#include "game/EvSlowMotion.h"
#include "game/EvStickMove.h"
#include "game/EvTouchScreenPress.h"
#include "game/EventManager.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GlobalEventManager.h"
#include "game/MinigameArea.h"
#include "game/MpManager.h"
#include "game/PickupManager.h"
#include "game/PlayerComponent.h"
#include "game/QuickTapMinigame.h"
#include "game/VoxSoundManager.h"
#include "game/WeaponSwitcher.h"
#include "game/gxGameState.h"
#include "Menus/HudState.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#define PLAYER_CONTROL_PATH "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Player/PlayerControl.cpp"

enum { KEY_ENTER = 3, KEY_RETURN = 13, KEY_ESCAPE = 27, KEY_LEFT = 37, KEY_UP = 38, KEY_RIGHT = 39, KEY_DOWN = 40 };

enum { AXIS_LEFT_X = 20, AXIS_LEFT_Y = 21, AXIS_RIGHT_X = 22, AXIS_RIGHT_Y = 23 };

enum { GAME_STATE_LEVEL = 1, GAME_STATE_INGAME_MENU = 2, GAME_STATE_LOADING = 7, GAME_STATE_INTRO = 35 };

// events that only this class receives
enum {
    EVENT_TILT_MOVE = 7,
    EVENT_TILT_LOOK = 8,
    EVENT_LOOK_STICK = 9,
    EVENT_LOOK_STICK_RELEASED = 10,
    EVENT_LOOK_DRAG = 12,
    EVENT_CROUCH_BUTTON = 15,
    EVENT_RESET_CONTROLS = 17,
    EVENT_FIRE_PRESSED = 23,
    EVENT_FIRE_RELEASED = 24,
    EVENT_FIRE_AT_TARGET = 25,
    EVENT_FIRE_AT_TARGET_ENDED = 26
};

enum { MOUSE_BUTTON_LEFT = 0, MOUSE_BUTTON_RIGHT = 2 };

struct EvFireAtTarget : IEvent {
    virtual int GetSize() const;

    CGameObject *m_target;
    CGameObject *m_targetPart;
};

// the keys in the order of EPlayerControl, as the settings store them
struct KeyBindings {
    int m_keys[CONTROL_COUNT];
};

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define SIGN(x) ((x) < 0 ? -1 : 1)
#define MIN(a, b) ((a) > (b) ? (b) : (a))
#define CLAMP(x, low, high) ((x) < (low) ? (low) : (high) < (x) ? (high) : (x))

static const int COMPONENT_PLAYER = 33;
static const int WEAPON_TYPE_MELEE = 5;
static const int MINIGAME_CRANE = 2;
static const int MINIGAME_AREA = 6;
static const int PLAYER_COMMON_ANIM = 7;
static const int PLAYER_MINIGAME = 3;
static const int PLAYER_ROLL = 4;
static const int PLAYER_DEAD = 10;
static const float MOVE_SPEED = 50.0f;
static const float GAMEPAD_LOOK_SPEED = 800.0f;

// does nothing in the release build
inline void FLASH_DBG(int, char *, ...)
{
}

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

static inline CGesture *GetGesture()
{
    if (!CGesture::Singleton[0])
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 15, "../../src/Game/Gameplay/Gestures.h");
    return CGesture::Singleton[0];
}

static inline bool IsActive(const QuickTapMinigame *minigame)
{
    return minigame->m_unk_10 > 0;
}

// the button of the current gamepad for a control
static inline int GetGamepadButton(const CGameSettings *settings, int control)
{
    return settings->m_unk_130[settings->m_unk_78][control];
}

static inline bool IsBound(int binding, int code)
{
    return code == binding;
}

static inline bool IsMelee(const CWeaponComponent *weapon)
{
    return weapon->m_componentWeapon->m_unk_4 == WEAPON_TYPE_MELEE;
}

void CPlayerControl::HandleKeyboardInput(const EvKeyboard *event)
{
    if (FlashManager::GetInstance()->GetCurrentMenuName() == "InGameMenuState")
        return;

    const bool commonAnim = CLevel::GetLevel()->GetPlayerComponent()->m_unk_180 == PLAYER_COMMON_ANIM;
    const bool canMove = Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LEVEL) &&
                         FlashManager::GetInstance()->GetCurrentMenuName() == "Hud" &&
                         CLevel::GetLevel()->GetPlayerComponent()->m_unk_180 != PLAYER_DEAD;

    if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LEVEL) &&
        (!CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic() ||
         (CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic() && CMinigameControls::GetInstance()->started()))) {
        if (IsBound(CGameSettings::GetInstance()->m_unk_520, event->m_keycode) || event->m_keycode == KEY_LEFT) {
            if (commonAnim)
                return;

            if (event->m_pressed) {
                if (canMove && m_controlEnabled[CONTROL_LEFT])
                    m_unk_14 = -MOVE_SPEED;
                if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE) {
                    m_unk_18 = 0.0f;
                    CMinigameControls::GetInstance()->moveCrane(m_unk_14, m_unk_18);
                }
                if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_10 == "line" &&
                    std::string(CMinigameControls::GetInstance()->m_unk_18) == "left") {
                    --CMinigameControls::GetInstance()->m_unk_20;
                    GetGesture()->Reset();
                    static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA))->HideAll();
                }
                if (IsActive(QuickTapMinigame::GetInstance()))
                    QuickTapMinigame::GetInstance()->IncreaseButtonCountdown(1);
            } else {
                if (m_unk_14 < 0.0f)
                    m_unk_14 = 0.0f;
                if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                    CMinigameControls::GetInstance()->stopCrane();
            }
        } else if (IsBound(CGameSettings::GetInstance()->m_unk_524, event->m_keycode) || event->m_keycode == KEY_RIGHT) {
            if (commonAnim)
                return;

            if (event->m_pressed) {
                if (canMove && m_controlEnabled[CONTROL_RIGHT])
                    m_unk_14 = MOVE_SPEED;
                if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE) {
                    m_unk_18 = 0.0f;
                    CMinigameControls::GetInstance()->moveCrane(m_unk_14, m_unk_18);
                }
                if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_10 == "line" &&
                    std::string(CMinigameControls::GetInstance()->m_unk_18) == "right") {
                    --CMinigameControls::GetInstance()->m_unk_20;
                    GetGesture()->Reset();
                    static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA))->HideAll();
                }
                if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_10 == "circle") {
                    --CMinigameControls::GetInstance()->m_unk_20;
                    GetGesture()->Reset();
                    if (CMinigameControls::GetInstance()->completed())
                        static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA))->HideAll();
                }
                if (IsActive(QuickTapMinigame::GetInstance()))
                    QuickTapMinigame::GetInstance()->IncreaseButtonCountdown(2);
            } else {
                if (m_unk_14 > 0.0f)
                    m_unk_14 = 0.0f;
                if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                    CMinigameControls::GetInstance()->stopCrane();
            }
        } else if (IsBound(CGameSettings::GetInstance()->m_unk_518, event->m_keycode) || event->m_keycode == KEY_UP) {
            if (commonAnim)
                return;

            if (event->m_pressed) {
                if (canMove && m_controlEnabled[CONTROL_FORWARD])
                    m_unk_18 = MOVE_SPEED;
                if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE) {
                    m_unk_14 = 0.0f;
                    CMinigameControls::GetInstance()->moveCrane(m_unk_14, -m_unk_18);
                }
                if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_10 == "line" &&
                    std::string(CMinigameControls::GetInstance()->m_unk_18) == "up") {
                    --CMinigameControls::GetInstance()->m_unk_20;
                    GetGesture()->Reset();
                    static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA))->HideAll();
                }
                m_unk_1C = true;
            } else {
                if (m_unk_18 > 0.0f) {
                    m_unk_18 = 0.0f;
                    m_unk_1C = false;
                }
                if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                    CMinigameControls::GetInstance()->stopCrane();
            }
        } else if (IsBound(CGameSettings::GetInstance()->m_unk_51C, event->m_keycode) || event->m_keycode == KEY_DOWN) {
            if (commonAnim)
                return;

            if (event->m_pressed) {
                if (canMove && m_controlEnabled[CONTROL_BACKWARD])
                    m_unk_18 = -MOVE_SPEED;
                if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE) {
                    m_unk_14 = 0.0f;
                    CMinigameControls::GetInstance()->moveCrane(m_unk_14, -m_unk_18);
                }
                if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_10 == "line" &&
                    std::string(CMinigameControls::GetInstance()->m_unk_18) == "down") {
                    --CMinigameControls::GetInstance()->m_unk_20;
                    GetGesture()->Reset();
                    static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA))->HideAll();
                }
            } else {
                if (m_unk_18 < 0.0f)
                    m_unk_18 = 0.0f;
                if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                    CMinigameControls::GetInstance()->stopCrane();
            }
        } else if (canMove) {
            const bool pressed = event->m_pressed;
            PlayerComponent *player = static_cast<PlayerComponent *>(m_unk_4->GetComponent(COMPONENT_PLAYER));
            if (IsBound(CGameSettings::GetInstance()->m_unk_4F0, event->m_keycode) && m_controlEnabled[CONTROL_FIRE]) {
                if (pressed) {
                    m_unk_114 = 0;
                    m_unk_29 = true;
                    m_unk_2A = true;
                    m_unk_28 = true;
                } else {
                    m_unk_29 = false;
                    m_unk_2A = true;
                }
            } else if (IsBound(CGameSettings::GetInstance()->m_unk_4F4, event->m_keycode) && m_controlEnabled[CONTROL_RELOAD]) {
                if (pressed)
                    CLevel::GetLevel()->m_weaponManager->RequestReloadWeapon();
            } else if (IsBound(CGameSettings::GetInstance()->m_unk_4F8, event->m_keycode) && m_controlEnabled[CONTROL_AIM]) {
                if (pressed) {
                    if (CLevel::GetLevel()->m_weaponManager->CurrentWeaponIsSniper() && !player->IsSprinting()) {
                        if (CLevel::GetLevel()->m_unk_71)
                            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SniperZoomOut();
                        else
                            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SniperZoomIn();
                    } else if (CLevel::GetLevel()->GetPlayerComponent()->IsAimingRequested()) {
                        CLevel::GetLevel()->GetPlayerComponent()->ResetAiming();
                    } else {
                        CLevel::GetLevel()->GetPlayerComponent()->RequestAiming(3000);
                    }
                }
            } else if (IsBound(CGameSettings::GetInstance()->m_unk_4FC, event->m_keycode) && m_controlEnabled[CONTROL_ROLL] && player->m_unk_180 != PLAYER_MINIGAME) {
                if (pressed) {
                    if ((m_unk_14 != 0.0f || m_unk_18 != 0.0f) && !(player->WasSprinting() && MpManager::GetInstance()->IsMultiplayerGame()) &&
                        !IsMelee(static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent()))) {
                        if (!CBulletTime::GetInstance()->IsActive() || player->m_unk_180 == PLAYER_ROLL)
                            m_unk_2C = true;
                        m_unk_2D = true;
                        m_unk_30 = glitch::core::vector2d<int>(static_cast<int>(m_unk_14), static_cast<int>(-m_unk_18));
                    } else if (!IsMelee(static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent()))) {
                        if (player->WasSprinting() && MpManager::GetInstance()->IsMultiplayerGame()) {
                            m_unk_14 = 0.0f;
                            m_unk_18 = 0.0f;
                        }
                        m_unk_2C = true;
                    }
                } else if (CGameSettings::GetInstance()->m_unk_6D) {
                    if (m_unk_14 != 0.0f || m_unk_18 != 0.0f) {
                        if (!CBulletTime::GetInstance()->IsActive() ||
                            (player->m_unk_180 == PLAYER_ROLL && !IsMelee(static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent()))))
                            m_unk_2C = true;
                        m_unk_2D = true;
                        m_unk_30 = glitch::core::vector2d<int>(static_cast<int>(m_unk_14), static_cast<int>(-m_unk_18));
                    } else if (!IsMelee(static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent()))) {
                        m_unk_2C = true;
                    }
                }
            } else if (IsBound(CGameSettings::GetInstance()->m_unk_500, event->m_keycode) && m_controlEnabled[CONTROL_MELEE]) {
                if (pressed)
                    CLevel::GetLevel()->GetPlayerComponent()->MeleeAttack();
            } else if ((IsBound(CGameSettings::GetInstance()->m_unk_504, event->m_keycode) && m_controlEnabled[CONTROL_SPRINT]) || player->IsSprinting()) {
                if (!CLevel::GetLevel()->m_unk_71) {
                    m_unk_18 = MOVE_SPEED;
                    if (pressed && player->m_unk_180 != PLAYER_ROLL && !CBulletTime::GetInstance()->IsActive()) {
                        player->SetSprinting(true, false);
                    } else {
                        player->SetSprinting(false, false);
                        if (m_unk_18 > 0.0f && !m_unk_1C)
                            m_unk_18 = 0.0f;
                    }
                }
            } else if (IsBound(CGameSettings::GetInstance()->m_unk_508, event->m_keycode) && m_controlEnabled[CONTROL_CROUCH]) {
                if (pressed || (CGameSettings::GetInstance()->m_unk_6C && static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->IsCrouching()))
                    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ToggleCrouching();
            } else if (IsBound(CGameSettings::GetInstance()->m_unk_50C, event->m_keycode) && m_controlEnabled[CONTROL_INTERACT]) {
                if (pressed) {
                    CLevel::GetLevel()->m_pickupManager.PickUpLastClosestWeapon();
                    m_unk_F1 = true;
                    if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                        CMinigameControls::GetInstance()->LowerCrane();
                } else {
                    m_unk_F1 = false;
                }
            } else if (IsBound(CGameSettings::GetInstance()->m_unk_510, event->m_keycode) && m_controlEnabled[CONTROL_PREVIOUS_WEAPON]) {
                if (pressed)
                    static_cast<WeaponSwitcher *>(static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())->SwitchToPreviousWeapon();
            } else if (IsBound(CGameSettings::GetInstance()->m_unk_514, event->m_keycode) && m_controlEnabled[CONTROL_NEXT_WEAPON]) {
                if (pressed)
                    static_cast<WeaponSwitcher *>(static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())->SwitchToNextWeapon();
            } else if (IsBound(CGameSettings::GetInstance()->m_unk_528, event->m_keycode) && m_controlEnabled[CONTROL_MENU]) {
                if (pressed) {
                    if (FlashManager::GetInstance()->GetCurrentMenuName() != "MainMenu" &&
                        FlashManager::GetInstance()->GetCurrentMenuName() != "MainMenuFirstTime" &&
                        !(FlashManager::GetInstance()->GetCurrentMenuName() == "MainMenuFlashScreen" ||
                          Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LOADING) ||
                          Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_INTRO))) {
                        if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LEVEL) &&
                            FlashManager::GetInstance()->GetCurrentMenuName() == "Hud") {
                            if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                                CMinigameControls::GetInstance()->moveCrane(0.0f, 0.0f);
                            CLevel::GetLevel()->OpenIngameMenu();
                        }
                    }
                }
            }
        }
    } else if (event->m_pressed) {
        if (event->m_keycode == KEY_ENTER || event->m_keycode == KEY_RETURN) {
            if (CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic() &&
                !Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_INGAME_MENU) && CLevel::GetLevel()->m_unk_18C) {
                CLevel::GetLevel()->SkipCinematic();
                VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            }
        } else if (event->m_keycode == KEY_ESCAPE) {
            if (FlashManager::GetInstance()->GetCurrentMenuName() != "MainMenu" &&
                FlashManager::GetInstance()->GetCurrentMenuName() != "MainMenuFirstTime" &&
                !(FlashManager::GetInstance()->GetCurrentMenuName() == "MainMenuFlashScreen" ||
                  Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LOADING) ||
                  Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_INTRO))) {
                if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LEVEL) &&
                    FlashManager::GetInstance()->GetCurrentMenuName() == "Hud") {
                    if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                        CMinigameControls::GetInstance()->moveCrane(0.0f, 0.0f);
                    CLevel::GetLevel()->OpenIngameMenu();
                }
            }
        }
    }
}

static inline bool IsControl(const EvJoystick *event, int control)
{
    return event->m_control == control;
}

void CPlayerControl::HandleGamepadEvent(const EvJoystick *event)
{
    if (FlashManager::GetInstance()->GetCurrentMenuName() == "InGameMenuState")
        return;

    const bool commonAnim = CLevel::GetLevel()->GetPlayerComponent()->m_unk_180 == PLAYER_COMMON_ANIM;
    const bool canMove = Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LEVEL) &&
                         FlashManager::GetInstance()->GetCurrentMenuName() == "Hud" &&
                         CLevel::GetLevel()->GetPlayerComponent()->m_unk_180 != PLAYER_DEAD;

    if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LEVEL) &&
        (!CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic() ||
         (CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic() && CMinigameControls::GetInstance()->started()))) {
        if (IsControl(event, AXIS_LEFT_X)) {
            if (commonAnim)
                return;
            if (canMove && m_controlEnabled[CONTROL_LEFT] && m_controlEnabled[CONTROL_RIGHT])
                m_unk_14 = MOVE_SPEED * event->m_value;
            if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                CMinigameControls::GetInstance()->moveCrane(m_unk_14, m_unk_18);
            if (event->m_value > 0.0f) {
                if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_10 == "line" &&
                    std::string(CMinigameControls::GetInstance()->m_unk_18) == "right") {
                    --CMinigameControls::GetInstance()->m_unk_20;
                    GetGesture()->Reset();
                    static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA))->HideAll();
                }
                if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_10 == "circle") {
                    --CMinigameControls::GetInstance()->m_unk_20;
                    GetGesture()->Reset();
                    if (CMinigameControls::GetInstance()->completed())
                        static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA))->HideAll();
                }
                if (IsActive(QuickTapMinigame::GetInstance()))
                    QuickTapMinigame::GetInstance()->IncreaseButtonCountdown(2);
            } else if (event->m_value < 0.0f) {
                if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_10 == "line" &&
                    std::string(CMinigameControls::GetInstance()->m_unk_18) == "left") {
                    --CMinigameControls::GetInstance()->m_unk_20;
                    GetGesture()->Reset();
                    static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA))->HideAll();
                }
                if (IsActive(QuickTapMinigame::GetInstance()))
                    QuickTapMinigame::GetInstance()->IncreaseButtonCountdown(1);
            } else {
                m_unk_14 = 0.0f;
                if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                    CMinigameControls::GetInstance()->stopCrane();
            }
        } else if (IsControl(event, AXIS_LEFT_Y)) {
            if (commonAnim)
                return;
            if (canMove && m_controlEnabled[CONTROL_FORWARD] && m_controlEnabled[CONTROL_BACKWARD])
                m_unk_18 = -MOVE_SPEED * event->m_value;
            if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                CMinigameControls::GetInstance()->moveCrane(m_unk_14, -m_unk_18);
            if (event->m_value < 0.0f) {
                if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_10 == "line" &&
                    std::string(CMinigameControls::GetInstance()->m_unk_18) == "up") {
                    --CMinigameControls::GetInstance()->m_unk_20;
                    GetGesture()->Reset();
                    static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA))->HideAll();
                }
            } else if (event->m_value > 0.0f) {
                if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_10 == "line" &&
                    std::string(CMinigameControls::GetInstance()->m_unk_18) == "down") {
                    --CMinigameControls::GetInstance()->m_unk_20;
                    GetGesture()->Reset();
                    static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA))->HideAll();
                }
            } else {
                m_unk_18 = 0.0f;
                if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                    CMinigameControls::GetInstance()->stopCrane();
            }
        } else if (IsControl(event, AXIS_RIGHT_X)) {
            if (canMove)
                m_unk_148 = static_cast<int>(GAMEPAD_LOOK_SPEED * event->m_value);
        } else if (IsControl(event, AXIS_RIGHT_Y)) {
            if (canMove)
                m_unk_14C = static_cast<int>(GAMEPAD_LOOK_SPEED * event->m_value);
        } else if (canMove) {
            const bool pressed = event->m_value == 1.0f;
            PlayerComponent *player = static_cast<PlayerComponent *>(m_unk_4->GetComponent(COMPONENT_PLAYER));
            if (IsBound(GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_52C), event->m_control) && m_controlEnabled[CONTROL_FIRE]) {
                if (pressed) {
                    m_unk_114 = 0;
                    m_unk_29 = true;
                    m_unk_2A = true;
                    m_unk_28 = true;
                } else {
                    m_unk_29 = false;
                    m_unk_2A = true;
                }
            } else if (IsBound(GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_530), event->m_control) && m_controlEnabled[CONTROL_RELOAD]) {
                if (pressed)
                    CLevel::GetLevel()->m_weaponManager->RequestReloadWeapon();
            } else if (IsBound(GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_534), event->m_control) && m_controlEnabled[CONTROL_AIM]) {
                if (pressed) {
                    if (CLevel::GetLevel()->m_weaponManager->CurrentWeaponIsSniper() && !player->IsSprinting()) {
                        if (CLevel::GetLevel()->m_unk_71)
                            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SniperZoomOut();
                        else
                            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SniperZoomIn();
                    } else if (CLevel::GetLevel()->GetPlayerComponent()->IsAimingRequested()) {
                        CLevel::GetLevel()->GetPlayerComponent()->ResetAiming();
                    } else {
                        CLevel::GetLevel()->GetPlayerComponent()->RequestAiming(3000);
                    }
                }
            } else if (IsBound(GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_538), event->m_control) && m_controlEnabled[CONTROL_ROLL]) {
                if (pressed) {
                    if ((m_unk_14 != 0.0f || m_unk_18 != 0.0f) && !(player->WasSprinting() && MpManager::GetInstance()->IsMultiplayerGame()) &&
                        !IsMelee(static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent()))) {
                        if (!CBulletTime::GetInstance()->IsActive() || player->m_unk_180 == PLAYER_ROLL)
                            m_unk_2C = true;
                        m_unk_2D = true;
                        m_unk_30 = glitch::core::vector2d<int>(static_cast<int>(m_unk_14), static_cast<int>(-m_unk_18));
                    } else if (!IsMelee(static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent()))) {
                        if (player->WasSprinting() && MpManager::GetInstance()->IsMultiplayerGame()) {
                            m_unk_14 = 0.0f;
                            m_unk_18 = 0.0f;
                        }
                        m_unk_2C = true;
                    }
                } else if (CGameSettings::GetInstance()->m_unk_6D) {
                    if (m_unk_14 != 0.0f || m_unk_18 != 0.0f) {
                        if (!CBulletTime::GetInstance()->IsActive() ||
                            (player->m_unk_180 == PLAYER_ROLL && !IsMelee(static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent()))))
                            m_unk_2C = true;
                        m_unk_2D = true;
                        m_unk_30 = glitch::core::vector2d<int>(static_cast<int>(m_unk_14), static_cast<int>(-m_unk_18));
                    } else if (!IsMelee(static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent()))) {
                        m_unk_2C = true;
                    }
                }
            } else if (IsBound(GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_53C), event->m_control) && m_controlEnabled[CONTROL_MELEE]) {
                if (pressed)
                    CLevel::GetLevel()->GetPlayerComponent()->MeleeAttack();
            } else if (IsBound(GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_540), event->m_control) && m_controlEnabled[CONTROL_SPRINT]) {
                if (!CLevel::GetLevel()->m_unk_71) {
                    if (pressed)
                        player->SetSprinting(true, false);
                    else
                        player->SetSprinting(false, false);
                }
            } else if (IsBound(GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_544), event->m_control) && m_controlEnabled[CONTROL_CROUCH]) {
                if (pressed || CGameSettings::GetInstance()->m_unk_6C)
                    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ToggleCrouching();
            } else if (IsBound(GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_548), event->m_control) && m_controlEnabled[CONTROL_INTERACT]) {
                if (pressed) {
                    CLevel::GetLevel()->m_pickupManager.PickUpLastClosestWeapon();
                    m_unk_F1 = true;
                    if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                        CMinigameControls::GetInstance()->LowerCrane();
                } else {
                    m_unk_F1 = false;
                }
            } else if (IsBound(GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_54C), event->m_control) && m_controlEnabled[CONTROL_PREVIOUS_WEAPON]) {
                if (pressed)
                    static_cast<WeaponSwitcher *>(static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())->SwitchToPreviousWeapon();
            } else if (IsBound(GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_550), event->m_control) && m_controlEnabled[CONTROL_NEXT_WEAPON]) {
                if (pressed)
                    static_cast<WeaponSwitcher *>(static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())->SwitchToNextWeapon();
            } else if (IsBound(GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_564), event->m_control) && m_controlEnabled[CONTROL_MENU]) {
                if (pressed) {
                    if (FlashManager::GetInstance()->GetCurrentMenuName() != "MainMenu" &&
                        FlashManager::GetInstance()->GetCurrentMenuName() != "MainMenuFirstTime" &&
                        !(FlashManager::GetInstance()->GetCurrentMenuName() == "MainMenuFlashScreen" ||
                          Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LOADING) ||
                          Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_INTRO))) {
                        if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LEVEL) &&
                            FlashManager::GetInstance()->GetCurrentMenuName() == "Hud") {
                            if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                                CMinigameControls::GetInstance()->moveCrane(0.0f, 0.0f);
                            CLevel::GetLevel()->OpenIngameMenu();
                        }
                    }
                }
            }
        }
    } else {
        if (event->m_value == 1.0f && IsBound(GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_548), event->m_control)) {
            if (CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic() &&
                !Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_INGAME_MENU) && CLevel::GetLevel()->m_unk_18C) {
                CLevel::GetLevel()->SkipCinematic();
                VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            }
        } else if (event->m_value == 1.0f && IsBound(GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_564), event->m_control)) {
            if (FlashManager::GetInstance()->GetCurrentMenuName() != "MainMenu" &&
                FlashManager::GetInstance()->GetCurrentMenuName() != "MainMenuFirstTime" &&
                !(FlashManager::GetInstance()->GetCurrentMenuName() == "MainMenuFlashScreen" ||
                  Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LOADING) ||
                  Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_INTRO))) {
                if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LEVEL) &&
                    FlashManager::GetInstance()->GetCurrentMenuName() == "Hud") {
                    if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                        CMinigameControls::GetInstance()->moveCrane(0.0f, 0.0f);
                    CLevel::GetLevel()->OpenIngameMenu();
                }
            }
        }
    }
}

CPlayerControl::~CPlayerControl()
{
    EnablePlayerControl(false);
}

void CPlayerControl::EnablePlayerControl(bool enable)
{
    EnablePlayerRotate(enable);
    if (enable) {
        GlobalEventManager::GetInstance()->attach(EVENT_KEYBOARD, this);
        GlobalEventManager::GetInstance()->attach(EVENT_MOUSE_MOVE, this);
        GlobalEventManager::GetInstance()->attach(EVENT_MOUSE_BUTTON, this);
        GlobalEventManager::GetInstance()->attach(EVENT_STICK_MOVE, this);
        GlobalEventManager::GetInstance()->attach(EVENT_STICK_RELEASED, this);
        GlobalEventManager::GetInstance()->attach(7, this);
        GlobalEventManager::GetInstance()->attach(23, this);
        GlobalEventManager::GetInstance()->attach(24, this);
        GlobalEventManager::GetInstance()->attach(25, this);
        GlobalEventManager::GetInstance()->attach(26, this);
        GlobalEventManager::GetInstance()->attach(EVENT_SLOW_MOTION, this);
        GlobalEventManager::GetInstance()->attach(15, this);
        GlobalEventManager::GetInstance()->attach(EVENT_TOUCH_PRESS, this);
        GlobalEventManager::GetInstance()->attach(EVENT_MOUSE_WHEEL, this);
        GlobalEventManager::GetInstance()->attach(EVENT_JOYSTICK, this);
    } else {
        GlobalEventManager::GetInstance()->detach(EVENT_KEYBOARD, this);
        GlobalEventManager::GetInstance()->detach(EVENT_MOUSE_MOVE, this);
        GlobalEventManager::GetInstance()->detach(EVENT_MOUSE_BUTTON, this);
        GlobalEventManager::GetInstance()->detach(EVENT_STICK_MOVE, this);
        GlobalEventManager::GetInstance()->detach(EVENT_STICK_RELEASED, this);
        GlobalEventManager::GetInstance()->detach(7, this);
        GlobalEventManager::GetInstance()->detach(23, this);
        GlobalEventManager::GetInstance()->detach(24, this);
        GlobalEventManager::GetInstance()->detach(25, this);
        GlobalEventManager::GetInstance()->detach(26, this);
        GlobalEventManager::GetInstance()->detach(EVENT_SLOW_MOTION, this);
        GlobalEventManager::GetInstance()->detach(15, this);
        GlobalEventManager::GetInstance()->detach(EVENT_TOUCH_PRESS, this);
        GlobalEventManager::GetInstance()->detach(EVENT_MOUSE_WHEEL, this);
        GlobalEventManager::GetInstance()->detach(EVENT_JOYSTICK, this);
    }
}

void CPlayerControl::EnablePlayerRotate(bool enable)
{
    if (enable) {
        GlobalEventManager::GetInstance()->attach(9, this);
        GlobalEventManager::GetInstance()->attach(10, this);
        GlobalEventManager::GetInstance()->attach(EVENT_PAD_STICK_MOVE, this);
        GlobalEventManager::GetInstance()->attach(12, this);
        GlobalEventManager::GetInstance()->attach(8, this);
        GlobalEventManager::GetInstance()->attach(EVENT_ACCELERATION, this);
        GlobalEventManager::GetInstance()->attach(17, this);
    } else {
        GlobalEventManager::GetInstance()->detach(9, this);
        GlobalEventManager::GetInstance()->detach(10, this);
        GlobalEventManager::GetInstance()->detach(EVENT_PAD_STICK_MOVE, this);
        GlobalEventManager::GetInstance()->detach(12, this);
        GlobalEventManager::GetInstance()->detach(8, this);
        GlobalEventManager::GetInstance()->detach(EVENT_ACCELERATION, this);
        GlobalEventManager::GetInstance()->detach(17, this);
    }
}

void CPlayerControl::UpdateFromInput(int)
{
    if (m_unk_148 != 0 || m_unk_14C != 0) {
        const int x = static_cast<int>(m_unk_148 * GetSensitivityX() * Application::GetInstance()->m_unk_74 / 1000.0f);
        const int y = static_cast<int>(m_unk_14C * GetSensitivityX() * Application::GetInstance()->m_unk_74 / 1000.0f);
        GlobalEventManager::GetInstance()->raiseSync(EvStickMove(EVENT_PAD_STICK_MOVE, x, y));
    }

    if (m_unk_120 != 0) {
        int step = CBulletTime::GetInstance()->GetTimeDelta();
        if (step > m_unk_120)
            step = m_unk_120;
        m_unk_120 -= step;
        m_unk_58 = step * m_unk_128 / m_unk_124;
    } else {
        m_unk_58 = 0.0f;
    }

    if (m_unk_12C != 0) {
        int step = CBulletTime::GetInstance()->GetTimeDelta();
        if (step > m_unk_12C)
            step = m_unk_12C;
        m_unk_12C -= step;
        m_unk_6C = step * m_unk_134 / m_unk_130;
    } else {
        m_unk_6C = 0.0f;
    }

    if (m_unk_15C) {
        m_unk_154 += __builtin_abs(static_cast<int>(m_unk_C));
        m_unk_158 += __builtin_abs(static_cast<int>(m_unk_10));
    }

    m_unk_80.smooth(0.0f, S_GetTime(), 0.2f, 600);
    m_unk_AC.smooth(0.0f, S_GetTime(), 0.2f, 600);
    m_unk_C = m_unk_80.m_value;
    m_unk_10 = m_unk_AC.m_value;

    m_unk_D8.clear();
    m_unk_E0.clear();
    m_unk_E8.clear();
    m_unk_F0 = false;
    m_unk_101 = false;
}

float CPlayerControl::GetSensitivityX()
{
    const float cameraScale = CLevel::GetLevel()->m_gameCamera->m_unk_264;
    const float weaponScale = CLevel::GetLevel()->m_weaponManager->m_unk_104.m_unk_0 ? 0.35f : 1.0f;
    return m_unk_20 * CGameSettings::GetInstance()->m_unk_54 * cameraScale * weaponScale;
}

float CPlayerControl::GetSensitivityY()
{
    const float cameraScale = CLevel::GetLevel()->m_gameCamera->m_unk_264;
    const float weaponScale = CLevel::GetLevel()->m_weaponManager->m_unk_104.m_unk_0 ? 0.35f : 1.0f;
    return m_unk_24 * CGameSettings::GetInstance()->m_unk_54 * cameraScale * weaponScale;
}

CPlayerControl::CPlayerControl(CGameObject *gameObject)
        : m_unk_1C(false), m_unk_28(false), m_unk_30(0, 0), m_unk_120(0), m_unk_124(0), m_unk_128(0.0f), m_unk_12C(0), m_unk_130(0),
          m_unk_134(0.0f), m_unk_138(0), m_unk_13C(0.0f), m_unk_140(0.0f), m_unk_148(0), m_unk_14C(0), m_unk_150(0), m_unk_154(0.0f),
          m_unk_158(0.0f), m_unk_15C(false), m_unk_15D(false), m_unk_15E(false)
{
    m_unk_4 = gameObject;
    m_componentLevelPool = reinterpret_cast<CComponentPlayerControl *>(CLevel::GetLevel()->m_gameObjectManager->GetComponentTemplateFromObject(13580, 35));
    m_unk_20 = Is1024x768Res() ? 3.0f : 1.5f;
    m_unk_24 = Is1024x768Res() ? 2.0f : 1.0f;
    for (int i = 0; i < CONTROL_COUNT; ++i)
        m_controlEnabled[i] = true;
}

void CPlayerControl::ResetControls()
{
    m_unk_64 = 0.0f;
    m_unk_68 = 0.0f;
    m_unk_60 = 0.0f;
    m_unk_6C = 0.0f;
    m_unk_48 = 0.0f;
    m_unk_4C = 0.0f;
    m_unk_50 = 0.0f;
    m_unk_70 = 0;
    m_unk_74 = 0;
    m_unk_78 = 0;
    m_unk_54 = 0.0f;
    m_unk_58 = 0.0f;
    m_unk_5C = 0.0f;
    m_unk_C = 0.0f;
    m_unk_10 = 0.0f;
    m_unk_14 = 0.0f;
    m_unk_18 = 0.0f;
    m_unk_38 = false;
    m_unk_44 = false;
    m_unk_45 = false;
    m_unk_29 = false;
    m_unk_2A = false;
    m_unk_2B = false;
    m_unk_2C = false;
    m_unk_2D = false;
    m_unk_F0 = false;
    m_unk_101 = false;
    m_unk_F1 = false;

    m_unk_80.clear(0.0f);
    m_unk_AC.clear(0.0f);

    m_unk_D8.clear();
    m_unk_E0.clear();
    m_unk_E8.clear();

    m_unk_120 = 0;
    m_unk_128 = 0.0f;
    m_unk_124 = 0;
    m_unk_134 = 0.0f;
    m_unk_12C = 0;
    m_unk_130 = 0;
    m_unk_138 = 0;
    m_unk_148 = 0;
    m_unk_14C = 0;
}

int CPlayerControl::LookAt(const glitch::core::vector3df &target, int speed)
{
    return RotateTo(target, speed);
}

int CPlayerControl::RotateTo(float target, int speed)
{
    if (speed <= 0) {
        printf("assert %s failed(%d) %s\n", "speed > 0", 0x6ba,
                    PLAYER_CONTROL_PATH);
    }

    float rotation = target - m_unk_4->m_unk_64.Z;
    while (rotation >= 180.0f)
        rotation -= 360.0f;
    while (rotation < -180.0f)
        rotation += 360.0f;

    m_unk_128 = rotation;
    int angle = static_cast<int>(rotation);
    angle = __builtin_abs(angle);
    angle *= 1000;
    int duration = angle / speed;
    m_unk_124 = duration;
    m_unk_120 = m_unk_124;
    return duration;
}

void CPlayerControl::PitchTo(float target, int speed)
{
    if (speed <= 0) {
        printf("assert %s failed(%d) %s\n", "speed > 0", 0x6d1,
                    PLAYER_CONTROL_PATH);
    }

    PlayerComponent *player =
        static_cast<PlayerComponent *>(m_unk_4->GetComponent(0x21));
    float currentPitch = player->GetAimPitch();
    float rotation = target - currentPitch;
    while (rotation >= 180.0f)
        rotation -= 360.0f;
    while (rotation < -180.0f)
        rotation += 360.0f;

    m_unk_134 = rotation;
    int angle = static_cast<int>(rotation);
    angle = __builtin_abs(angle);
    angle *= 1000;
    int duration = angle / speed;
    m_unk_130 = duration;
    m_unk_12C = duration;
}

void CPlayerControl::PitchTo(const glitch::core::vector3df &target, int duration)
{
    const glitch::core::vector3df offset = target - m_unk_4->m_unk_58;
    const float distance = glitch::core::vector2df(offset.X, offset.Y).getLength();
    PitchTo((float)(atan2(offset.Z, distance) * glitch::core::RADTODEG), duration);
}

int CPlayerControl::RotateTo(const glitch::core::vector3df &target, int speed)
{
    if (speed <= 0)
        printf("assert %s failed(%d) %s\n", "speed > 0", 1730, PLAYER_CONTROL_PATH);

    glitch::core::vector2df direction(target.X - m_unk_4->m_unk_58.X, target.Y - m_unk_4->m_unk_58.Y);
    return RotateTo(-90.0 - direction.getAngle(), speed);
}

bool CPlayerControl::CheckForLookAround(void *data)
{
    PlayerComponent *player = static_cast<PlayerComponent *>(data);
    if (player == 0)
        return false;

    float threshold = static_cast<float>(player->m_unk_150);
    if (player->m_unk_154 >= threshold || player->m_unk_158 >= threshold) {
        player->m_unk_154 = 0.0f;
        player->m_unk_158 = 0.0f;
        player->m_unk_15C = false;
        return true;
    }

    return false;
}

void CPlayerControl::RotateCameraTo(float yaw, float pitch)
{
    m_unk_13C = yaw;
    m_unk_140 = pitch;
}

bool CPlayerControl::ControlRunActive()
{
    return m_unk_14 * m_unk_14 + m_unk_18 * m_unk_18 > 400.0f;
}

bool CPlayerControl::ControlMovementActive()
{
    return m_unk_14 * m_unk_14 + m_unk_18 * m_unk_18 > 4.0f;
}

bool CPlayerControl::ControlActive()
{
    return m_unk_14 != 0.0f || m_unk_18 != 0.0f;
}

static inline bool IsUp(int delta)
{
    return delta > 0;
}

template<typename T> inline bool hIsSetRef(const T &a) { return a ? true : false; }

void CPlayerControl::onEvent(const IEvent *event, const EventManager *)
{
    PlayerComponent *player = static_cast<PlayerComponent *>(m_unk_4->GetComponent(COMPONENT_PLAYER));

    if (Application::GetInstance()->CanUseGamepad()) {
        if (event->m_unk_4 == EVENT_JOYSTICK) {
            HandleGamepadEvent(static_cast<const EvJoystick *>(event));
            return;
        }
    }

    if (event->m_unk_4 == EVENT_KEYBOARD) {
        HandleKeyboardInput(static_cast<const EvKeyboard *>(event));
        return;
    }

    if (event->m_unk_4 == EVENT_TOUCH_PRESS) {
        const EvTouchScreenPress *touch = static_cast<const EvTouchScreenPress *>(event);
        if (touch->m_isPressed) {
            m_unk_F0 = true;
            m_unk_101 = false;
            m_unk_104 = touch->m_x;
            m_unk_108 = touch->m_y;
        } else {
            m_unk_F0 = false;
            m_unk_101 = true;
            m_unk_10C = touch->m_x;
            m_unk_110 = touch->m_y;
            m_unk_138 = Application::GetInstance()->m_unk_70;
        }
    }

    if (event->m_unk_4 == EVENT_LOOK_STICK) {
        const EvStickMove *stick = static_cast<const EvStickMove *>(event);
        m_unk_118 = 0;
        m_unk_11C = 0;
        m_unk_114 = 0;
        m_unk_C = m_componentLevelPool->m_unk_8 * stick->m_x;
        m_unk_48 = m_unk_4C = m_unk_C * GetSensitivityX();
        if (m_componentLevelPool->m_unk_5D) {
            if (m_componentLevelPool->m_unk_5C) {
                const float y = stick->m_y;
                const float distance = ABS(y);
                if (distance < m_componentLevelPool->m_unk_60)
                    m_unk_10 = SIGN(y) * m_componentLevelPool->m_unk_68;
                else if (distance < m_componentLevelPool->m_unk_64)
                    m_unk_10 = SIGN(y) * m_componentLevelPool->m_unk_6C;
                else
                    m_unk_10 = SIGN(y) * m_componentLevelPool->m_unk_70;
            } else {
                m_unk_10 = m_componentLevelPool->m_unk_8 * stick->m_y;
            }
            m_unk_10 *= GetSensitivityY();
            m_unk_68 = -m_unk_10;
        } else {
            m_unk_10 = m_componentLevelPool->m_unk_4 * stick->m_y * GetSensitivityY();
            m_unk_60 = -m_unk_10;
            m_unk_64 = m_unk_60 - player->GetAimPitch();
        }
    }

    if (event->m_unk_4 == EVENT_LOOK_STICK_RELEASED) {
        m_unk_C = 0.0f;
        m_unk_10 = 0.0f;
        m_unk_4C = 0.0f;
        m_unk_48 = 0.0f;
        m_unk_60 = -m_unk_10;
        m_unk_64 = m_unk_60 - player->GetAimPitch();
        if (m_componentLevelPool->m_unk_5D) {
            m_unk_68 = 0.0f;
            m_unk_60 = player->GetAimPitch();
        }
    }

    if (event->m_unk_4 == EVENT_PAD_STICK_MOVE ||
        (event->m_unk_4 == EVENT_MOUSE_MOVE && Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LEVEL) && Application::GetInstance()->m_unk_98)) {
        if (event->m_unk_4 == EVENT_PAD_STICK_MOVE) {
            const EvStickMove *stick = static_cast<const EvStickMove *>(event);
            m_unk_C = stick->m_x * m_componentLevelPool->m_unk_B4 * GetSensitivityX();
            m_unk_10 = stick->m_y * m_componentLevelPool->m_unk_B0 * GetSensitivityY();
        } else {
            const short x = static_cast<const EvMouseMove *>(event)->m_x;
            const short y = static_cast<const EvMouseMove *>(event)->m_y;
            m_unk_C = x * 0.25f * 2.0f * m_componentLevelPool->m_unk_B4 * GetSensitivityY() * CGameSettings::GetInstance()->m_unk_54 * GetSensitivityY();
            m_unk_10 = y * 0.25f * 2.0f * m_componentLevelPool->m_unk_B0 * GetSensitivityY() * CGameSettings::GetInstance()->m_unk_54 * GetSensitivityY();
            if (m_unk_C > 8.0f)
                m_unk_C = 8.0f;
            else if (m_unk_C < -8.0f)
                m_unk_C = -8.0f;
            if (m_unk_10 > 8.0f)
                m_unk_10 = 8.0f;
            else if (m_unk_10 < -8.0f)
                m_unk_10 = -8.0f;
        }

        if (CGameSettings::GetInstance()->m_unk_51)
            m_unk_10 = -m_unk_10;
        m_unk_80.smooth(m_unk_C, S_GetTime(), 0.2f, 600);
        m_unk_AC.smooth(m_unk_10, S_GetTime(), 0.2f, 600);
        m_unk_C = m_unk_80.m_value;
        m_unk_10 = m_unk_AC.m_value;
        if (__builtin_abs(static_cast<int>(m_unk_C)) + __builtin_abs(static_cast<int>(m_unk_10)) > 1.5f)
            CLevel::GetLevel()->m_weaponManager->m_unk_215 = true;
        if (__builtin_fabsf(m_unk_C) > 0.01f || __builtin_fabsf(m_unk_10) > 0.01f) {
            m_unk_118 = 0;
            m_unk_11C = 0;
            m_unk_114 = 0;
        }

        if (m_unk_5C != 0.0f) {
            m_unk_54 -= m_unk_C;
            m_unk_60 -= m_unk_10;
        } else {
            m_unk_54 = m_unk_4->m_unk_64.Z - m_unk_C;
            m_unk_60 = player->GetAimPitch() - m_unk_10;
        }
        m_unk_5C = 1.0f;
        if (m_unk_60 > 180.0f)
            m_unk_60 -= 360.0f;
        if (m_unk_60 > m_componentLevelPool->m_unk_4)
            m_unk_60 = m_componentLevelPool->m_unk_4;
        if (m_unk_60 < -m_componentLevelPool->m_unk_4)
            m_unk_60 = -m_componentLevelPool->m_unk_4;
        m_unk_64 = m_unk_60 - player->GetAimPitch();
    }

    if (event->m_unk_4 == EVENT_LOOK_DRAG) {
        const EvStickMove *drag = static_cast<const EvStickMove *>(event);
        if (m_unk_5C != 0.0f)
            m_unk_54 -= drag->m_x;
        else
            m_unk_54 = m_unk_4->m_unk_64.Z - drag->m_x;
        m_unk_60 = m_componentLevelPool->m_unk_4 * drag->m_y;
        m_unk_64 = m_unk_60 - player->GetAimPitch();
        m_unk_5C = 1.0f;
    }

    if (event->m_unk_4 == EVENT_STICK_MOVE) {
        const EvStickMove *stick = static_cast<const EvStickMove *>(event);
        const bool isMovingCrane = CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE;
        if (!isMovingCrane) {
            if (m_componentLevelPool->m_unk_30) {
                const float x = stick->m_x;
                const float distanceX = ABS(x);
                if (distanceX < m_componentLevelPool->m_unk_34)
                    m_unk_14 = SIGN(x) * m_componentLevelPool->m_unk_3C;
                else if (distanceX < m_componentLevelPool->m_unk_38)
                    m_unk_14 = SIGN(x) * m_componentLevelPool->m_unk_40;
                else
                    m_unk_14 = SIGN(x) * m_componentLevelPool->m_unk_44;

                const float y = stick->m_y;
                const float distanceY = ABS(y);
                if (distanceY < m_componentLevelPool->m_unk_48)
                    m_unk_18 = SIGN(y) * m_componentLevelPool->m_unk_50;
                else if (distanceY < m_componentLevelPool->m_unk_4C)
                    m_unk_18 = -m_componentLevelPool->m_unk_54 * SIGN(y);
                else
                    m_unk_18 = -m_componentLevelPool->m_unk_58 * SIGN(y);
            } else {
                m_unk_14 = m_componentLevelPool->m_unk_C * stick->m_x;
                m_unk_18 = -stick->m_y * m_componentLevelPool->m_unk_10;
            }
        }
        if (m_unk_14 == 0.0f && m_unk_18 == 0.0f) {
            m_unk_14 = 0.0f;
            m_unk_18 = 0.1f;
        }
    }

    if (event->m_unk_4 == EVENT_STICK_RELEASED) {
        // the crane stops by itself
        if (CMinigameControls::GetInstance()->started())
            CMinigameControls::GetInstance();
        m_unk_14 = 0.0f;
        m_unk_18 = 0.0f;
    }

    if (event->m_unk_4 == EVENT_TILT_MOVE) {
        const EvAcceleration *tilt = static_cast<const EvAcceleration *>(event);
        const float height = CLAMP(tilt->m_unk_8.Z, 0.0f, 1.0f);
        const float angle = static_cast<float>(glitch::core::RADTODEG * asin(height));
        m_unk_14 = tilt->m_unk_8.Y * m_componentLevelPool->m_unk_20;
        m_unk_18 = (angle - 45.0f) / 45.0f * m_componentLevelPool->m_unk_24;
    }

    if (event->m_unk_4 == EVENT_TILT_LOOK) {
        const EvAcceleration *tilt = static_cast<const EvAcceleration *>(event);
        m_unk_118 = 0;
        m_unk_11C = 0;
        m_unk_114 = 0;
        float x = tilt->m_unk_14.X * glitch::core::RADTODEG;
        float y = tilt->m_unk_14.Y * glitch::core::RADTODEG;
        float z = tilt->m_unk_14.Z * glitch::core::RADTODEG;
        m_unk_D8.push_back(x);
        m_unk_E0.push_back(y);
        m_unk_E8.push_back(z);

        float sumX = 0.0f;
        for (std::list<float>::iterator it = m_unk_D8.begin(); it != m_unk_D8.end(); it++)
            sumX += *it;
        x = sumX / m_unk_D8.size();

        float sumY = 0.0f;
        for (std::list<float>::iterator it = m_unk_E0.begin(); it != m_unk_E0.end(); it++)
            sumY += *it;
        y = sumY / m_unk_E0.size();

        float sumZ = 0.0f;
        for (std::list<float>::iterator it = m_unk_E8.begin(); it != m_unk_E8.end(); it++)
            sumZ += *it;
        z = sumZ / m_unk_E8.size();

        const float oldYaw = m_unk_C;
        const float yaw = 90.0f - y;
        m_unk_C = yaw / 90.0f * MIN(ABS(yaw) * 10.0f, 70.0f);
        m_unk_4C = m_unk_C;
        if (SIGN(oldYaw) != SIGN(m_unk_C))
            m_unk_48 = 0.0f;
        m_unk_50 = m_unk_4C - m_unk_48;

        const float pitch = (30.0f - z) * 3.0f;
        m_unk_10 = pitch / 90.0f * MIN(ABS(pitch) * 10.0f, 85.0f);
        if (m_unk_10 < -85.0f)
            m_unk_10 = -85.0f;
        else if (m_unk_10 > 85.0f)
            m_unk_10 = 85.0f;
        m_unk_60 = -m_unk_10;

        // the nearer the view is to the target, the smaller are the steps
        int steps = ABS(m_unk_60 - player->GetAimPitch()) > 2.0f ? 9 : 10;
        if (ABS(m_unk_60 - player->GetAimPitch()) > 4.0f)
            steps = 8;
        if (ABS(m_unk_60 - player->GetAimPitch()) > 5.0f)
            steps = 7;
        if (ABS(m_unk_60 - player->GetAimPitch()) > 6.0f)
            steps = 6;
        if (ABS(m_unk_60 - player->GetAimPitch()) > 7.0f)
            steps = 5;
        if (ABS(m_unk_60 - player->GetAimPitch()) > 8.0f)
            steps = 4;
        if (ABS(m_unk_60 - player->GetAimPitch()) > 10.0f)
            steps = 3;
        m_unk_64 = (m_unk_60 - player->GetAimPitch()) / steps;
    }

    if (event->m_unk_4 == EVENT_RESET_CONTROLS) {
        ResetControls();
        m_unk_7C = true;
    }

    if (event->m_unk_4 == EVENT_ACCELERATION) {
        const EvAcceleration *tilt = static_cast<const EvAcceleration *>(event);
        m_unk_118 = 0;
        m_unk_11C = 0;
        m_unk_114 = 0;
        float yaw = glitch::core::RADTODEG * tilt->m_unk_14.X;
        const float pitch = glitch::core::RADTODEG * tilt->m_unk_14.Y;
        if (yaw > 350.0f)
            yaw = 360.0f - yaw;
        if (yaw < -350.0f)
            yaw = -360.0f - yaw;
        m_unk_C = m_unk_7C ? 0.0f : yaw * -2.0f * GetSensitivityX();
        m_unk_10 = m_unk_7C ? 0.0f : pitch * 2.0f * GetSensitivityY();
        if (CGameSettings::GetInstance()->m_unk_51 != (CGameSettings::GetInstance()->m_unk_0 == 1))
            m_unk_10 = -m_unk_10;
        m_unk_7C = false;
        m_unk_80.smooth(m_unk_C, S_GetTime(), 0.2f, 600);
        m_unk_AC.smooth(m_unk_10, S_GetTime(), 0.2f, 600);
        m_unk_C = m_unk_80.m_value;
        m_unk_10 = m_unk_AC.m_value;
        if (m_unk_5C != 0.0f) {
            m_unk_54 -= m_unk_C;
            m_unk_60 -= m_unk_10;
        } else {
            m_unk_54 = m_unk_4->m_unk_64.Z - m_unk_C;
            m_unk_60 = player->GetAimPitch() - m_unk_10;
        }
        m_unk_5C = 1.0f;
        if (m_unk_60 > 45.0f)
            m_unk_60 = 45.0f;
        else if (m_unk_60 < -45.0f)
            m_unk_60 = -45.0f;
        m_unk_64 = m_unk_60 - player->GetAimPitch();
    }

    if (event->m_unk_4 == EVENT_FIRE_PRESSED) {
        m_unk_114 = 0;
        m_unk_29 = true;
        m_unk_2A = true;
        m_unk_28 = true;
    }

    if (event->m_unk_4 == EVENT_FIRE_RELEASED) {
        m_unk_29 = false;
        m_unk_2B = true;
    }

    if (event->m_unk_4 == EVENT_FIRE_AT_TARGET) {
        m_unk_29 = true;
        m_unk_2A = true;
        m_unk_38 = true;
        m_unk_3C = static_cast<const EvFireAtTarget *>(event)->m_target;
        m_unk_40 = static_cast<const EvFireAtTarget *>(event)->m_targetPart;
    }

    if (event->m_unk_4 == EVENT_FIRE_AT_TARGET_ENDED) {
        m_unk_29 = false;
        m_unk_2B = true;
    }

    if (event->m_unk_4 == EVENT_SLOW_MOTION) {
        const EvSlowMotion *slowMotion = static_cast<const EvSlowMotion *>(event);
        if (slowMotion->m_isActive) {
            m_unk_2C = true;
        } else {
            m_unk_2D = true;
            m_unk_30 = glitch::core::vector2d<int>(slowMotion->m_unk_C, slowMotion->m_unk_10);
        }
    }

    if (event->m_unk_4 == EVENT_CROUCH_BUTTON)
        m_unk_44 = true;

    if (event->m_unk_4 == EVENT_MOUSE_BUTTON && !CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic()) {
        const EvMouseButton *button = static_cast<const EvMouseButton *>(event);
        if (button->m_isPressed) {
            switch (button->m_button) {
            case MOUSE_BUTTON_LEFT:
                if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LEVEL) && FlashManager::GetInstance()->GetCurrentMenuName() == "Hud" && m_controlEnabled[CONTROL_FIRE]) {
                    m_unk_114 = 0;
                    m_unk_29 = true;
                    m_unk_2A = true;
                    m_unk_28 = true;
                }
                break;
            case MOUSE_BUTTON_RIGHT:
                if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LEVEL) && FlashManager::GetInstance()->GetCurrentMenuName() == "Hud" && m_controlEnabled[CONTROL_ROLL] && player->m_unk_180 != PLAYER_MINIGAME) {
                    if ((m_unk_14 != 0.0f || m_unk_18 != 0.0f) && !(player->WasSprinting() && MpManager::GetInstance()->IsMultiplayerGame()) &&
                        !IsMelee(static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent()))) {
                        if (!CBulletTime::GetInstance()->IsActive() || player->m_unk_180 == PLAYER_ROLL)
                            m_unk_2C = true;
                        m_unk_2D = true;
                        m_unk_30 = glitch::core::vector2d<int>(static_cast<int>(m_unk_14), static_cast<int>(-m_unk_18));
                    } else if (!IsMelee(static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent()))) {
                        if (player->WasSprinting() && MpManager::GetInstance()->IsMultiplayerGame()) {
                            m_unk_14 = 0.0f;
                            m_unk_18 = 0.0f;
                        }
                        m_unk_2C = true;
                    }
                }
                break;
            }
        }
        if (!button->m_isPressed) {
            switch (button->m_button) {
            case MOUSE_BUTTON_LEFT:
                if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LEVEL) && FlashManager::GetInstance()->GetCurrentMenuName() == "Hud" && m_controlEnabled[CONTROL_FIRE]) {
                    m_unk_29 = false;
                    m_unk_2A = true;
                }
                break;
            case MOUSE_BUTTON_RIGHT:
                if (hIsSetRef(CGameSettings::GetInstance()->m_unk_6D)) {
                    if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LEVEL) && FlashManager::GetInstance()->GetCurrentMenuName() == "Hud" && m_controlEnabled[CONTROL_ROLL]) {
                        if ((m_unk_14 != 0.0f || m_unk_18 != 0.0f) && !(player->WasSprinting() && MpManager::GetInstance()->IsMultiplayerGame()) &&
                            !IsMelee(static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent()))) {
                            if (!CBulletTime::GetInstance()->IsActive() || player->m_unk_180 == PLAYER_ROLL)
                                m_unk_2C = true;
                            m_unk_2D = true;
                            m_unk_30 = glitch::core::vector2d<int>(static_cast<int>(m_unk_14), static_cast<int>(-m_unk_18));
                        } else if (!IsMelee(static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent()))) {
                            if (player->WasSprinting() && MpManager::GetInstance()->IsMultiplayerGame()) {
                                m_unk_14 = 0.0f;
                                m_unk_18 = 0.0f;
                            }
                            m_unk_2C = true;
                        }
                    }
                }
                break;
            }
        }
    }

    if (event->m_unk_4 == EVENT_MOUSE_BUTTON && CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic()) {
        if (CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic() && !Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_INGAME_MENU) && CLevel::GetLevel()->m_unk_18C) {
            // a click skips the scene when the button is released
            if (static_cast<const EvMouseButton *>(event)->m_isPressed) {
                if (!m_unk_15D)
                    m_unk_15D = true;
            } else if (m_unk_15D && !m_unk_15E) {
                m_unk_15E = true;
            }
            if (m_unk_15D && m_unk_15E) {
                CLevel::GetLevel()->SkipCinematic();
                VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                m_unk_15E = false;
                m_unk_15D = false;
            }
        }
    }

    if (event->m_unk_4 == EVENT_MOUSE_WHEEL) {
        if (!CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic()) {
            const bool canSwitch = Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LEVEL) && FlashManager::GetInstance()->GetCurrentMenuName() == "Hud" && CLevel::GetLevel()->GetPlayerComponent()->m_unk_180 != PLAYER_DEAD;
            if (!canSwitch)
                return;

            const int delta = static_cast<const EvMouseWheel *>(event)->m_delta;
            if (IsUp(delta) && m_controlEnabled[CONTROL_PREVIOUS_WEAPON])
                static_cast<WeaponSwitcher *>(static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())->SwitchToPreviousWeapon();
            else if (delta != 0 && m_controlEnabled[CONTROL_NEXT_WEAPON])
                static_cast<WeaponSwitcher *>(static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())->SwitchToNextWeapon();
        }
    }

    if (event->m_unk_4 == EVENT_KEYBOARD) {
        const EvKeyboard *key = static_cast<const EvKeyboard *>(event);
        const bool canMove = Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LEVEL) && FlashManager::GetInstance()->GetCurrentMenuName() == "Hud";
        const int *bindings = reinterpret_cast<const KeyBindings *>(&CGameSettings::GetInstance()->m_unk_4F0)->m_keys;
        int keys[CONTROL_COUNT];
        keys[0] = bindings[0];
        keys[1] = bindings[1];
        keys[2] = bindings[2];
        keys[3] = bindings[3];
        keys[4] = bindings[4];
        keys[5] = bindings[5];
        keys[6] = bindings[6];
        keys[7] = bindings[7];
        keys[8] = bindings[8];
        keys[9] = bindings[9];
        keys[10] = bindings[10];
        keys[11] = bindings[11];
        keys[12] = bindings[12];
        keys[13] = bindings[13];
        keys[14] = bindings[14];

        int control;
        if (key->m_keycode == KEY_UP) {
            control = CONTROL_FORWARD;
        } else if (key->m_keycode == KEY_DOWN) {
            control = CONTROL_BACKWARD;
        } else if (key->m_keycode == KEY_LEFT) {
            control = CONTROL_LEFT;
        } else if (key->m_keycode == KEY_RIGHT) {
            control = CONTROL_RIGHT;
        } else if (key->m_keycode == KEY_ESCAPE) {
            control = CONTROL_MENU;
        } else {
            int i;
            for (i = 0; i < CONTROL_COUNT; ++i) {
                if (key->m_keycode == keys[i]) {
                    control = i;
                    break;
                }
            }
            if (i == CONTROL_COUNT)
                return;
        }

        if (key->m_pressed) {
            if (!CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic() ||
                (CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic() && CMinigameControls::GetInstance()->started())) {
                switch (control) {
                case CONTROL_FORWARD:
                    if (canMove)
                        m_unk_18 = MOVE_SPEED;
                    if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                        CMinigameControls::GetInstance()->moveCrane(m_unk_14, -m_unk_18);
                    if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_10 == "line" &&
                        std::string(CMinigameControls::GetInstance()->m_unk_18) == "up") {
                        --CMinigameControls::GetInstance()->m_unk_20;
                        GetGesture()->Reset();
                        static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA))->HideAll();
                    }
                    break;
                case CONTROL_BACKWARD:
                    if (canMove)
                        m_unk_18 = -MOVE_SPEED;
                    if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                        CMinigameControls::GetInstance()->moveCrane(m_unk_14, -m_unk_18);
                    if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_10 == "line" &&
                        std::string(CMinigameControls::GetInstance()->m_unk_18) == "down") {
                        --CMinigameControls::GetInstance()->m_unk_20;
                        GetGesture()->Reset();
                        static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA))->HideAll();
                    }
                    break;
                case CONTROL_LEFT:
                    if (canMove)
                        m_unk_14 = -MOVE_SPEED;
                    if (hIsSetRef(CMinigameControls::GetInstance()->started()) && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                        CMinigameControls::GetInstance()->moveCrane(m_unk_14, m_unk_18);
                    if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_10 == "line" &&
                        std::string(CMinigameControls::GetInstance()->m_unk_18) == "left") {
                        --CMinigameControls::GetInstance()->m_unk_20;
                        GetGesture()->Reset();
                        static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA))->HideAll();
                    }
                    if (IsActive(QuickTapMinigame::GetInstance()))
                        QuickTapMinigame::GetInstance()->IncreaseButtonCountdown(1);
                    break;
                case CONTROL_RIGHT:
                    if (canMove)
                        m_unk_14 = MOVE_SPEED;
                    if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                        CMinigameControls::GetInstance()->moveCrane(m_unk_14, m_unk_18);
                    if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_10 == "line" &&
                        std::string(CMinigameControls::GetInstance()->m_unk_18) == "right") {
                        --CMinigameControls::GetInstance()->m_unk_20;
                        GetGesture()->Reset();
                        static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA))->HideAll();
                    }
                    if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_10 == "circle") {
                        --CMinigameControls::GetInstance()->m_unk_20;
                        GetGesture()->Reset();
                        if (CMinigameControls::GetInstance()->completed())
                            static_cast<MinigameArea *>(GetFlashEventManager()->GetObject(MINIGAME_AREA))->HideAll();
                    }
                    if (IsActive(QuickTapMinigame::GetInstance()))
                        QuickTapMinigame::GetInstance()->IncreaseButtonCountdown(2);
                    break;
                case CONTROL_INTERACT:
                    CLevel::GetLevel()->m_pickupManager.PickUpLastClosestWeapon();
                    m_unk_F1 = true;
                    if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                        CMinigameControls::GetInstance()->LowerCrane();
                    break;
                case CONTROL_MELEE:
                    CLevel::GetLevel()->GetPlayerComponent()->MeleeAttack();
                    break;
                case CONTROL_AIM:
                    if (CLevel::GetLevel()->m_weaponManager->CurrentWeaponIsSniper()) {
                        if (CLevel::GetLevel()->m_unk_71)
                            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SniperZoomOut();
                        else
                            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SniperZoomIn();
                    } else if (CLevel::GetLevel()->GetPlayerComponent()->IsAimingRequested()) {
                        CLevel::GetLevel()->GetPlayerComponent()->ResetAiming();
                    } else {
                        CLevel::GetLevel()->GetPlayerComponent()->RequestAiming(3000);
                    }
                    break;
                case CONTROL_ROLL:
                    if (m_unk_14 != 0.0f || m_unk_18 != 0.0f) {
                        if (!CBulletTime::GetInstance()->IsActive() ||
                            (player->m_unk_180 == PLAYER_ROLL && !IsMelee(static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent()))))
                            m_unk_2C = true;
                        m_unk_2D = true;
                        m_unk_30 = glitch::core::vector2d<int>(static_cast<int>(m_unk_14), static_cast<int>(-m_unk_18));
                    } else if (!IsMelee(static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent()))) {
                        m_unk_2C = true;
                    }
                    break;
                case CONTROL_CROUCH:
                    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ToggleCrouching();
                    break;
                case CONTROL_MENU:
                    if (FlashManager::GetInstance()->GetCurrentMenuName() != "MainMenu" &&
                        FlashManager::GetInstance()->GetCurrentMenuName() != "MainMenuFirstTime" &&
                        !(FlashManager::GetInstance()->GetCurrentMenuName() == "MainMenuFlashScreen" ||
                          Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LOADING) ||
                          Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_INTRO))) {
                        if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LEVEL) && FlashManager::GetInstance()->GetCurrentMenuName() == "Hud") {
                            if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                                CMinigameControls::GetInstance()->moveCrane(0.0f, 0.0f);
                            CLevel::GetLevel()->OpenIngameMenu();
                        }
                    }
                    break;
                case CONTROL_RELOAD:
                    CLevel::GetLevel()->m_weaponManager->RequestReloadWeapon();
                    break;
                case CONTROL_SPRINT:
                    player->SetSprinting(true, false);
                    break;
                case CONTROL_FIRE:
                    m_unk_114 = 0;
                    if (!m_unk_29) {
                        m_unk_29 = true;
                        m_unk_2A = true;
                    }
                    break;
                }
            } else {
                switch (key->m_keycode) {
                case KEY_ENTER:
                case KEY_RETURN:
                    if (CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic())
                        CLevel::GetLevel()->SkipCinematic();
                    break;
                case KEY_ESCAPE:
                    if (FlashManager::GetInstance()->GetCurrentMenuName() != "MainMenu" &&
                        FlashManager::GetInstance()->GetCurrentMenuName() != "MainMenuFirstTime" &&
                        !(FlashManager::GetInstance()->GetCurrentMenuName() == "MainMenuFlashScreen" ||
                          Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LOADING) ||
                          Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_INTRO))) {
                        if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_LEVEL) && FlashManager::GetInstance()->GetCurrentMenuName() == "Hud") {
                            if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                                CMinigameControls::GetInstance()->moveCrane(0.0f, 0.0f);
                            CLevel::GetLevel()->OpenIngameMenu();
                        } else if (FlashManager::GetInstance()->GetCurrentMenuName() != "InGameMenuState" && FlashManager::GetInstance()->GetCurrentMenuName() != "MpInGameMenu") {
                            FLASH_DBG(8, const_cast<char *>(FlashManager::GetInstance()->GetCurrentMenuName().c_str()));
                            FlashManager::GetInstance()->PopMenu(false);
                            VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                        } else {
                            CGameSettings::GetInstance()->m_unk_D = true;
                            CGameSettings::GetInstance()->Save();
                            Application::GetInstance()->m_gxStateStack.PopState();
                        }
                    }
                    break;
                }
            }
        }

        if (!key->m_pressed) {
            switch (control) {
            case CONTROL_FORWARD:
                m_unk_18 = 0.0f;
                break;
            case CONTROL_BACKWARD:
                m_unk_18 = 0.0f;
                break;
            case CONTROL_LEFT:
                m_unk_14 = 0.0f;
                break;
            case CONTROL_RIGHT:
                m_unk_14 = 0.0f;
                break;
            case CONTROL_SPRINT:
                player->SetSprinting(false, false);
                break;
            case CONTROL_INTERACT:
                m_unk_F1 = false;
                break;
            case CONTROL_FIRE:
                m_unk_29 = false;
                m_unk_2B = true;
                break;
            case CONTROL_PREVIOUS_WEAPON:
                static_cast<WeaponSwitcher *>(static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())->SwitchToPreviousWeapon();
                break;
            case CONTROL_NEXT_WEAPON:
                static_cast<WeaponSwitcher *>(static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())->SwitchToNextWeapon();
                break;
            case CONTROL_CROUCH:
                if (CGameSettings::GetInstance()->m_unk_6C)
                    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ToggleCrouching();
                break;
            case CONTROL_ROLL:
                if (CGameSettings::GetInstance()->m_unk_6D) {
                    if (m_unk_14 != 0.0f || m_unk_18 != 0.0f) {
                        if (!CBulletTime::GetInstance()->IsActive() ||
                            (player->m_unk_180 == PLAYER_ROLL && !IsMelee(static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent()))))
                            m_unk_2C = true;
                        m_unk_2D = true;
                        m_unk_30 = glitch::core::vector2d<int>(static_cast<int>(m_unk_14), static_cast<int>(-m_unk_18));
                    } else if (!IsMelee(static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent()))) {
                        m_unk_2C = true;
                    }
                }
                break;
            }
        }
    }
}
