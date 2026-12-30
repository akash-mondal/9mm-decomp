#include "Menus/SelectDifficultyMenu.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"

extern FlashEventManager *fn_0004874f();

namespace Menus {

__attribute__((optnone))
SelectDifficultyMenu::SelectDifficultyMenu()
    : MenuState("SelectDifficultyMenu")
{
    m_unk_90.push_back(27);

    m_unk_C4 = new FlashButton("btn_easy", 0x106, "txt_easy", 0x422, false, false);
    m_unk_5C.push_back(m_unk_C4);
    m_unk_C8 = new FlashButton("btn_medium", 0x107, "txt_medium", 0x423, false, false);
    m_unk_5C.push_back(m_unk_C8);
    m_unk_CC = new FlashButton("btn_hard", 0x108, "txt_hard", 0x424, false, false);
    m_unk_5C.push_back(m_unk_CC);
    m_unk_D0 = new FlashButton("btn_hardcore", 0x109, "txt_hardcore", 0x4ed, false, false);
    m_unk_5C.push_back(m_unk_D0);
    m_unk_DC = new FlashButton("btn_back", 0x104, "txt_back", 0x54, false, false);
    m_unk_5C.push_back(m_unk_DC);

    m_unk_D4 = new FlashCharacter("btn_difficulty_title", false);
    m_unk_D8 = new FlashCharacter("txt_difficulty_title", false);
}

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
