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

static CGameSettings *GetGameSettings()
{
    if (CGameSettings::Singleton == 0) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
                    "../../src/GameSettings.h");
    }
    return CGameSettings::Singleton;
}

static const char *GetStringByOffset(int offset)
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    const int *basePtr = reinterpret_cast<const int *>(strings);
    return reinterpret_cast<const char *>(
        basePtr[0] + *reinterpret_cast<const int *>(basePtr[1] + offset));
}

namespace Menus {

void IgmControlsMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *fm = FlashManager::GetInstance();
    FlashManager::GetInstance()->SetVisible("widgetIGM", true, false);

    char title[1024];
    GXCharToChar(title, GetStringByOffset(0x204), true);
    fm->SetText("txt_title_controls", title, false);
    fm->SetVisible("txt_title_controls", true, false);

    GXCharToChar(&m_unk_E8, GetStringByOffset(0x1620), false);
    GXCharToChar(&m_unk_2E8, GetStringByOffset(0x161c), false);

    FlashManager::GetInstance()->SetVisible("txt_sw_crouch", false, false);
    FlashManager::GetInstance()->SetVisible("txt_sw_slowmo", false, false);
    FlashManager::GetInstance()->SetVisible("txt_sw_gamepad", false, false);

    m_unk_C4->On(GetGameSettings()->m_unk_51);
    m_unk_C4->PrepSwitcher();

    m_unk_C8->On(GetGameSettings()->m_unk_1F);
    m_unk_C8->PrepSwitcher();

    bool crouchToggle = GetGameSettings()->m_unk_6C;
    m_unk_CC->On(crouchToggle);
    m_unk_CC->PrepSwitcher();
    FlashManager::GetInstance()->SetText("txt_crouch_togglehold",
                                         crouchToggle ? &m_unk_2E8 : &m_unk_E8, false);
    FlashManager::GetInstance()->SetVisible("txt_crouch_togglehold", true, false);

    bool slowmoToggle = GetGameSettings()->m_unk_6D;
    m_unk_D0->On(slowmoToggle);
    m_unk_D0->PrepSwitcher();
    FlashManager::GetInstance()->SetText("txt_slowmo_togglehold",
                                         slowmoToggle ? &m_unk_2E8 : &m_unk_E8, false);
    FlashManager::GetInstance()->SetVisible("txt_slowmo_togglehold", true, false);

    fm->SetVisible("txt_customcontrols", true, false);
    fm->SetVisible("txt_detectgamepad", true, false);

    m_unk_D8->On(GetGameSettings()->m_unk_75);
    m_unk_D8->PrepSwitcher();

    int sensitivity = static_cast<int>(100.0f * GetGameSettings()->m_unk_54);
    if (static_cast<float>(sensitivity) < 5.0f) {
        sensitivity = 5;
    }
    m_flashSliderCopSt->SetValue(sensitivity);
    m_flashSliderCopSt->UpdateSliderText();
    m_flashSliderCopSt->UpdateSliderPosition();

    fn_00165c01()->SetHandler(this);
}

}
