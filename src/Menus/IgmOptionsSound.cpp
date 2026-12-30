#include "Menus/IgmOptionsSound.h"
#include "game/MenuState.h"
#include "game/MenuWidget.h"
#include "functions.h"
#include "globals.h"

void Menus::IgmOptionsSound::Update()
{
    MenuState::Update();
}

bool Menus::IgmOptionsSound::Notify(const MenuWidget *menuWidget, int value)
{
    return 1;
}

Menus::IgmOptionsSound::~IgmOptionsSound()
{
}
