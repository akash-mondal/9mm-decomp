#include "Menus/MainMenuFirstTimeState.h"
#include "game/MenuWidget.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameSettings.h"
#include "game/FlashManager.h"
#include "game/MenuState.h"

bool Menus::MainMenuFirstTimeState::Notify(const MenuWidget *menuWidget, int value)
{
    return 0;
}

Menus::MainMenuFirstTimeState::~MainMenuFirstTimeState()
{
}

void Menus::MainMenuFirstTimeState::Update()
{
    if (!m_unk_C2) {
        if (!WidgetAnimationPlaying()) {
            m_unk_C2 = 1;
        }
    }
    MenuState::Update();
    CGameSettings *gameSettings = CGameSettings::GetInstance();
    if (gameSettings->m_unk_11) {
        gameSettings->m_unk_11 = 0;
        FlashManager::GetInstance()->PushMenu("MainMenuConfirm", 0);
        FlashManager *flashManager = FlashManager::GetInstance();
        flashManager->ConfirmForActionMainMenu()->SetConfirmActionType(0xe);
        FlashManager *flashManager2 = FlashManager::GetInstance();
        flashManager2->ConfirmForActionMainMenu()->ShowConfirmText();
    }
}
