// Game/Core/Components/Player/PlayerControl.cpp
#include "game/CPlayerControl.h"
#include "game/Application.h"
#include "game/CBulletTime.h"
#include "game/CGesture.h"
#include "game/CComponentWeapon.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/CMinigameControls.h"
#include "game/CWeaponComponent.h"
#include "game/CWeaponManager.h"
#include "game/EvJoystick.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "game/FlashEventManager.h"
#include "game/MpManager.h"
#include "game/PickupManager.h"
#include "game/PlayerComponent.h"
#include "game/QuickTapMinigame.h"
#include "game/VoxSoundManager.h"
#include "game/WeaponSwitcher.h"
#include "game/gxGameState.h"
#include "glitch/core/vector3d.h"
#include "Menus/HudState.h"
#include "game/MinigameArea.h"

#include <cstdio>
#include <string>

extern FlashEventManager *fn_0017768d();
extern CGesture *g_00514964;

namespace {

enum {
    JOY_LEFT_STICK_X = 0x14,
    JOY_LEFT_STICK_Y = 0x15,
    JOY_RIGHT_STICK_X = 0x16,
    JOY_RIGHT_STICK_Y = 0x17,
};

gxGameState *CurrentGameState()
{
    return Application::GetInstance()->m_gxStateStack.CurrentState();
}

PlayerComponent *CurrentPlayer()
{
    return CLevel::GetLevel()->GetPlayerComponent();
}

void AssertGameSettings()
{
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
               "../../src/GameSettings.h");
    }
}

void AssertBulletTime()
{
    if (!CBulletTime::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10,
               "../../src/Game/Gameplay/BulletTime.h");
    }
}

void AssertMpManager()
{
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    }
}

void AssertMinigameControls()
{
    if (!CMinigameControls::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x12,
               "../../src/Game/Gameplay/MinigameControls.h");
    }
}

void AssertQuickTapMinigame()
{
    if (!QuickTapMinigame::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x12,
               "../../src/Game/Gameplay/QuickTapMinigame.h");
    }
}

void HideMinigameArea()
{
    static_cast<MinigameArea *>(fn_0017768d()->GetObject(6))->HideAll();
}

// The joystick control that the gamepad sends for a mapped button.
int GamepadControlFor(const CGameSettings *settings, int button)
{
    return settings->m_unk_7C[settings->m_unk_78 * 0x10 + button + 0x2d];
}

void HandleLineInput(const char *inputName, const char *direction, bool checkCompleted)
{
    AssertMinigameControls();
    if (!CMinigameControls::Singleton->started())
        return;

    AssertMinigameControls();
    if (CMinigameControls::Singleton->m_unk_10 != inputName)
        return;

    if (direction != 0) {
        bool matches;
        {
            std::string currentDirection(CMinigameControls::Singleton->m_unk_18);
            matches = currentDirection == direction;
        }
        if (!matches)
            return;
    }

    AssertMinigameControls();
    --CMinigameControls::Singleton->m_unk_20;

    if (!g_00514964) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xf,
               "../../src/Game/Gameplay/Gestures.h");
    }
    g_00514964->Reset();

    if (checkCompleted) {
        AssertMinigameControls();
        if (!CMinigameControls::Singleton->completed())
            return;
    }
    HideMinigameArea();
}

void IncreaseQuickTapCountdown(int direction)
{
    AssertQuickTapMinigame();
    if (QuickTapMinigame::Singleton->m_unk_10 <= 0)
        return;

    AssertQuickTapMinigame();
    QuickTapMinigame::Singleton->IncreaseButtonCountdown(direction);
}

void MoveCrane(float x, float y)
{
    AssertMinigameControls();
    if (!CMinigameControls::Singleton->started())
        return;

    AssertMinigameControls();
    if (CMinigameControls::Singleton->m_unk_4C == 2)
        CMinigameControls::Singleton->moveCrane(x, y);
}

void StopCraneIfActive()
{
    AssertMinigameControls();
    if (!CMinigameControls::Singleton->started())
        return;

    AssertMinigameControls();
    if (CMinigameControls::Singleton->m_unk_4C == 2)
        CMinigameControls::Singleton->stopCrane();
}

bool IsMainMenuFlashScreen()
{
    if (FlashManager::GetInstance()->GetCurrentMenuName() == "MainMenu")
        return false;
    if (FlashManager::GetInstance()->GetCurrentMenuName() == "MainMenuFirstTime")
        return false;
    if (FlashManager::GetInstance()->GetCurrentMenuName() != "MainMenuFlashScreen")
        return false;

    return !CurrentGameState()->isKindOf(7) &&
           !CurrentGameState()->isKindOf(0x23);
}

