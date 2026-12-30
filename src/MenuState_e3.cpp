#include "game/MenuState.h"
#include "game/FlashEventableObject.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include <stdio.h>

MenuState::MenuState(const char *name)
    : MenuFX::State(name)
{
    m_unk_9C = 0;
    m_unk_A0 = false;
    m_unk_A4 = -1;
    m_unk_A8 = -1;
    m_flashEventableObject = 0;
    m_unk_B0 = -1;
    m_unk_B4 = -1;
    m_unk_B8 = false;
    m_unk_BC = -1;
    m_unk_C0 = false;
    m_eventInfo.m_unk_4 = 0;
}

void MenuState::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_weaponSwitcher->m_unk_C == 0xF)
        return;

    if (m_unk_A4 != -1) {
        if (m_unk_5C[m_unk_A4]->m_unk_8 == event.m_unk_20)
            return;

        if (m_unk_A4 != m_unk_A8 &&
            event.m_unk_20 != 0x114 &&
            event.m_unk_20 != 0x115) {
            glitch::core::vector3df soundPos(0.0f, 0.0f, 0.0f);
            if (VoxSoundManager::Singleton == 0) {
                printf("assert %s failed(%d) %s\n",
                    "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
            }
            VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);
        }

        if (m_unk_5C[m_unk_A4]->m_unk_4 == FlashEventableObject::E_STATE_8)
            m_unk_5C[m_unk_A4]->SetState(FlashEventableObject::E_STATE_0);

        m_unk_A8 = m_unk_A4;
        m_unk_A4 = -1;
    }

    int index = 0;
    bool found = false;
    std::vector<FlashEventableObject *>::iterator it = m_unk_5C.begin();
    while (m_unk_5C.end() != it) {
        FlashEventableObject *button = *it;
        ++it;
        if (button->m_unk_8 != event.m_unk_20) {
            ++index;
        } else {
            found = true;
            break;
        }
    }
    if (found) {
        m_unk_A4 = index;
        if (index != -1)
            m_unk_5C[index]->SetState(FlashEventableObject::E_STATE_8);
    }
}

bool MenuState::IsModal() const
{
    return false;
}
