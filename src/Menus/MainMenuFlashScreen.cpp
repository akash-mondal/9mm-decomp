#include "Menus/MainMenuFlashScreen.h"
#include "functions.h"
#include "globals.h"
#include "game/MenuWidget.h"
#include "game/MenuState.h"

Menus::MainMenuFlashScreen::~MainMenuFlashScreen()
{
}

void Menus::MainMenuFlashScreen::Update()
{
    MenuState::Update();
}

bool Menus::MainMenuFlashScreen::Notify(const MenuWidget *menuWidget, int value)
{
    return 0;
}