void OpenIngameMenu()
{
    if (!IsMainMenuFlashScreen())
        return;
    if (!CurrentGameState()->isKindOf(1))
        return;
    if (FlashManager::GetInstance()->GetCurrentMenuName() != "Hud")
        return;

    AssertMinigameControls();
    if (!CMinigameControls::Singleton->started())
        return;

    AssertMinigameControls();
    if (CMinigameControls::Singleton->m_unk_4C == 2)
        CMinigameControls::Singleton->moveCrane(0.0f, 0.0f);

    CLevel::GetLevel()->OpenIngameMenu();
}

bool CurrentWeaponIsMelee()
{
    CWeaponComponent *weapon = static_cast<CWeaponComponent *>(
        CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent());
    return weapon->m_componentWeapon->m_unk_4 == 5;
}

void HandleMenuButton(const EvJoystick *event)
{
    if (event->m_value != 1.0f)
        return;

    AssertGameSettings();
    CGameSettings *settings = CGameSettings::Singleton;

    if (event->m_control == GamepadControlFor(settings, settings->m_unk_548)) {
        if (!CurrentPlayer()->IsWatchingCinematic())
            return;
        if (CurrentGameState()->isKindOf(2))
            return;
        if (!CLevel::GetLevel()->m_unk_18C)
            return;

        CLevel::GetLevel()->SkipCinematic();
        glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_tap_continue", position, 0, false);
        return;
    }

    if (event->m_control != GamepadControlFor(settings, settings->m_unk_564))
        return;

    OpenIngameMenu();
}

} // namespace

