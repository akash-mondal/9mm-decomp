#include "Menus/MainMenuControls.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/FlashSliderCopSt.h"
#include "game/FlashSwitchButtonCopSt.h"

extern void GXCharToChar(char *, const char *, bool);

static __attribute__((noinline)) FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

namespace Menus {

__attribute__((optnone)) MainMenuControls::MainMenuControls()
    : MenuState("MainMenuControls")
{
    m_unk_90.push_back(0xf);

    m_unk_C4 = new FlashSwitchButtonCopSt(
        false, 0x130, "mc_invert_switchon", "mc_invert_switchoff",
        "mc_invert_switch_bg", "txt_invert", 0x2e8, 0x2e8, true);
    m_unk_5C.push_back(m_unk_C4);

    m_unk_C8 = new FlashSwitchButtonCopSt(
        false, 0x163, "mc_assist_switchon", "mc_assist_switchoff",
        "mc_assist_switch_bg", "txt_assist", 0x2e6, 0x2e6, true);
    m_unk_5C.push_back(m_unk_C8);

    m_unk_CC = new FlashSwitchButtonCopSt(
        false, 0x131, "mc_crouch_switchon", "mc_crouch_switchoff",
        "mc_crouch_switch_bg", "txt_sw_crouch", 0x2ef, 0x2ef, false);
    m_unk_5C.push_back(m_unk_CC);

    m_unk_D0 = new FlashSwitchButtonCopSt(
        false, 0x132, "mc_slowmo_switchon", "mc_slowmo_switchoff",
        "mc_slowmo_switch_bg", "txt_sw_slowmo", 0x556, 0x556, false);
    m_unk_5C.push_back(m_unk_D0);

    m_unk_DC = new FlashSwitchButtonCopSt(
        false, 0x133, "mc_gamepad_switchon", "mc_gamepad_switchoff",
        "mc_gamepad_switch_bg", "txt_sw_gamepad", 0x54e, 0x54e, true);
    m_unk_5C.push_back(m_unk_DC);

    m_flashSliderCopSt = new FlashSliderCopSt(
        "btn_sensitivity_slider", "btn_sensitivity_slider_bg",
        "txt_sensitivity", 0x154, 0, 0x2ea);
    m_unk_5C.push_back(m_flashSliderCopSt);

    m_unk_D4 = new FlashButton(
        "btn_customcontrols", 0x134, "txt_customcontrols", 0x2f1, false, false);
    m_unk_5C.push_back(m_unk_D4);

    m_unk_D8 = new FlashButton(
        "btn_detectgamepad", 0x146, "txt_detectgamepad", 0x54f, false, false);
    m_unk_5C.push_back(m_unk_D8);

    m_unk_E4 = new FlashButton("btn_back", 0x104, "txt_back", 0x54, false, false);
    m_unk_5C.push_back(m_unk_E4);
}

__attribute__((optnone)) void MainMenuControls::GotFocus()
{
    MenuState::GotFocus();

    char title[128];
    CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(title, strings->m_unk_0 + strings->m_unk_4[0x204 / 4], false);
    FlashManager::GetInstance()->SetText("txt_title_controls", title, false);
    FlashManager::GetInstance()->SetVisible("txt_title_controls", true, false);

    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(&m_unk_E8, strings->m_unk_0 + strings->m_unk_4[0x1620 / 4], false);
    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(&m_unk_2E8, strings->m_unk_0 + strings->m_unk_4[0x161c / 4], false);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    m_unk_C4->On(CGameSettings::Singleton->m_unk_51);
    m_unk_C4->PrepSwitcher();

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    m_unk_C8->On(CGameSettings::Singleton->m_unk_1F);
    m_unk_C8->PrepSwitcher();

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    bool crouchToggle = CGameSettings::Singleton->m_unk_6C;
    m_unk_CC->On(crouchToggle);
    m_unk_CC->PrepSwitcher();
    if (crouchToggle) {
        FlashManager::GetInstance()->SetText("txt_crouch_togglehold", &m_unk_2E8, false);
    } else {
        FlashManager::GetInstance()->SetText("txt_crouch_togglehold", &m_unk_E8, false);
    }
    FlashManager::GetInstance()->SetVisible("txt_crouch_togglehold", true, false);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    bool slowmoToggle = CGameSettings::Singleton->m_unk_6D;
    m_unk_D0->On(slowmoToggle);
    m_unk_D0->PrepSwitcher();
    if (slowmoToggle) {
        FlashManager::GetInstance()->SetText("txt_slowmo_togglehold", &m_unk_2E8, false);
    } else {
        FlashManager::GetInstance()->SetText("txt_slowmo_togglehold", &m_unk_E8, false);
    }
    FlashManager::GetInstance()->SetVisible("txt_slowmo_togglehold", true, false);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    m_unk_DC->On(CGameSettings::Singleton->m_unk_75);
    m_unk_DC->PrepSwitcher();

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    int sensitivity = static_cast<int>(100.0f * CGameSettings::Singleton->m_unk_54);
    if (static_cast<float>(sensitivity) < 5.0f) {
        sensitivity = 5;
    }
    m_flashSliderCopSt->SetValue(sensitivity);
    m_flashSliderCopSt->UpdateSliderText();
    m_flashSliderCopSt->UpdateSliderPosition();

    FlashEventManager *manager = GetFlashEventManager();
    (void)manager;
}

}
