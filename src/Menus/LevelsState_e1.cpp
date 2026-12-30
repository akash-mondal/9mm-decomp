#include "Menus/LevelsState.h"
#include "game/MenuWidget.h"
#include "game/MenuState.h"
#include "functions.h"
#include "globals.h"

Menus::LevelsState::~LevelsState()
{
}

void Menus::LevelsState::FocusUpperControl()
{
    MenuState::FocusRightControl();
}

bool Menus::LevelsState::Notify(const MenuWidget *menuWidget, int value)
{
    return 0;
}

void Menus::LevelsState::FocusLowerControl()
{
    MenuState::FocusRightControl();
}

void Menus::LevelsState::FocusRightControl()
{
    m_eventInfo.m_unk_C = 2;
    unsigned int number = m_unk_104 + 1;
    if (number < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_10C.end()) - reinterpret_cast<int>(&*m_unk_10C.begin())) >> 2)) {
        m_unk_104 = number;
        FocusButton(number);
    }
}

void Menus::LevelsState::FocusLeftControl()
{
    m_eventInfo.m_unk_C = 2;
    if (m_unk_104 >= 1) {
        int number = m_unk_104 - 1;
        m_unk_104 = number;
        FocusButton(number);
    }
}
