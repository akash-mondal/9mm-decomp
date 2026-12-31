#include "glitch/ps/PSConstants.h"

#include "Menus/IgmControlsMenu.h"

#include "game/Application.h"

#include "game/CGameSettings.h"

#include "game/CStrings.h"

#include "game/FlashButton.h"

#include "game/FlashEventManager.h"

#include "game/FlashManager.h"

#include "game/FlashSliderCopSt.h"

#include "game/FlashSwitchButtonCopSt.h"

#include "game/MenuWidget.h"

#include "game/VoxSoundManager.h"

#include "glitch/core/vector3d.h"

#include <cstdio>

void FLASH_DBG(int, char *, ...);

void GXCharToChar(char *, const char *, bool);

enum
{
    EVENT_SLIDE = 0,
    EVENT_CLICK = 2,

    BUTTON_INVERT = 40,
    BUTTON_CROUCH = 41,
    BUTTON_SLOWMO = 42,
    BUTTON_GAMEPAD = 43,
    BUTTON_SENSITIVITY = 44,
    BUTTON_ASSIST = 48,
    BUTTON_CUSTOMIZE = 52,
    BUTTON_DETECT_GAMEPAD = 70,
    BUTTON_BACK = 20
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
bool IgmControlsMenu::Notify(const MenuWidget *, int)
{
    return false;
}
}

namespace Menus {
void IgmControlsMenu::Update()
{
    MenuState::Update();
}
}

namespace Menus {
IgmControlsMenu::~IgmControlsMenu()
{
}
}

namespace Menus {
IgmControlsMenu::IgmControlsMenu()
    : MenuState("IgmControlsMenu")
{
    m_unk_90.push_back(8);
    FlashManager::GetInstance()->SetVisible("txt_mainmenu_HUD", false, false);

    m_unk_C4 = new FlashSwitchButtonCopSt(false, BUTTON_INVERT, "mc_invert_switchon", "mc_invert_switchoff", "mc_invert_switch_bg", "txt_invert", 744, 744, true);
    m_unk_5C.push_back(m_unk_C4);
    m_unk_C8 = new FlashSwitchButtonCopSt(false, BUTTON_ASSIST, "mc_assist_switchon", "mc_assist_switchoff", "mc_assist_switch_bg", "txt_assist", 742, 742, true);
    m_unk_5C.push_back(m_unk_C8);
    m_unk_CC = new FlashSwitchButtonCopSt(false, BUTTON_CROUCH, "mc_crouch_switchon", "mc_crouch_switchoff", "mc_crouch_switch_bg", "txt_igm_crouch", 751, 751, false);
    m_unk_5C.push_back(m_unk_CC);
    m_unk_D0 = new FlashSwitchButtonCopSt(false, BUTTON_SLOWMO, "mc_slowmo_switchon", "mc_slowmo_switchoff", "mc_slowmo_switch_bg", "txt_igm_slowmo", 1366, 1366, false);
    m_unk_5C.push_back(m_unk_D0);
    m_unk_D8 = new FlashSwitchButtonCopSt(false, BUTTON_GAMEPAD, "mc_gamepad_switchon", "mc_gamepad_switchoff", "mc_gamepad_switch_bg", "txt_igm_gamepad", 1358, 1358, true);
    m_unk_5C.push_back(m_unk_D8);
    m_flashSliderCopSt = new FlashSliderCopSt("btn_sensitivity_slider", "btn_sensitivity_slider_bg", "txt_sensitivity", BUTTON_SENSITIVITY, 0, 746);
    m_unk_5C.push_back(m_flashSliderCopSt);
    m_unk_E0 = new FlashButton("btn_customcontrols", BUTTON_CUSTOMIZE, "txt_customcontrols", 753, false, false);
    m_unk_5C.push_back(m_unk_E0);
    m_unk_D4 = new FlashButton("btn_detectgamepad", BUTTON_DETECT_GAMEPAD, "txt_detectgamepad", 1359, false, false);
    m_unk_5C.push_back(m_unk_D4);
    m_unk_E4 = new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 764, false, false);
    m_unk_5C.push_back(m_unk_E4);
}
}

