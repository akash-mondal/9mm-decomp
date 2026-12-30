#include "Menus/MainMenuHelpScrn.h"
#include "game/FlashEventManager.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

extern FlashEventManager *fn_001afbf1();
extern void fn_00443bc4(int, char *, ...);

#define GetFlashEventManager fn_001afbf1
#define FLASH_DBG fn_00443bc4

namespace Menus {

bool MainMenuHelpScrn::Notify(const MenuWidget *, int)
{
    return true;
}

void MainMenuHelpScrn::FocusLowerControl()
{
    MenuState::FocusRightControl();
}

void MainMenuHelpScrn::FocusUpperControl()
{
    MenuState::FocusRightControl();
}

void MainMenuHelpScrn::Update()
{
    MenuState::Update();
}

MainMenuHelpScrn::~MainMenuHelpScrn()
{
}

void MainMenuHelpScrn::LostFocus()
{
    MenuState::LostFocus();
    m_unk_5C[2]->SetState(4);
    fn_001afbf1()->RemoveAllObjects();
    fn_001afbf1()->SetHandler(0);
}

void MainMenuHelpScrn::GoBackward()
{
    if (m_unk_118.empty()) {
        return;
    }

    if (m_unk_114 == 0) {
        m_unk_114 = m_unk_118.size();
    }
    --m_unk_114;
    DisplayHelpMessage(m_unk_114);
}

void MainMenuHelpScrn::FocusLeftControl()
{
    GoBackward();
    FLASH_DBG(8, "BTN_HELP_ARROW_BACK, SCREEN %d", m_unk_114);

    glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
    if (VoxSoundManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);
    FocusButton(1);
}

void MainMenuHelpScrn::GoForward()
{
    if (m_unk_118.empty()) {
        return;
    }

    if (m_unk_114 == static_cast<int>(m_unk_118.size()) - 1) {
        m_unk_114 = 0;
    } else {
        ++m_unk_114;
    }
    DisplayHelpMessage(m_unk_114);
}

void MainMenuHelpScrn::FocusRightControl()
{
    GoForward();
    FLASH_DBG(8, "BTN_HELP_ARROW_FRONT, SCREEN %d", m_unk_114);

    glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
    if (VoxSoundManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);
    FocusButton(0);
}

void MainMenuHelpScrn::GotFocus()
{
    MenuState::GotFocus();
    m_unk_C4.SetVisible(true);
    m_unk_EC.SetVisible(true);
    DisplayHelpMessage(m_unk_114);
    m_unk_5C[2]->SetState(1);
    m_unk_5C[2]->SetState(0);

    FlashManager *flashManager = FlashManager::GetInstance();
    flashManager->SetVisible("mc_lines", false, false);
    flashManager->SetVisible("mc_eagle", false, false);
    flashManager->SetVisible("mc_circle", false, false);
    fn_001afbf1()->SetHandler(this);
    FocusButton(2);
}

MainMenuHelpScrn::MainMenuHelpScrn()
    : MenuState("MainMenuHelpScrn")
{
}

}
