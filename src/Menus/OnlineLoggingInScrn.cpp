#include "Menus/OnlineLoggingInScrn.h"
#include "game/MenuWidget.h"
#include "functions.h"
#include "globals.h"
#include "game/MenuState.h"

bool Menus::OnlineLoggingInScrn::Notify(const MenuWidget *menuWidget, int value)
{
    return 1;
}

void Menus::OnlineLoggingInScrn::Update()
{
    MenuState::Update();
    UpdateInternalState();
}

Menus::OnlineLoggingInScrn::~OnlineLoggingInScrn()
{
}