namespace Menus {
void IgmControlsMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}
}

namespace Menus {
void IgmControlsMenu::SetSensitivity(int x, int y)
{
    m_flashSliderCopSt->SetPos(x, y);
    float sensitivity = m_flashSliderCopSt->FloatValue();
    if (sensitivity < 0.05f)
        sensitivity = 0.05f;
    CGameSettings::GetInstance()->m_unk_54 = sensitivity;
}
}

namespace Menus {
void IgmControlsMenu::UpdateFocusedSlider(int, int x, int y)
{
    SetSensitivity(x, y);
}
}

namespace Menus {
void IgmControlsMenu::GotFocus()
{
    MenuState::GotFocus();
    FlashManager *flash = FlashManager::GetInstance();
    FlashManager::GetInstance()->SetVisible("widgetIGM", true, false);

    char title[1024];
    GXCharToChar(title, GetString(129), true);
    flash->SetText("txt_title_controls", title, false);
    flash->SetVisible("txt_title_controls", true, false);
    GXCharToChar(m_unk_E8, GetString(1416), false);
    GXCharToChar(m_unk_2E8, GetString(1415), false);

    FlashManager::GetInstance()->SetVisible("txt_sw_crouch", false, false);
    FlashManager::GetInstance()->SetVisible("txt_sw_slowmo", false, false);
    FlashManager::GetInstance()->SetVisible("txt_sw_gamepad", false, false);

    m_unk_C4->On(CGameSettings::GetInstance()->m_unk_51);
    m_unk_C4->PrepSwitcher();
    m_unk_C8->On(CGameSettings::GetInstance()->m_unk_1F);
    m_unk_C8->PrepSwitcher();

    bool crouchToggles = CGameSettings::GetInstance()->m_unk_6C;
    m_unk_CC->On(crouchToggles);
    m_unk_CC->PrepSwitcher();
    if (crouchToggles)
        FlashManager::GetInstance()->SetText("txt_crouch_togglehold", m_unk_2E8, false);
    else
        FlashManager::GetInstance()->SetText("txt_crouch_togglehold", m_unk_E8, false);
    FlashManager::GetInstance()->SetVisible("txt_crouch_togglehold", true, false);

    bool slowmoToggles = CGameSettings::GetInstance()->m_unk_6D;
    m_unk_D0->On(slowmoToggles);
    m_unk_D0->PrepSwitcher();
    if (slowmoToggles)
        FlashManager::GetInstance()->SetText("txt_slowmo_togglehold", m_unk_2E8, false);
    else
        FlashManager::GetInstance()->SetText("txt_slowmo_togglehold", m_unk_E8, false);
    FlashManager::GetInstance()->SetVisible("txt_slowmo_togglehold", true, false);

    flash->SetVisible("txt_customcontrols", true, false);
    flash->SetVisible("txt_detectgamepad", true, false);

    m_unk_D8->On(CGameSettings::GetInstance()->m_unk_75);
    m_unk_D8->PrepSwitcher();

    int sensitivity = static_cast<int>(100.0f * CGameSettings::GetInstance()->m_unk_54);
    if (sensitivity < 5.0f)
        sensitivity = 5;
    m_flashSliderCopSt->SetValue(sensitivity);
    m_flashSliderCopSt->UpdateSliderText();
    m_flashSliderCopSt->UpdateSliderPosition();

    GetFlashEventManager()->SetHandler(this);
}
}

