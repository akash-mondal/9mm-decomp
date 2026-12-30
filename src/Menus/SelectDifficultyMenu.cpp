#include "Menus/SelectDifficultyMenu.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"

extern FlashEventManager *fn_0004874f();

namespace Menus {

bool SelectDifficultyMenu::Notify(const MenuWidget *, int)
{
    return false;
}

void SelectDifficultyMenu::Update()
{
    MenuState::Update();
}

void SelectDifficultyMenu::LostFocus()
{
    m_unk_C0 = false;
    FlashManager::GetInstance()->SetVisible("widgetDifficulty", false, false);
    fn_0004874f()->RemoveAllObjects();
    fn_0004874f()->SetHandler(NULL);
}

SelectDifficultyMenu::~SelectDifficultyMenu()
{
}

}
