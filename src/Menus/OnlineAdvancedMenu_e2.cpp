#include "Menus/OnlineAdvancedMenu.h"
#include "game/FlashEventableObject.h"

namespace Menus {

OnlineAdvancedMenu::OnlineAdvancedMenu()
    : MenuState("OnlineAdvancedMenu")
{
}

void OnlineAdvancedMenu::Update()
{
    MenuState::Update();
    if (UpdateLobbyConnectionStatus())
        return;

    if (m_unk_C8 == 1)
        ShowTexts();

    int focused = m_unk_A4;
    if (focused > -1 && focused < static_cast<int>(m_unk_5C.size())) {
        FlashEventableObject *object = m_unk_5C[focused];
        if (object->m_unk_C == 0xc) {
            m_unk_110->SetVisible(true);
            return;
        }
    }
    m_unk_110->SetVisible(false);
}

void OnlineAdvancedMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_weaponSwitcher->m_unk_C != 0xc
        && event.m_unk_20 != 0x1f0
        && event.m_unk_20 != 0x1f1)
        MenuState::HandleMouseMoveEvent(event);
}

}
