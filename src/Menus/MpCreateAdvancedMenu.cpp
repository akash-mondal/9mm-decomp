#include "Menus/MpCreateAdvancedMenu.h"
#include "game/FlashEventManager.h"
#include "game/MpManager.h"

FlashEventManager *fn_0013b7f1();

namespace Menus {

bool MpCreateAdvancedMenu::Notify(const MenuWidget *, int)
{
    return false;
}

void MpCreateAdvancedMenu::FocusRightControl()
{
    int button;
    if (m_unk_CC == 1) {
        m_unk_C8 = m_unk_A4;
        button = m_unk_C4;
        m_unk_CC = 0;
    } else {
        m_unk_C4 = m_unk_A4;
        button = m_unk_C8;
        m_unk_CC = 1;
    }
    FocusButton(button);
}

void MpCreateAdvancedMenu::FocusLeftControl()
{
    FocusRightControl();
}

void MpCreateAdvancedMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    MenuState::HandleMouseMoveEvent(event);
    if (m_unk_A4 > 2) {
        if (m_unk_CC == 1)
            m_unk_C8 = m_unk_A8;
        m_unk_CC = 0;
    } else {
        if (m_unk_CC == 0)
            m_unk_C4 = m_unk_A8;
        m_unk_CC = 1;
    }
}

void MpCreateAdvancedMenu::Update()
{
    MenuState::Update();
}

void MpCreateAdvancedMenu::LostFocus()
{
    MenuState::LostFocus();
    fn_0013b7f1()->RemoveAllObjects();
    fn_0013b7f1()->SetHandler(0);
}

MpCreateAdvancedMenu::~MpCreateAdvancedMenu()
{
}

MpCreateAdvancedMenu::MpCreateAdvancedMenu()
    : MenuState("MpCreateGameAdvanced")
{
}

void MpCreateAdvancedMenu::FocusLowerControl()
{
    int button = m_unk_A4 + 1;
    if (m_unk_CC == 1) {
        if (button > 2)
            button = 0;
    } else if (button > 5) {
        if (!MpManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                   "../../src/MultiplayerManager/MpManager.h");
        button = MpManager::Singleton->m_unk_C == 1 ? 4 : 3;
    }
    FocusButton(button);
}

void MpCreateAdvancedMenu::FocusUpperControl()
{
    int button = m_unk_A4 - 1;
    if (m_unk_CC == 1) {
        if (button < 0)
            button = 2;
    } else {
        if (button > 2) {
            if (!MpManager::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                       "../../src/MultiplayerManager/MpManager.h");
            if (MpManager::Singleton->m_unk_C != 1 || button != 3) {
                FocusButton(button);
                return;
            }
        }
        button = 5;
    }
    FocusButton(button);
}

}
