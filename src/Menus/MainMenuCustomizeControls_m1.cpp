#include "Menus/MainMenuCustomizeControls.h"
#include "game/EvKeyboard.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "game/GlobalEventManager.h"
#include "game/VoxSoundManager.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "glitch/core/vector3d.h"

void GXCharToChar(char *, const char *, bool);

namespace Menus {

int MainMenuCustomizeControls::ExitKeyMode()
{
    if (m_unk_104[15] != -1) {
        if (!GlobalEventManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 107,
                   "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->detach(0, this);

        for (int i = 0; i < static_cast<int>(m_unk_5C.end() - m_unk_5C.begin()); ++i) {
            if (m_unk_104[15] != i)
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_0);
        }

        m_unk_145 = false;
        m_unk_104[15] = -1;

        CStrings *strings = Application::GetInstance()->m_unk_44;
        char text[512];
        GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[1379], false);
        FlashManager::GetInstance()->SetText("txt_ck_hint", text, false, true);
        FlashManager::GetInstance()->SetVisible("txt_ck_hint", true, false);

        glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);
    }
    return 0;
}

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
