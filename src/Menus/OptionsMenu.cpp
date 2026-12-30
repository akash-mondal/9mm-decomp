#include "Menus/OptionsMenu.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"

extern FlashEventManager *fn_0005468d();

namespace Menus {

bool OptionsMenu::Notify(const MenuWidget *, int)
{
    return false;
}

void OptionsMenu::Update()
{
    MenuState::Update();
}

OptionsMenu::~OptionsMenu()
{
}

void OptionsMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    fn_0005468d()->RemoveAllObjects();
    fn_0005468d()->SetHandler(0);
}

OptionsMenu::OptionsMenu()
    : MenuState("IgmOptions")
{
}

}
