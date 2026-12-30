#include "Menus/IgmCustomizeControls.h"
#include "game/CGameSettings.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include <stdio.h>

extern "C" FlashEventManager *fn_0009f5bd();
void GetStringForKeycode(char *, int);

namespace Menus {

bool IgmCustomizeControls::Notify(const MenuWidget *, int)
{
    return true;
}

bool IgmCustomizeControls::IsValidKeycode(int keycode) const
{
    if ((keycode >= 0x41 && keycode <= 0x5a) ||
        (keycode >= 0x30 && keycode <= 0x39)) {
        return true;
    }

    return keycode == 0x8b || keycode == 0x8c || keycode == 0x8d ||
           keycode == 0x8e || keycode == 0x10 || keycode == 0x20 ||
           keycode == 0x8f || keycode == 0x90 || keycode == 3 ||
           keycode == 0xd || keycode == 0x11 || keycode == 8 ||
           keycode == 9 || keycode == 0xa6;
}

void IgmCustomizeControls::FocusUpperControl()
{
    if ((m_unk_A4 >= 1 && m_unk_A4 <= 6) ||
        (m_unk_A4 >= 8 && m_unk_A4 <= 13)) {
        FocusButton(m_unk_A4 - 1);
        return;
    }

    if (m_unk_A4 == 0 || m_unk_A4 == 7) {
        FocusButton(14);
    } else if (m_unk_A4 == 16) {
        FocusButton(13);
    } else if (m_unk_A4 == 17) {
        FocusButton(6);
    }
}

void IgmCustomizeControls::FocusLowerControl()
{
    if ((m_unk_A4 >= 0 && m_unk_A4 <= 5) ||
        (m_unk_A4 >= 7 && m_unk_A4 <= 12)) {
        FocusButton(m_unk_A4 + 1);
    } else if (m_unk_A4 == 6) {
        FocusButton(17);
    } else if (m_unk_A4 == 13) {
        FocusButton(16);
    } else if (m_unk_A4 == 14 || m_unk_A4 == 15) {
        FocusButton(7);
    }
}

void IgmCustomizeControls::FocusRightControl()
{
    if (m_unk_A4 >= 0 && m_unk_A4 <= 6) {
        FocusButton(m_unk_A4 + 7);
    } else if (m_unk_A4 >= 7 && m_unk_A4 <= 13) {
        FocusButton(m_unk_A4 - 7);
    } else if (m_unk_A4 == 14) {
        FocusButton(15);
    } else if (m_unk_A4 == 15) {
        FocusButton(14);
    } else if (m_unk_A4 == 16) {
        FocusButton(17);
    } else if (m_unk_A4 == 17) {
        FocusButton(16);
    }
}

void IgmCustomizeControls::FocusLeftControl()
{
    FocusRightControl();
}

void IgmCustomizeControls::UpdateButtonText(int button, const char *textOverride)
{
    char text[32] = {};

    if (textOverride != 0) {
        FlashManager::GetInstance()->SetText(
            m_unk_C8[button], textOverride, false);
    } else {
        GetStringForKeycode(text, m_unk_104[button]);
        FlashManager::GetInstance()->SetText(
            m_unk_C8[button], text, false);
        FlashManager::GetInstance()->SetVisible(
            m_unk_C8[button], true, false);
    }
}

void IgmCustomizeControls::Load()
{
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }

    CGameSettings *settings = CGameSettings::Singleton;
    m_unk_104[0] = settings->m_unk_4F0;
    m_unk_104[1] = settings->m_unk_4F4;
    m_unk_104[2] = settings->m_unk_4F8;
    m_unk_104[3] = settings->m_unk_4FC;
    m_unk_104[4] = settings->m_unk_500;
    m_unk_104[5] = settings->m_unk_504;
    m_unk_104[6] = settings->m_unk_508;
    m_unk_104[7] = settings->m_unk_50C;
    m_unk_104[8] = settings->m_unk_510;
    m_unk_104[9] = settings->m_unk_514;
    m_unk_104[10] = settings->m_unk_518;
    m_unk_104[11] = settings->m_unk_51C;
    m_unk_104[12] = settings->m_unk_520;
    m_unk_104[13] = settings->m_unk_524;
    m_unk_104[14] = settings->m_unk_528;
}

void IgmCustomizeControls::Update()
{
    MenuState::Update();
}

IgmCustomizeControls::~IgmCustomizeControls()
{
}

IgmCustomizeControls::IgmCustomizeControls()
    : MenuState("IgmCustomizeControls")
{
}

void IgmCustomizeControls::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("txt_default", false, false);
    FlashManager::GetInstance()->SetVisible("btn_default", false, false);
    fn_0009f5bd()->RemoveAllObjects();
    fn_0009f5bd()->SetHandler(0);
}

void IgmCustomizeControls::Save()
{
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }

    CGameSettings *settings = CGameSettings::Singleton;
    settings->m_unk_4F0 = m_unk_104[0];
    settings->m_unk_4F4 = m_unk_104[1];
    settings->m_unk_4F8 = m_unk_104[2];
    settings->m_unk_4FC = m_unk_104[3];
    settings->m_unk_500 = m_unk_104[4];
    settings->m_unk_504 = m_unk_104[5];
    settings->m_unk_508 = m_unk_104[6];
    settings->m_unk_50C = m_unk_104[7];
    settings->m_unk_510 = m_unk_104[8];
    settings->m_unk_514 = m_unk_104[9];
    settings->m_unk_518 = m_unk_104[10];
    settings->m_unk_51C = m_unk_104[11];
    settings->m_unk_520 = m_unk_104[12];
    settings->m_unk_524 = m_unk_104[13];
    settings->m_unk_528 = m_unk_104[14];
}

}
