// The player's controls: keyboard, gamepad, touch and the values they produce for PlayerComponent
#include "game/CPlayerControl.h"

#include "functions.h"
#include "globals.h"
#include "game/Application.h"
#include "game/CBulletTime.h"
#include "game/CComponentLevelPool.h"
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
#include "game/EvJoystick.h"
#include "game/EvKeyboard.h"
#include "game/EvStickMove.h"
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
        if (event->m_keycode == CGameSettings::GetInstance()->m_unk_520 || event->m_keycode == KEY_LEFT) {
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
        } else if (event->m_keycode == CGameSettings::GetInstance()->m_unk_524 || event->m_keycode == KEY_RIGHT) {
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
        } else if (event->m_keycode == CGameSettings::GetInstance()->m_unk_518 || event->m_keycode == KEY_UP) {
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
        } else if (event->m_keycode == CGameSettings::GetInstance()->m_unk_51C || event->m_keycode == KEY_DOWN) {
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
            if (event->m_keycode == CGameSettings::GetInstance()->m_unk_4F0 && m_controlEnabled[CONTROL_FIRE]) {
                if (pressed) {
                    m_unk_114 = 0;
                    m_unk_29 = true;
                    m_unk_2A = true;
                    m_unk_28 = true;
                } else {
                    m_unk_29 = false;
                    m_unk_2A = true;
                }
            } else if (event->m_keycode == CGameSettings::GetInstance()->m_unk_4F4 && m_controlEnabled[CONTROL_RELOAD]) {
                if (pressed)
                    CLevel::GetLevel()->m_weaponManager->RequestReloadWeapon();
            } else if (event->m_keycode == CGameSettings::GetInstance()->m_unk_4F8 && m_controlEnabled[CONTROL_AIM]) {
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
            } else if (event->m_keycode == CGameSettings::GetInstance()->m_unk_4FC && m_controlEnabled[CONTROL_ROLL] && player->m_unk_180 != PLAYER_MINIGAME) {
                if (pressed) {
                    if ((m_unk_14 != 0.0f || m_unk_18 != 0.0f) && !(player->WasSprinting() && MpManager::GetInstance()->IsMultiplayerGame()) &&
                        static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_componentWeapon->m_unk_4 != WEAPON_TYPE_MELEE) {
                        if (!CBulletTime::GetInstance()->IsActive() || player->m_unk_180 == PLAYER_ROLL)
                            m_unk_2C = true;
                        m_unk_2D = true;
                        m_unk_30 = glitch::core::vector2d<int>(static_cast<int>(m_unk_14), static_cast<int>(-m_unk_18));
                    } else if (static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_componentWeapon->m_unk_4 != WEAPON_TYPE_MELEE) {
                        if (player->WasSprinting() && MpManager::GetInstance()->IsMultiplayerGame()) {
                            m_unk_14 = 0.0f;
                            m_unk_18 = 0.0f;
                        }
                        m_unk_2C = true;
                    }
                } else if (CGameSettings::GetInstance()->m_unk_6D) {
                    if (m_unk_14 != 0.0f || m_unk_18 != 0.0f) {
                        if (!CBulletTime::GetInstance()->IsActive() ||
                            (player->m_unk_180 == PLAYER_ROLL && static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_componentWeapon->m_unk_4 != WEAPON_TYPE_MELEE))
                            m_unk_2C = true;
                        m_unk_2D = true;
                        m_unk_30 = glitch::core::vector2d<int>(static_cast<int>(m_unk_14), static_cast<int>(-m_unk_18));
                    } else if (static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_componentWeapon->m_unk_4 != WEAPON_TYPE_MELEE) {
                        m_unk_2C = true;
                    }
                }
            } else if (event->m_keycode == CGameSettings::GetInstance()->m_unk_500 && m_controlEnabled[CONTROL_MELEE]) {
                if (pressed)
                    CLevel::GetLevel()->GetPlayerComponent()->MeleeAttack();
            } else if ((event->m_keycode == CGameSettings::GetInstance()->m_unk_504 && m_controlEnabled[CONTROL_SPRINT]) || player->IsSprinting()) {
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
            } else if (event->m_keycode == CGameSettings::GetInstance()->m_unk_508 && m_controlEnabled[CONTROL_CROUCH]) {
                if (pressed || (CGameSettings::GetInstance()->m_unk_6C && static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->IsCrouching()))
                    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ToggleCrouching();
            } else if (event->m_keycode == CGameSettings::GetInstance()->m_unk_50C && m_controlEnabled[CONTROL_INTERACT]) {
                if (pressed) {
                    CLevel::GetLevel()->m_pickupManager.PickUpLastClosestWeapon();
                    m_unk_F1 = true;
                    if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                        CMinigameControls::GetInstance()->LowerCrane();
                } else {
                    m_unk_F1 = false;
                }
            } else if (event->m_keycode == CGameSettings::GetInstance()->m_unk_510 && m_controlEnabled[CONTROL_PREVIOUS_WEAPON]) {
                if (pressed)
                    static_cast<WeaponSwitcher *>(static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())->SwitchToPreviousWeapon();
            } else if (event->m_keycode == CGameSettings::GetInstance()->m_unk_514 && m_controlEnabled[CONTROL_NEXT_WEAPON]) {
                if (pressed)
                    static_cast<WeaponSwitcher *>(static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())->SwitchToNextWeapon();
            } else if (event->m_keycode == CGameSettings::GetInstance()->m_unk_528 && m_controlEnabled[CONTROL_MENU]) {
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
        if (event->m_control == AXIS_LEFT_X) {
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
        } else if (event->m_control == AXIS_LEFT_Y) {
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
        } else if (event->m_control == AXIS_RIGHT_X) {
            if (canMove)
                m_unk_148 = static_cast<int>(GAMEPAD_LOOK_SPEED * event->m_value);
        } else if (event->m_control == AXIS_RIGHT_Y) {
            if (canMove)
                m_unk_14C = static_cast<int>(GAMEPAD_LOOK_SPEED * event->m_value);
        } else if (canMove) {
            const bool pressed = event->m_value == 1.0f;
            PlayerComponent *player = static_cast<PlayerComponent *>(m_unk_4->GetComponent(COMPONENT_PLAYER));
            if (event->m_control == GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_52C) && m_controlEnabled[CONTROL_FIRE]) {
                if (pressed) {
                    m_unk_114 = 0;
                    m_unk_29 = true;
                    m_unk_2A = true;
                    m_unk_28 = true;
                } else {
                    m_unk_29 = false;
                    m_unk_2A = true;
                }
            } else if (event->m_control == GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_530) && m_controlEnabled[CONTROL_RELOAD]) {
                if (pressed)
                    CLevel::GetLevel()->m_weaponManager->RequestReloadWeapon();
            } else if (event->m_control == GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_534) && m_controlEnabled[CONTROL_AIM]) {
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
            } else if (event->m_control == GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_538) && m_controlEnabled[CONTROL_ROLL]) {
                if (pressed) {
                    if ((m_unk_14 != 0.0f || m_unk_18 != 0.0f) && !(player->WasSprinting() && MpManager::GetInstance()->IsMultiplayerGame()) &&
                        static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_componentWeapon->m_unk_4 != WEAPON_TYPE_MELEE) {
                        if (!CBulletTime::GetInstance()->IsActive() || player->m_unk_180 == PLAYER_ROLL)
                            m_unk_2C = true;
                        m_unk_2D = true;
                        m_unk_30 = glitch::core::vector2d<int>(static_cast<int>(m_unk_14), static_cast<int>(-m_unk_18));
                    } else if (static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_componentWeapon->m_unk_4 != WEAPON_TYPE_MELEE) {
                        if (player->WasSprinting() && MpManager::GetInstance()->IsMultiplayerGame()) {
                            m_unk_14 = 0.0f;
                            m_unk_18 = 0.0f;
                        }
                        m_unk_2C = true;
                    }
                } else if (CGameSettings::GetInstance()->m_unk_6D) {
                    if (m_unk_14 != 0.0f || m_unk_18 != 0.0f) {
                        if (!CBulletTime::GetInstance()->IsActive() ||
                            (player->m_unk_180 == PLAYER_ROLL && static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_componentWeapon->m_unk_4 != WEAPON_TYPE_MELEE))
                            m_unk_2C = true;
                        m_unk_2D = true;
                        m_unk_30 = glitch::core::vector2d<int>(static_cast<int>(m_unk_14), static_cast<int>(-m_unk_18));
                    } else if (static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_componentWeapon->m_unk_4 != WEAPON_TYPE_MELEE) {
                        m_unk_2C = true;
                    }
                }
            } else if (event->m_control == GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_53C) && m_controlEnabled[CONTROL_MELEE]) {
                if (pressed)
                    CLevel::GetLevel()->GetPlayerComponent()->MeleeAttack();
            } else if (event->m_control == GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_540) && m_controlEnabled[CONTROL_SPRINT]) {
                if (!CLevel::GetLevel()->m_unk_71) {
                    if (pressed)
                        player->SetSprinting(true, false);
                    else
                        player->SetSprinting(false, false);
                }
            } else if (event->m_control == GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_544) && m_controlEnabled[CONTROL_CROUCH]) {
                if (pressed || CGameSettings::GetInstance()->m_unk_6C)
                    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ToggleCrouching();
            } else if (event->m_control == GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_548) && m_controlEnabled[CONTROL_INTERACT]) {
                if (pressed) {
                    CLevel::GetLevel()->m_pickupManager.PickUpLastClosestWeapon();
                    m_unk_F1 = true;
                    if (CMinigameControls::GetInstance()->started() && CMinigameControls::GetInstance()->m_unk_4C == MINIGAME_CRANE)
                        CMinigameControls::GetInstance()->LowerCrane();
                } else {
                    m_unk_F1 = false;
                }
            } else if (event->m_control == GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_54C) && m_controlEnabled[CONTROL_PREVIOUS_WEAPON]) {
                if (pressed)
                    static_cast<WeaponSwitcher *>(static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())->SwitchToPreviousWeapon();
            } else if (event->m_control == GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_550) && m_controlEnabled[CONTROL_NEXT_WEAPON]) {
                if (pressed)
                    static_cast<WeaponSwitcher *>(static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetWeaponSwitcher())->SwitchToNextWeapon();
            } else if (event->m_control == GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_564) && m_controlEnabled[CONTROL_MENU]) {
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
    } else if (event->m_value == 1.0f) {
        if (event->m_control == GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_548)) {
            if (CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic() &&
                !Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_INGAME_MENU) && CLevel::GetLevel()->m_unk_18C) {
                CLevel::GetLevel()->SkipCinematic();
                VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            }
        } else if (event->m_control == GetGamepadButton(CGameSettings::GetInstance(), CGameSettings::GetInstance()->m_unk_564) && event->m_value == 1.0f) {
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
    m_componentLevelPool = CLevel::GetLevel()->m_gameObjectManager->GetComponentTemplateFromObject(13580, 35);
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
