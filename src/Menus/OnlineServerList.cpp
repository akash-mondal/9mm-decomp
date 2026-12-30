#include "Menus/OnlineServerList.h"
#include "game/MenuWidget.h"
#include "functions.h"
#include "globals.h"
#include "game/MenuState.h"
#include "game/SEventInfo.h"

void Menus::OnlineServerList::FocusUpperControl()
{
}

bool Menus::OnlineServerList::Notify(const MenuWidget *menuWidget, int value)
{
    return 1;
}

void Menus::OnlineServerList::FocusLowerControl()
{
}

Menus::OnlineServerList::~OnlineServerList()
{
}

void Menus::OnlineServerList::FocusLeftControl()
{
    int number = m_unk_A4;
    do {
        number -= 1;
        if (number <= -1) {
            number = 2;
        }
        if (number == m_unk_A4) {
            return;
        }
    } while (reinterpret_cast<int *>(m_unk_5C[number])[1] == 1);
    FocusButton(number);
}

void Menus::OnlineServerList::HandleMouseMoveEvent(const SEventInfo &eventInfo)
{
    if (eventInfo.m_weaponSwitcher->m_unk_C != 0xe && eventInfo.m_unk_20 != 0x1fe && eventInfo.m_unk_20 != 0x1ff) {
        reinterpret_cast<MenuState *>(this)->MenuState::HandleMouseMoveEvent(eventInfo);
    }
}

void Menus::OnlineServerList::FocusRightControl()
{
    int i = m_unk_A4;
    do {
        i += 1;
        if (i >= 3) {
            i = 0;
        }
        if (i == m_unk_A4) {
            return;
        }
    } while (reinterpret_cast<int *>(m_unk_5C[i])[1] == 1);
    FocusButton(i);
}
