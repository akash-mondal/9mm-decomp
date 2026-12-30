#include "Menus/IgmCustomizeControls.h"
#include "game/CGameSettings.h"
#include "game/EvKeyboard.h"

namespace Menus {

void IgmCustomizeControls::onEvent(const IEvent *event, const EventManager *)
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

void IgmCustomizeControls::SetDefaultControls()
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
