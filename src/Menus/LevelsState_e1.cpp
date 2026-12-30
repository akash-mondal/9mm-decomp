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
