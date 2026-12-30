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
#include "game/EvKeyboard.h"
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

gxGameState *CurrentGameState()
{
    return Application::GetInstance()->m_gxStateStack.CurrentState();
}

PlayerComponent *CurrentPlayer()
{
    return CLevel::GetLevel()->GetPlayerComponent();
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

void HandleLineInput(const char *inputName, const char *direction, bool checkCompleted)
{
    AssertMinigameControls();
    if (!CMinigameControls::Singleton->started())
        return;

    AssertMinigameControls();
    if (CMinigameControls::Singleton->m_unk_10 != inputName)
        return;

    AssertMinigameControls();
    if (direction) {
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

void HandleMenuKeys(const EvKeyboard *event)
{
    if (!event->m_pressed)
        return;

    int key = event->m_keycode;
    if (key == 3 || key == 0xd) {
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

    if (key == 0x1b)
        OpenIngameMenu();
}

bool CurrentWeaponIsMelee()
{
    CWeaponComponent *weapon = static_cast<CWeaponComponent *>(
        CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent());
    return weapon->m_componentWeapon->m_unk_4 == 5;
}

} // namespace

void CPlayerControl::HandleKeyboardInput(const EvKeyboard *event)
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

    if (!CurrentGameState()->isKindOf(1)) {
        HandleMenuKeys(event);
        return;
    }

    if (CurrentPlayer()->IsWatchingCinematic()) {
        if (!CurrentPlayer()->IsWatchingCinematic()) {
            HandleMenuKeys(event);
            return;
        }
        AssertMinigameControls();
        if (!CMinigameControls::Singleton->started()) {
            HandleMenuKeys(event);
            return;
        }
    }

    int key = event->m_keycode;
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
               "../../src/GameSettings.h");
    }
    CGameSettings *settings = CGameSettings::Singleton;

    bool left = key == settings->m_unk_520 || key == 0x25;
    bool right = key == settings->m_unk_524 || key == 0x27;
    bool up = key == settings->m_unk_518 || key == 0x26;
    bool down = key == settings->m_unk_51C || key == 0x28;

    if (left || right) {
        if (inCover)
            return;

        if (!event->m_pressed) {
            if (left && m_unk_14 < 0.0f)
                m_unk_14 = 0.0f;
            if (right && 0.0f < m_unk_14)
                m_unk_14 = 0.0f;
            StopCraneIfActive();
            return;
        }

        if (hudVisible && ((left && m_unk_FE) || (right && m_unk_FF)))
            m_unk_14 = left ? -50.0f : 50.0f;

        AssertMinigameControls();
    if (CMinigameControls::Singleton->started()) {
            AssertMinigameControls();
        if (CMinigameControls::Singleton->m_unk_4C == 2) {
                m_unk_18 = 0.0f;
                float craneX = m_unk_14;
                AssertMinigameControls();
                CMinigameControls::Singleton->moveCrane(craneX, 0.0f);
            }
        }

        if (left) {
            HandleLineInput("line", "left", false);
            IncreaseQuickTapCountdown(1);
        } else {
            HandleLineInput("line", "right", false);
            HandleLineInput("circle", 0, true);
            IncreaseQuickTapCountdown(2);
        }
        return;
    }

    if (up || down) {
        if (inCover)
            return;

        if (!event->m_pressed) {
            if (up && 0.0f < m_unk_18) {
                m_unk_18 = 0.0f;
                m_unk_1C = false;
            }
            if (down && m_unk_18 < 0.0f)
                m_unk_18 = 0.0f;
            StopCraneIfActive();
            return;
        }

        if (hudVisible && ((up && m_unk_FC) || (down && m_unk_FD)))
            m_unk_18 = up ? 50.0f : -50.0f;

        AssertMinigameControls();
    if (CMinigameControls::Singleton->started()) {
            AssertMinigameControls();
        if (CMinigameControls::Singleton->m_unk_4C == 2) {
                m_unk_14 = 0.0f;
                float craneY = -m_unk_18;
                AssertMinigameControls();
                CMinigameControls::Singleton->moveCrane(0.0f, craneY);
            }
        }

        if (up) {
            HandleLineInput("line", "up", false);
            m_unk_1C = true;
        } else {
            HandleLineInput("line", "down", false);
        }
        return;
    }

    if (!hudVisible)
        return;

    bool pressed = event->m_pressed;
    PlayerComponent *player = static_cast<PlayerComponent *>(m_unk_4->GetComponent(0x21));
    key = event->m_keycode;
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
               "../../src/GameSettings.h");
    }
    settings = CGameSettings::Singleton;

    if (key == settings->m_unk_4F0 && m_unk_F2) {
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

    if (key == settings->m_unk_4F4 && m_unk_F3) {
        if (pressed)
            CLevel::GetLevel()->m_weaponManager->RequestReloadWeapon();
        return;
    }

    if (key == settings->m_unk_4F8 && m_unk_F4) {
        if (pressed && CLevel::GetLevel()->m_weaponManager->CurrentWeaponIsSniper() &&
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

    auto applyBulletTimeSprintState = [&]() {
        if (!CBulletTime::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10,
                   "../../src/Game/Gameplay/BulletTime.h");
        }
        if (!CBulletTime::Singleton->IsActive() || player->m_unk_60 == 4) {
            m_unk_2C = true;
            return;
        }

        m_unk_2D = true;
        m_unk_30 = static_cast<int>(m_unk_14);
        m_unk_34 = -static_cast<int>(m_unk_18);
    };

    auto handleStationarySprintKey = [&]() {
        if (CurrentWeaponIsMelee())
            return;

        if (player->WasSprinting()) {
            if (!MpManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                       "../../src/MultiplayerManager/MpManager.h");
            }
            if (MpManager::Singleton->IsMultiplayerGame()) {
                if (CurrentWeaponIsMelee())
                    return;
                if (player->WasSprinting()) {
                    if (!MpManager::Singleton) {
                        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                               "../../src/MultiplayerManager/MpManager.h");
                    }
                    if (MpManager::Singleton->IsMultiplayerGame()) {
                        m_unk_14 = 0.0f;
                        m_unk_18 = 0.0f;
                        m_unk_2C = true;
                        return;
                    }
                }
            }
        }
        applyBulletTimeSprintState();
    };

    if (key == settings->m_unk_4FC && m_unk_F5 && player->m_unk_60 != 3) {
        bool stationary = m_unk_14 == 0.0f && m_unk_18 == 0.0f;
        if (pressed) {
            if (stationary) {
                handleStationarySprintKey();
            } else {
                if (player->WasSprinting()) {
                    if (!MpManager::Singleton) {
                        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                               "../../src/MultiplayerManager/MpManager.h");
                    }
                    if (MpManager::Singleton->IsMultiplayerGame()) {
                        handleStationarySprintKey();
                        return;
                    }
                }
                if (CurrentWeaponIsMelee()) {
                    handleStationarySprintKey();
                    return;
                }
                applyBulletTimeSprintState();
            }
        } else {
            if (!settings->m_unk_6D)
                return;
            if (stationary) {
                if (CurrentWeaponIsMelee())
                    return;
                m_unk_2C = true;
            } else {
                applyBulletTimeSprintState();
            }
        }
        return;
    }

    if (key == settings->m_unk_500 && m_unk_F6) {
        if (pressed)
            CurrentPlayer()->MeleeAttack();
        return;
    }

    auto handleSprintKey = [&]() {
        if (CLevel::GetLevel()->m_unk_71)
            return;

        m_unk_18 = 50.0f;
        if (pressed && player->m_unk_60 != 4) {
            if (!CBulletTime::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10,
                       "../../src/Game/Gameplay/BulletTime.h");
            }
            if (!CBulletTime::Singleton->IsActive()) {
                player->SetSprinting(true, false);
                return;
            }
        }

        player->SetSprinting(false, false);
        if (0.0f < m_unk_18 && !m_unk_1C)
            m_unk_18 = 0.0f;
    };

    if (key == settings->m_unk_504 && m_unk_F7) {
        handleSprintKey();
        return;
    }
    if (player->IsSprinting()) {
        handleSprintKey();
        return;
    }

    key = event->m_keycode;
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
               "../../src/GameSettings.h");
    }
    settings = CGameSettings::Singleton;

    if (key == settings->m_unk_508 && m_unk_F8) {
        Menus::HudState *hud = static_cast<Menus::HudState *>(
            FlashManager::GetInstance()->GetHud());
        if (!pressed) {
            if (!settings->m_unk_6C || !hud->IsCrouching())
                return;
        }
        hud->ToggleCrouching();
        return;
    }

    if (key == settings->m_unk_50C && m_unk_F9) {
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

    if (key == settings->m_unk_510 && m_unk_FA) {
        if (pressed) {
            static_cast<WeaponSwitcher *>(
                static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())
                    ->GetWeaponSwitcher())->SwitchToPreviousWeapon();
        }
        return;
    }

    if (key == settings->m_unk_514 && m_unk_FB) {
        if (pressed) {
            static_cast<WeaponSwitcher *>(
                static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())
                    ->GetWeaponSwitcher())->SwitchToNextWeapon();
        }
        return;
    }

    if (key == settings->m_unk_528 && m_unk_100 && pressed)
        OpenIngameMenu();
}