namespace Menus {
void IgmControlsMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_SLIDE)
    {
        if (event.m_unk_20 == BUTTON_SENSITIVITY)
        {
            SetSensitivity(event.m_unk_18, event.m_unk_1C);
            m_unk_B8 = 1;
            m_unk_C4->SetEnable(false);
            m_unk_C8->SetEnable(false);
            m_unk_CC->SetEnable(false);
            m_unk_D0->SetEnable(false);
            m_unk_D8->SetEnable(false);
            m_unk_D4->SetEnable(false);
            m_unk_E0->SetEnable(false);
            m_unk_E0->SetEnable(false);
            m_unk_E4->SetEnable(false);
            m_unk_C1 = true;
        }
    }
    else if (event.m_unk_C == EVENT_CLICK)
    {
        if (m_unk_C1)
        {
            if (event.m_unk_20 == BUTTON_SENSITIVITY)
            {
                VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                SetSensitivity(event.m_unk_18, event.m_unk_1C);
            }
            m_unk_B8 = 0;
            m_unk_BC = -1;
            m_unk_C4->SetEnable(true);
            m_unk_C8->SetEnable(true);
            m_unk_CC->SetEnable(true);
            m_unk_D0->SetEnable(true);
            m_unk_D8->SetEnable(true);
            m_unk_D4->SetEnable(true);
            m_unk_E0->SetEnable(true);
            m_unk_E0->SetEnable(true);
            m_unk_E4->SetEnable(true);
            m_unk_C1 = false;
            return;
        }

        switch (event.m_unk_20)
        {
        case BUTTON_INVERT:
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            if (!m_unk_C4->IsOn())
            {
                CGameSettings::GetInstance()->m_unk_51 = true;
                m_unk_C4->SetSwitcherText(true);
            }
            else
            {
                CGameSettings::GetInstance()->m_unk_51 = false;
                m_unk_C4->SetSwitcherText(false);
            }
            break;

        case BUTTON_ASSIST:
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            if (!m_unk_C8->IsOn())
            {
                CGameSettings::GetInstance()->m_unk_1F = true;
                m_unk_C8->SetSwitcherText(true);
            }
            else
            {
                CGameSettings::GetInstance()->m_unk_1F = false;
                m_unk_C8->SetSwitcherText(false);
            }
            break;

        case BUTTON_CROUCH:
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            if (!m_unk_CC->IsOn())
            {
                CGameSettings::GetInstance()->m_unk_6C = true;
                m_unk_CC->SetSwitcherText(true);
                FlashManager::GetInstance()->SetText("txt_crouch_togglehold", m_unk_2E8, false);
            }
            else
            {
                CGameSettings::GetInstance()->m_unk_6C = false;
                m_unk_CC->SetSwitcherText(false);
                FlashManager::GetInstance()->SetText("txt_crouch_togglehold", m_unk_E8, false);
            }
            break;

        case BUTTON_SLOWMO:
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            if (!m_unk_D0->IsOn())
            {
                CGameSettings::GetInstance()->m_unk_6D = true;
                m_unk_D0->SetSwitcherText(true);
                FlashManager::GetInstance()->SetText("txt_slowmo_togglehold", m_unk_2E8, false);
            }
            else
            {
                CGameSettings::GetInstance()->m_unk_6D = false;
                m_unk_D0->SetSwitcherText(false);
                FlashManager::GetInstance()->SetText("txt_slowmo_togglehold", m_unk_E8, false);
            }
            break;

        case BUTTON_GAMEPAD:
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            if (!m_unk_D8->IsOn())
            {
                CGameSettings::GetInstance()->m_unk_75 = true;
                m_unk_D8->SetSwitcherText(true);
            }
            else
            {
                CGameSettings::GetInstance()->m_unk_75 = false;
                m_unk_D8->SetSwitcherText(false);
            }
            break;

        case BUTTON_CUSTOMIZE:
            if (Application::GetInstance()->CanUseGamepad())
                FlashManager::GetInstance()->PushMenu("CustomizeGamepad", false);
            else
                FlashManager::GetInstance()->PushMenu("IgmCustomizeControls", false);
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            break;

        case BUTTON_DETECT_GAMEPAD:
            FlashManager::GetInstance()->PushMenu("DetectGamepad", false);
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            break;

        case BUTTON_BACK:
            VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FlashManager::GetInstance()->PopMenu(false);
            break;
        }
    }
}
}
