#include "Menus/MainMenuCustomizeControls.h"
#include "game/EvKeyboard.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "game/GlobalEventManager.h"
#include "game/VoxSoundManager.h"
#include "game/Application.h"
#include "game/CStrings.h"

void GXCharToChar(char *, const char *, bool);

namespace Menus {

void MainMenuCustomizeControls::HandleKeyboardEvent(EvKeyboard *event)
{
    if (m_unk_145 || !event->m_pressed)
        return;
    int key = event->m_keycode;
    switch (key) {
    case 13:
    case 32: {
        int focused = m_unk_A4;
        int count = (m_unk_5C.end() - m_unk_5C.begin());
        if (focused >= 0 && focused <= count - 1 && count != 0) {
            m_unk_144 = true;
            DoClickOnButton(m_unk_5C[focused]);
        }
        return;
    }
    case 27:
        if (m_flashEventableObject)
            DoClickOnButton(m_flashEventableObject);
        return;
    case 37:
    case 38:
    case 39:
    case 40:
        break;
    default:
        return;
    }
    glitch::core::vector3df position = {0.0f, 0.0f, 0.0f};
    if (!VoxSoundManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
    VoxSoundManager::Singleton->Play("sfx_tap_continue", position, 0, false);
    switch (key) {
    case 37: FocusLeftControl(); break;
    case 38: FocusUpperControl(); break;
    case 39: FocusRightControl(); break;
    case 40: FocusLowerControl(); break;
    }
}

}
