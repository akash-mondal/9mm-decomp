#include "Menus/MainMenuState.h"
#include "Menus/MainMenuConfirm.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/FlashEventableObject.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

extern FlashEventManager *fn_0004874f();

namespace Menus {

bool MainMenuState::Notify(const MenuWidget *, int)
{
    return false;
}

void MainMenuState::LostFocus()
{
    m_unk_C0 = false;
    FlashManager::GetInstance();

    for (unsigned int index = 0; index < m_unk_5C.size(); ++index)
        m_unk_5C[index]->SetState(4);

    fn_0004874f()->RemoveAllObjects();
    fn_0004874f()->SetHandler(0);
}

MainMenuState::~MainMenuState()
{
}

void MainMenuState::Update()
{
    MenuState::Update();

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }

    if (CGameSettings::Singleton->m_unk_11) {
        CGameSettings::Singleton->m_unk_11 = false;
        FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
        FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(0xe);
        FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
    }
}

void MainMenuState::FocusLeftControl()
{
    glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);

    int nextButton;
    if (m_unk_C4 == 0) {
        m_unk_E4[3] = m_unk_C8;
        m_unk_C4 = 1;
        m_unk_C8 = m_unk_E4[4];
        nextButton = m_unk_E4[m_unk_E4[4]];
    } else if (m_unk_C8 == 1) {
        m_unk_C8 = 0;
        nextButton = m_unk_E4[0];
    } else {
        int previousIndex = m_unk_C8;
        if (previousIndex == 0)
            previousIndex = 1;
        m_unk_E4[4] = previousIndex;
        m_unk_C4 = 0;
        int storedIndex = m_unk_E4[3];
        m_unk_C8 = storedIndex;
        nextButton = m_unk_CC[storedIndex];
    }

    FocusButton(nextButton);
}

void MainMenuState::FocusRightControl()
{
    glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);

    int nextButton;
    if (m_unk_C4 == 0) {
        m_unk_E4[3] = m_unk_C8;
        m_unk_C4 = 1;
        m_unk_C8 = m_unk_E4[4];
        nextButton = m_unk_E4[m_unk_E4[4]];
    } else if (m_unk_C8 == 0) {
        m_unk_C8 = 1;
        nextButton = m_unk_E4[1];
    } else {
        m_unk_E4[4] = m_unk_C8;
        m_unk_C4 = 0;
        int storedIndex = m_unk_E4[3];
        m_unk_C8 = storedIndex;
        nextButton = m_unk_CC[storedIndex];
    }

    FocusButton(nextButton);
}

void MainMenuState::FocusLowerControl()
{
    int activeButton = m_unk_A4;
    glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);

    int nextIndex = ++m_unk_C8;
    int nextButton;
    if (m_unk_C4 == 0) {
        if (nextIndex > 5) {
            if (Application::GetInstance()->ExistsSave()) {
                m_unk_C8 = 0;
                nextIndex = 0;
            } else {
                m_unk_C8 = 1;
                nextIndex = 1;
            }
        }
        nextButton = m_unk_CC[nextIndex];
    } else {
        if (nextIndex > 2) {
            m_unk_C8 = 0;
            nextIndex = 0;
        } else if (activeButton == 6) {
            m_unk_C8 = 2;
            nextIndex = 2;
        } else if (activeButton == 7) {
            m_unk_C8 = 1;
            nextIndex = 1;
        }
        nextButton = m_unk_E4[nextIndex];
    }

    FocusButton(nextButton);
}

void MainMenuState::FocusUpperControl()
{
    int activeButton = m_unk_A4;
    glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);

    int nextIndex = --m_unk_C8;
    int nextButton;
    if (m_unk_C4 == 0) {
        if (nextIndex < 0) {
            m_unk_C8 = 5;
            nextIndex = 5;
        } else if (nextIndex == 0) {
            if (!Application::GetInstance()->ExistsSave()) {
                m_unk_C8 = 5;
                nextIndex = 5;
            }
        }
        nextButton = m_unk_CC[nextIndex];
    } else {
        if (nextIndex < 0) {
            m_unk_C8 = 2;
            nextIndex = 2;
        } else if (activeButton == 8) {
            m_unk_C8 = 0;
            nextIndex = 0;
        } else if (activeButton == 7) {
            m_unk_C8 = 1;
            nextIndex = 1;
        }
        nextButton = m_unk_E4[nextIndex];
    }

    FocusButton(nextButton);
}

}
