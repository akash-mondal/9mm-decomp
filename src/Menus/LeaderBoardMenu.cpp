#include "Menus/LeaderBoardMenu.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/FlashMultiTextButton.h"
#include "game/FlashRankTable.h"

extern "C" FlashEventManager *fn_0014df1d();

namespace Menus {

bool LeaderBoardMenu::Notify(const MenuWidget *, int)
{
    return true;
}

void LeaderBoardMenu::LostFocus()
{
    MenuState::LostFocus();
    fn_0014df1d()->RemoveAllObjects();
    fn_0014df1d()->SetHandler(0);
}

LeaderBoardMenu::~LeaderBoardMenu()
{
}

LeaderBoardMenu::LeaderBoardMenu()
    : MenuState("LeaderBoardMenu"), m_unk_C1(false), m_unk_C4(0)
{
}

}
