#include "Menus/IgmHelp.h"
#include "game/MenuState.h"
#include "functions.h"
#include "globals.h"

void Menus::IgmHelp::FocusUpperControl()
{
    MenuState::FocusRightControl();
}

void Menus::IgmHelp::Update()
{
    MenuState::Update();
}
