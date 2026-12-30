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

static __attribute__((always_inline)) inline int WidgetCount(
    const std::vector<FlashEventableObject *> &widgets)
{
    unsigned int start = reinterpret_cast<unsigned int>(widgets.begin().base());
    unsigned int finish = reinterpret_cast<unsigned int>(widgets.end().base());
    return static_cast<int>(finish - start) >> 2;
}

void MainMenuCustomizeControls::HandleKeyboardEvent(EvKeyboard *event)
{
    if (m_unk_145 || !event->m_pressed)
        return;

    switch (event->m_keycode) {
    case 13:
    case 32: {
        int focused = m_unk_A4;
        if (focused < 0)
            return;
        int count = WidgetCount(m_unk_5C);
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
        break;
    case 38:
        break;
    case 39:
        break;
    case 40:
        break;
    default:
        return;
    }

    glitch::core::vector3df position = {0.0f, 0.0f, 0.0f};
    if (!VoxSoundManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
    VoxSoundManager::Singleton->Play("sfx_tap_continue", position, 0, false);

    switch (event->m_keycode) {
    case 37:
        FocusLeftControl();
        break;
    case 38:
        FocusUpperControl();
        break;
    case 39:
        FocusRightControl();
        break;
    case 40:
        FocusLowerControl();
        break;
    default:
        break;
    }
}

void MainMenuCustomizeControls::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != 2)
        return;

    int action = event.m_unk_20;
    unsigned int keyIndex = static_cast<unsigned int>(action) - 0x135;
    if (keyIndex <= 0xd) {
        glitch::core::vector3df position = {0.0f, 0.0f, 0.0f};
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_tap_continue", position, 0, false);
        m_unk_104[15] = event.m_unk_20 - 0x135;
        EnterKeyMode();
        return;
    }

    if (action == 0x143) {
        glitch::core::vector3df position = {0.0f, 0.0f, 0.0f};
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", position, 0, false);
        SetDefaultControls();
        return;
    }

    if (action > 0x143) {
        if (action > 0x145)
            return;
        glitch::core::vector3df position = {0.0f, 0.0f, 0.0f};
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", position, 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        FlashManager::GetInstance()->PushMenu("CustomizeGamepad", false);
        return;
    }

    if (action == 0x104) {
        Save();
        glitch::core::vector3df position = {0.0f, 0.0f, 0.0f};
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_back", position, 0, false);
        FlashManager::GetInstance()->PopMenu(false);
    }
}

}
