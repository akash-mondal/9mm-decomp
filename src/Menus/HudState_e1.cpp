// Menus/HudState_e1.cpp
#include "Menus/HudState.h"
#include "game/CGameCamera.h"
#include "game/CLevel.h"
#include "game/FlashManager.h"
#include "game/PickupManager.h"
#include "game/RotateJoystick.h"
#include "game/SEventInfo.h"

void FormatNumber(char *, int, int, bool);

namespace Menus {

void HudState::SetCrosshairType(CrosshairManager::ECrosshairType type)
{
    m_crosshairManager.SetCrosshairType(type);
}

void HudState::OnCoinsEarned(int amount)
{
    m_unk_768 = 3000;
    m_unk_76C += amount;

    char text[32];
    FormatNumber(text, m_unk_76C, 31, true);
    m_unk_6F0.SetText(text, false);
    m_unk_718.SetVisible(true);
    m_unk_718.GotoFrame("fade_in", true);
}

bool HudState::Notify(const MenuWidget *widget, int id)
{
    return MenuState::Notify(widget, id);
}

void HudState::HandleRotateScreenEvent(const SEventInfo &event)
{
    if (CLevel::GetLevel()->m_gameCamera->GetCameraState() != 3) {
        if (event.m_unk_8) {
            m_rotateJoystick->AttachMoveEvent(event.m_unk_4, event.m_unk_10, event.m_unk_14);
            CLevel::GetLevel()->m_pickupManager.OnScreenPress(event.m_unk_10, event.m_unk_14);
        }

        if (event.m_unk_C == 1) {
            m_rotateJoystick->AttachMoveEvent(event.m_unk_4, event.m_unk_18, event.m_unk_1C);
        }

        if (event.m_unk_C == 2) {
            m_rotateJoystick->DettachMoveEvent(event.m_unk_4);
            CLevel::GetLevel()->m_pickupManager.OnScreenRelease(event.m_unk_18, event.m_unk_1C);
        }
    }
}

void HudState::ShowCrosshair(bool show)
{
    m_crosshairManager.ShowCrosshair(show);
}

void HudState::ShowConnectivityProblem(bool show)
{
    FlashCharacter *problem = &m_unk_474;
    problem->SetVisible(show);
    if (show) {
        problem->GotoFrame(1, true);
    }
}

void HudState::UpdateHideCheckpoint(int milliseconds)
{
    if (m_unk_CC > 0) {
        m_unk_CC -= milliseconds;
        if (m_unk_CC < 0) {
            m_unk_9A0.SetVisible(false);
            m_unk_978.SetVisible(false);
            m_unk_9C8.SetVisible(false);
            m_unk_CC = 0;
        }
    }
}

void HudState::HideQuickHint()
{
    FlashManager::GetInstance()->SetVisible("objective_anim", false, false);
    FlashManager::GetInstance()->SetText("txt_objective", "", true);
}

void HudState::HandleMouseMoveEvent(const SEventInfo &)
{
}

void HudState::HandleKeyboardEvent(EvKeyboard *)
{
}

FlashEventableObject *HudState::GetButton(int id)
{
    const int buttonId = id;
    const int buttonCount = m_unk_5C.size();
    for (int i = 0; i != buttonCount; ++i) {
        FlashEventableObject *button = m_unk_5C[i];
        if (buttonId == button->m_unk_8) {
            return button;
        }
    }
    return NULL;
}

void HudState::ForceHideCrosshair(bool hide)
{
    m_unk_B91 = hide;
}

HudRadar *HudState::GetRadar()
{
    return &m_hudRadar;
}

bool HudState::IsCrouching() const
{
    return m_isCrouching;
}

}
