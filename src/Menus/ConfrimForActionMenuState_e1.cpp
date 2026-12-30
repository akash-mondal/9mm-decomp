#include "Menus/ConfrimForActionMenuState.h"
#include "functions.h"
#include "globals.h"
#include "game/MenuWidget.h"
#include "game/MenuState.h"

void Menus::ConfrimForActionMenuState::FocusUpperControl()
{
}

void Menus::ConfrimForActionMenuState::LevelsGained(int value, int value2, bool enabled)
{
    m_unk_D4 = value;
    m_unk_D8 = value2;
    m_unk_DC = enabled;
}

void Menus::ConfrimForActionMenuState::SetWantedItemId(int value)
{
    m_unk_CC = value;
    m_unk_D0 = -1;
}

void Menus::ConfrimForActionMenuState::FocusRightControl()
{
    MenuState::FocusLowerControl();
}

bool Menus::ConfrimForActionMenuState::Notify(const MenuWidget *menuWidget, int value)
{
    return 0;
}

void Menus::ConfrimForActionMenuState::SetWantedCashPackageId(int value)
{
    m_unk_CC = -1;
    m_unk_D0 = value;
}

void Menus::ConfrimForActionMenuState::Update()
{
    MenuState::Update();
}

void Menus::ConfrimForActionMenuState::FocusLeftControl()
{
    MenuState::FocusUpperControl();
}

void Menus::ConfrimForActionMenuState::FocusLowerControl()
{
}

Menus::ConfrimForActionMenuState::~ConfrimForActionMenuState()
{
}
