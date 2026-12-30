#include "Menus/MainMenuFirstTimeIntroState.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"

extern FlashEventManager *fn_001ab4eb();

namespace Menus {

MainMenuFirstTimeIntroState::~MainMenuFirstTimeIntroState()
{
}

__attribute__((optnone)) MainMenuFirstTimeIntroState::MainMenuFirstTimeIntroState()
    : MenuState("MMIntroFirstTime")
{
    m_unk_C1 = false;
    FlashManager *flashManager = FlashManager::GetInstance();
    m_unk_90.push_back(0x1e);
    flashManager->m_unk_1F0 = 0;
}

bool MainMenuFirstTimeIntroState::Notify(const MenuWidget *, int)
{
    return false;
}

void MainMenuFirstTimeIntroState::HandleEvent(const SEventInfo &event)
{
    if (!m_unk_C1) {
        if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2)
            m_eventInfo = event;

        m_eventInfo.m_unk_4 = 0;
    }
}

void MainMenuFirstTimeIntroState::LostFocus()
{
    MenuState::LostFocus();
    fn_001ab4eb()->RemoveAllObjects();
    fn_001ab4eb()->SetHandler(0);
}

void MainMenuFirstTimeIntroState::Update()
{
    MenuState::Update();

    if (m_unk_C1 && !WidgetAnimationPlaying()) {
        FlashManager::GetInstance()->PopMenu(false);
        FlashManager::GetInstance()->PushMenu("MainMenu", false);
    }
}

}
