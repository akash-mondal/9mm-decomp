#include "Menus/MainMenuDisplay.h"
#include "functions.h"
#include "globals.h"
#include "game/MenuWidget.h"

Menus::MainMenuDisplay::~MainMenuDisplay()
{
}

bool Menus::MainMenuDisplay::Notify(const MenuWidget *menuWidget, int value)
{
    return 1;
}
