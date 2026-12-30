#include "Menus/IgmRestartMenu.h"
#include "game/MenuWidget.h"
#include "game/MenuState.h"
#include "functions.h"
#include "globals.h"

void Menus::IgmRestartMenu::Update()
{
    MenuState::Update();
}

bool Menus::IgmRestartMenu::Notify(const MenuWidget *menuWidget, int value)
{
    return 0;
}

Menus::IgmRestartMenu::~IgmRestartMenu()
{
}
