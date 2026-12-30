#include "Menus/MainMenuInfo.h"
#include "game/MenuWidget.h"
#include "functions.h"
#include "globals.h"
#include "game/FlashManager.h"
#include "game/MenuState.h"

bool Menus::MainMenuInfo::Notify(const MenuWidget *menuWidget, int value)
{
    return 0;
}

void Menus::MainMenuInfo::Update()
{
    MenuState::Update();
    FlashManager::GetInstance();
}

Menus::MainMenuInfo::~MainMenuInfo()
{
}
