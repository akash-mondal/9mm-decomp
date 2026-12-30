#include "Menus/IgmCheatsMenu.h"
#include "game/MenuWidget.h"
#include "functions.h"
#include "globals.h"
#include "game/MenuState.h"

bool Menus::IgmCheatsMenu::Notify(const MenuWidget *menuWidget, int value)
{
    return 0;
}

Menus::IgmCheatsMenu::~IgmCheatsMenu()
{
}

void Menus::IgmCheatsMenu::Update()
{
    MenuState::Update();
}
