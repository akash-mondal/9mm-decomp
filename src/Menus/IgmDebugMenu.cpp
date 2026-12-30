#include "Menus/IgmDebugMenu.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"

extern FlashEventManager *fn_0005468d();

namespace Menus {

void IgmDebugMenu::LostFocus()
{
    MenuState::LostFocus();

    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    FlashManager::GetInstance()->SetVisible("mc_objectivesbg", false, false);
    fn_0005468d()->RemoveAllObjects();
    fn_0005468d()->SetHandler(NULL);
}

IgmDebugMenu::~IgmDebugMenu()
{
}

void IgmDebugMenu::Update()
{
    MenuState::Update();
}

bool IgmDebugMenu::Notify(const MenuWidget *widget, int value)
{
    return false;
}

}