void CPlayerControl::HandleGamepadEvent(const EvJoystick *event)
{
    if (FlashManager::GetInstance()->GetCurrentMenuName() == "InGameMenuState")
        return;

    bool inCover = CurrentPlayer()->m_unk_180 == 7;
    bool hudVisible = false;
    if (CurrentGameState()->isKindOf(1)) {
        std::string menuName = FlashManager::GetInstance()->GetCurrentMenuName();
        if (menuName == "Hud")
            hudVisible = CurrentPlayer()->m_unk_180 != 10;
    }

    bool gameplayInput = false;
    if (CurrentGameState()->isKindOf(1)) {
        if (!CurrentPlayer()->IsWatchingCinematic())
            gameplayInput = true;
        else if (CurrentPlayer()->IsWatchingCinematic()) {
            AssertMinigameControls();
            gameplayInput = CMinigameControls::Singleton->started();
        }
    }

    if (!gameplayInput) {
        HandleMenuButton(event);
        return;
    }

    switch (event->m_control) {
    case JOY_LEFT_STICK_X:
        if (inCover)
            return;
        if (hudVisible && m_unk_FE && m_unk_FF)
            m_unk_14 = 50.0f * event->m_value;

        MoveCrane(m_unk_14, m_unk_18);

        if (0.0f < event->m_value) {
            HandleLineInput("line", "right", false);
            HandleLineInput("circle", 0, true);
            IncreaseQuickTapCountdown(2);
        } else if (event->m_value < 0.0f) {
            HandleLineInput("line", "left", false);
            IncreaseQuickTapCountdown(1);
        } else {
            m_unk_14 = 0.0f;
            StopCraneIfActive();
        }
        return;

    case JOY_LEFT_STICK_Y:
        if (inCover)
            return;
        if (hudVisible && m_unk_FC && m_unk_FD)
            m_unk_18 = -50.0f * event->m_value;

        MoveCrane(m_unk_14, -m_unk_18);

        if (event->m_value < 0.0f)
            HandleLineInput("line", "up", false);
        else if (0.0f < event->m_value)
            HandleLineInput("line", "down", false);
        else {
            m_unk_18 = 0.0f;
            StopCraneIfActive();
        }
        return;

    case JOY_RIGHT_STICK_X:
        if (hudVisible)
            m_unk_148 = static_cast<int>(800.0f * event->m_value);
        return;

    case JOY_RIGHT_STICK_Y:
        if (hudVisible)
            m_unk_14C = static_cast<int>(800.0f * event->m_value);
        return;
    }

    if (!hudVisible)
        return;

    bool pressed = event->m_value == 1.0f;
    PlayerComponent *player =
        static_cast<PlayerComponent *>(m_unk_4->GetComponent(0x21));

    AssertGameSettings();
    CGameSettings *settings = CGameSettings::Singleton;
    int control = event->m_control;

    if (control == GamepadControlFor(settings, settings->m_unk_52C) && m_unk_F2) {
        if (pressed) {
            m_unk_114 = 0;
            m_unk_29 = true;
            m_unk_2A = true;
            m_unk_28 = true;
        } else {
            m_unk_29 = false;
            m_unk_2A = true;
        }
        return;
    }

    if (control == GamepadControlFor(settings, settings->m_unk_530) && m_unk_F3) {
        if (pressed)
            CLevel::GetLevel()->m_weaponManager->RequestReloadWeapon();
        return;
    }

    if (control == GamepadControlFor(settings, settings->m_unk_534) && m_unk_F4) {
        if (pressed &&
            CLevel::GetLevel()->m_weaponManager->CurrentWeaponIsSniper() &&
            !player->IsSprinting()) {
            Menus::HudState *hud = static_cast<Menus::HudState *>(
                FlashManager::GetInstance()->GetHud());
            if (CLevel::GetLevel()->m_unk_71)
                hud->SniperZoomOut();
            else
                hud->SniperZoomIn();
            return;
        }

        PlayerComponent *aimingPlayer = CurrentPlayer();
        if (aimingPlayer->IsAimingRequested())
            aimingPlayer->ResetAiming();
        else
            aimingPlayer->RequestAiming(3000);
        return;
    }

    if (control == GamepadControlFor(settings, settings->m_unk_538) && m_unk_F5) {
        bool stationary = m_unk_14 == 0.0f && m_unk_18 == 0.0f;

        auto sprintFromStandstill = [&]() {
            if (CurrentWeaponIsMelee())
                return;
            if (player->WasSprinting()) {
                AssertMpManager();
                if (MpManager::Singleton->IsMultiplayerGame()) {
                    m_unk_14 = 0.0f;
                    m_unk_18 = 0.0f;
                }
            }
            m_unk_2C = true;
        };

        if (pressed) {
            if (stationary) {
                sprintFromStandstill();
                return;
            }

            if (player->WasSprinting()) {
                AssertMpManager();
                if (MpManager::Singleton->IsMultiplayerGame()) {
                    sprintFromStandstill();
                    return;
                }
            }
            if (CurrentWeaponIsMelee()) {
                sprintFromStandstill();
                return;
            }

            AssertBulletTime();
            if (!CBulletTime::Singleton->IsActive() || player->m_unk_180 == 4)
                m_unk_2C = true;
            m_unk_2D = true;
            m_unk_30 = static_cast<int>(m_unk_14);
            m_unk_34 = -static_cast<int>(m_unk_18);
            return;
        }

        if (!settings->m_unk_6D)
            return;

        if (stationary) {
            if (CurrentWeaponIsMelee())
                return;
            m_unk_2C = true;
            return;
        }

        AssertBulletTime();
        if (CBulletTime::Singleton->IsActive()) {
            if (player->m_unk_180 == 4 && !CurrentWeaponIsMelee())
                m_unk_2C = true;
        } else {
            m_unk_2C = true;
        }
        m_unk_2D = true;
        m_unk_30 = static_cast<int>(m_unk_14);
        m_unk_34 = -static_cast<int>(m_unk_18);
        return;
    }

    if (control == GamepadControlFor(settings, settings->m_unk_53C) && m_unk_F6) {
        if (pressed)
            CurrentPlayer()->MeleeAttack();
        return;
    }

    if (control == GamepadControlFor(settings, settings->m_unk_540) && m_unk_F7) {
        if (CLevel::GetLevel()->m_unk_71)
            return;
        player->SetSprinting(pressed, false);
        return;
    }

    if (control == GamepadControlFor(settings, settings->m_unk_544) && m_unk_F8) {
        if (!pressed && !settings->m_unk_6C)
            return;

        Menus::HudState *hud = static_cast<Menus::HudState *>(
            FlashManager::GetInstance()->GetHud());
        hud->ToggleCrouching();
        return;
    }

    if (control == GamepadControlFor(settings, settings->m_unk_548) && m_unk_F9) {
        if (!pressed) {
            m_unk_F1 = false;
            return;
        }

        CLevel::GetLevel()->m_pickupManager.PickUpLastClosestWeapon();
        m_unk_F1 = true;
        AssertMinigameControls();
        if (!CMinigameControls::Singleton->started())
            return;
        AssertMinigameControls();
        if (CMinigameControls::Singleton->m_unk_4C == 2)
            CMinigameControls::Singleton->LowerCrane();
        return;
    }

    if (control == GamepadControlFor(settings, settings->m_unk_54C) && m_unk_FA) {
        if (!pressed)
            return;
        static_cast<WeaponSwitcher *>(
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())
                ->GetWeaponSwitcher())->SwitchToPreviousWeapon();
        return;
    }

    if (control == GamepadControlFor(settings, settings->m_unk_550) && m_unk_FB) {
        if (!pressed)
            return;
        static_cast<WeaponSwitcher *>(
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())
                ->GetWeaponSwitcher())->SwitchToNextWeapon();
        return;
    }

    if (control == GamepadControlFor(settings, settings->m_unk_564) && m_unk_100 && pressed)
        OpenIngameMenu();
}
