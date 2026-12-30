#include "Menus/InGameMenuState.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"

extern FlashEventManager *fn_0005468d();

namespace Menus {

bool InGameMenuState::Notify(const MenuWidget *, int)
{
    return false;
}

InGameMenuState::~InGameMenuState()
{
}

void InGameMenuState::Update()
{
    MenuState::Update();
    FlashManager::GetInstance()->SetVisible("btn_mainmenu", true, false);
}

void InGameMenuState::LostFocus()
{
    FlashManager *flash = FlashManager::GetInstance();

    MenuState::LostFocus();
    flash->SetVisible("mc_objectivesbg", false, false);
    flash->SetVisible("btn_options", false, false);
    flash->SetVisible("btn_restart", false, false);
    flash->SetVisible("btn_shop", false, false);
    flash->SetVisible("btn_maimmenu_igm", false, false);
    flash->SetVisible("btn_resume", false, false);
    flash->SetVisible("btn_igmback", false, false);
    flash->SetVisible("txt_objective", false, false);

    FlashEventManager *eventManager = fn_0005468d();
    eventManager->RemoveAllObjects();
    fn_0005468d()->SetHandler(0);
}

}
