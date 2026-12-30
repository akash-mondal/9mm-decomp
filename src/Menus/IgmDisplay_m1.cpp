#include "Menus/IgmDisplay.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/FlashSliderCopSt.h"
#include "game/FlashSwitchButtonCopSt.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

extern void GXCharToChar(char*, const char*, bool);
extern int S_GetTime();
extern FlashEventManager* fn_0009d69b();
extern bool* g_00514950;
extern bool g_00514938;

static inline VoxSoundManager* GetVoxSoundManager()
{
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
    }
    return VoxSoundManager::Singleton;
}

namespace Menus {

int IgmDisplay::GotFocus()
{
    MenuState::GotFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", true, false);

    char buffer[128];
    CStrings* strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(buffer, strings->m_unk_0 + strings->m_unk_4[0x1540 / 4], false);
    FlashManager::GetInstance()->SetText("txt_title_display", buffer, false);
    FlashManager::GetInstance()->SetVisible("txt_title_display", true, false);

    if (Application::GetInstance()->m_unk_B7) {
        strings = Application::GetInstance()->m_unk_44;
        GXCharToChar(buffer, strings->m_unk_0 + strings->m_unk_4[0x1534 / 4], false);
        FlashManager::GetInstance()->SetText("txt_brightness_label", buffer, false);
        FlashManager::GetInstance()->SetVisible("txt_brightness_label", true, false);
    } else {
        m_flashSliderCopSt->SetState(4);
        FlashManager::GetInstance()->SetVisible("txt_brightness_label", false, false);
        FlashManager::GetInstance()->SetVisible("btn_brightness_slider", false, false);
        FlashManager::GetInstance()->SetVisible("btn_brightness_slider_bg", false, false);
    }

    m_flashSwitchButtonCopSt->On(*g_00514950);
    m_flashSwitchButtonCopSt->PrepSwitcher();

    if (Application::GetInstance()->m_unk_B7) {
        if (!CGameSettings::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
        }
        m_flashSliderCopSt->SetValue(static_cast<int>(100.0f * CGameSettings::Singleton->m_unk_70));
        m_flashSliderCopSt->UpdateSliderText();
        m_flashSliderCopSt->UpdateSliderPosition();
    }

    m_unk_D4 = S_GetTime();
    fn_0009d69b()->SetHandler(this);
    return 0;
}

int IgmDisplay::HandleEvent(const SEventInfo& event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2) {
        m_eventInfo = event;
    }
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == 0) {
        if (event.m_unk_20 != 0x1b) {
            return 0;
        }
        if (event.m_weaponSwitcher->m_unk_C == 10) {
            SetBrightness(event.m_unk_18, event.m_unk_1C);
        }
        if (m_unk_D0) {
            return 0;
        }
        m_unk_D0 = true;
        m_flashButton->SetEnable(false);
        m_unk_B8 = true;
        return 0;
    }

    if (event.m_unk_C != 2) {
        return 0;
    }

    if (m_unk_D0) {
        m_unk_D0 = false;
        m_flashButton->SetEnable(true);
        m_unk_B8 = false;
        m_unk_BC = -1;
        if (event.m_unk_20 == 0x1b) {
            glitch::core::vector3df pos = { 0.0f, 0.0f, 0.0f };
            GetVoxSoundManager()->Play("sfx_menu_confirm", pos, 0, false);
            SetBrightness(event.m_unk_18, event.m_unk_1C);
        }
        return 0;
    }

    if (event.m_unk_20 == 0x14) {
        glitch::core::vector3df pos = { 0.0f, 0.0f, 0.0f };
        GetVoxSoundManager()->Play("sfx_dealer_int_wrong_answer", pos, 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        return 0;
    }

    if (event.m_unk_20 == 0x1c) {
        glitch::core::vector3df pos = { 0.0f, 0.0f, 0.0f };
        GetVoxSoundManager()->Play("sfx_menu_confirm", pos, 0, false);
        int now = S_GetTime();
        if (now - m_unk_D4 > 650) {
            m_unk_D4 = now;
            g_00514938 = true;
        }
    }

    return 0;
}

}
