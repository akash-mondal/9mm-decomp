#include "Menus/MainMenuConfirm.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"

extern FlashEventManager *fn_0004874f();

namespace Menus {
extern int resChangetimer;
}

namespace Menus {

bool MainMenuConfirm::Notify(const MenuWidget *, int)
{
    return false;
}

void MainMenuConfirm::FocusUpperControl()
{
}

void MainMenuConfirm::FocusLowerControl()
{
}

void MainMenuConfirm::FocusRightControl()
{
    MenuState::FocusLowerControl();
}

void MainMenuConfirm::FocusLeftControl()
{
    MenuState::FocusUpperControl();
}

void MainMenuConfirm::LostFocus()
{
    m_unk_C0 = false;
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    FlashManager::GetInstance()->SetVisible("widgetMessage", false, false);
    FlashManager::GetInstance()->SetVisible("txt_message", false, false);
    m_unk_D0->SetVisible(false);
    m_unk_D4->SetVisible(false);
    m_unk_D8->SetVisible(false);
    m_unk_DC->SetVisible(false);
    fn_0004874f()->RemoveAllObjects();
    fn_0004874f()->SetHandler(0);
}

void MainMenuConfirm::GotFocus()
{
    MenuState::GotFocus();
    FlashManager::GetInstance()->SetVisible("widgetMessage", true, false);
    FlashManager::GetInstance()->SetVisible("btn_back", false, false);
    m_unk_D0->SetVisible(false);
    m_unk_D4->SetVisible(false);
    m_unk_D8->SetVisible(false);
    m_unk_DC->SetVisible(false);
    fn_0004874f()->SetHandler(this);
}

MainMenuConfirm::~MainMenuConfirm()
{
}

__attribute__((optnone)) MainMenuConfirm::MainMenuConfirm()
    : MenuState("MainMenuConfirm")
{
    m_unk_E0 = 0;
    m_unk_E4 = false;
    m_unk_C8 = false;
    resChangetimer = 0x14;
    m_unk_CC = 0;
    m_unk_90.push_back(0x15);

    m_unk_D4 = new FlashButton("btn_mm_no", 0x167, "txt_mm_no", 0x89, false, false);
    m_unk_5C.push_back(m_unk_D4);
    m_unk_D0 = new FlashButton("btn_mm_yes", 0x166, "txt_mm_yes", 0x88, false, false);
    m_unk_5C.push_back(m_unk_D0);
    m_unk_D8 = new FlashButton("btn_mm_later", 0x169, 0, -1, false, false);
    m_unk_5C.push_back(m_unk_D8);
    m_unk_DC = new FlashButton("btn_mm_ok", 0x168, "txt_mm_ok", 0x53, false, false);
    m_unk_5C.push_back(m_unk_DC);
}

}
