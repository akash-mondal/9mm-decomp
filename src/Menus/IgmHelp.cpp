#include "Menus/IgmHelp.h"
#include "game/MenuState.h"
#include "functions.h"
#include "globals.h"
#include "game/MenuWidget.h"

void Menus::IgmHelp::FocusUpperControl()
{
    MenuState::FocusRightControl();
}

void Menus::IgmHelp::Update()
{
    MenuState::Update();
}

void Menus::IgmHelp::FocusLowerControl()
{
    MenuState::FocusLeftControl();
}

bool Menus::IgmHelp::Notify(const MenuWidget *menuWidget, int value)
{
    return 1;
}

Menus::IgmHelp::~IgmHelp()
{
}
