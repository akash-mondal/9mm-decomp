#include "Menus/MainMenuCustomizeControls.h"
#include "game/CGameSettings.h"
#include "game/EvKeyboard.h"

namespace Menus {

void MainMenuCustomizeControls::Save()
{
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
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

void MainMenuCustomizeControls::onEvent(const IEvent *event,
                                         const EventManager *)
{
    unsigned int index = static_cast<unsigned int>(m_unk_104[15]);
    if (index >= 14)
        return;

    if (m_unk_144) {
        m_unk_144 = false;
        return;
    }

    const EvKeyboard *keyboard = static_cast<const EvKeyboard *>(event);
    if (keyboard->m_pressed)
        return;

    int keycode = keyboard->m_keycode;
    if (IsValidKeycode(keycode)) {
        m_unk_104[index] = keycode;
        UpdateButtonText(index, NULL);

        int selectedIndex = m_unk_104[15];
        int selectedKey = m_unk_104[selectedIndex];
        for (int entry = 0; entry < 14; ++entry) {
            if (entry != selectedIndex && m_unk_104[entry] == selectedKey) {
                m_unk_104[entry] = -1;
                UpdateButtonText(entry, "???");
                ExitKeyMode();
                return;
            }
        }
    } else {
        if (keycode != 27)
            return;
        UpdateButtonText(index, NULL);
    }

    ExitKeyMode();
}

void MainMenuCustomizeControls::SetDefaultControls()
{
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
               "../../src/GameSettings.h");
    }

    CGameSettings::Singleton->SetDefaultKeyboardControls();
    Load();
    UpdateButtonText(0, NULL);
    for (int index = 1; index < 14; ++index)
        UpdateButtonText(index, NULL);

    m_unk_145 = false;
    m_unk_104[15] = -1;
}

}
