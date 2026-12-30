#include "Menus/IgmControlsMenu.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/FlashSlider.h"
#include "game/FlashSliderCopSt.h"
#include "game/FlashSwitchButton.h"
#include "game/FlashSwitchButtonCopSt.h"

extern FlashEventManager *fn_00165c01();
extern void GXCharToChar(char *dst, const char *src, bool forceAscii);

namespace Menus {

void IgmControlsMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *fm = FlashManager::GetInstance();
    FlashManager::GetInstance()->SetVisible("widgetIGM", true, false);

    char title[1024];
    CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(title, strings->m_unk_0 + strings->m_unk_4[0x204 / 4], true);
    fm->SetText("txt_title_controls", title, false);
    fm->SetVisible("txt_title_controls", true, false);

    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(&m_unk_E8, strings->m_unk_0 + strings->m_unk_4[0x1620 / 4], false);
    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(&m_unk_2E8, strings->m_unk_0 + strings->m_unk_4[0x161c / 4], false);

    FlashManager::GetInstance()->SetVisible("txt_sw_crouch", false, false);
    FlashManager::GetInstance()->SetVisible("txt_sw_slowmo", false, false);
    FlashManager::GetInstance()->SetVisible("txt_sw_gamepad", false, false);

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

    fm->SetVisible("txt_customcontrols", true, false);
    fm->SetVisible("txt_detectgamepad", true, false);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    m_unk_D8->On(CGameSettings::Singleton->m_unk_75);
    m_unk_D8->PrepSwitcher();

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

    fn_00165c01()->SetHandler(this);
}

}
