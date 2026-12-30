#include "Menus/MainMenuIntroState.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"

extern FlashEventManager *fn_0004874f();

namespace Menus {

bool MainMenuIntroState::Notify(const MenuWidget *, int)
{
    return false;
}

void MainMenuIntroState::HandleEvent(const SEventInfo &event)
{
    if (!m_unk_C1) {
        if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2)
            m_eventInfo = event;

        m_eventInfo.m_unk_4 = 0;
    }
}

__attribute__((optnone)) void MainMenuIntroState::LostFocus()
{
    m_unk_C0 = false;
    fn_0004874f()->RemoveAllObjects();
    fn_0004874f()->SetHandler(0);
}

void MainMenuIntroState::Update()
{
    MenuState::Update();

    if (m_unk_C1 && !WidgetAnimationPlaying()) {
        FlashManager::GetInstance()->PopMenu(false);
        FlashManager::GetInstance()->PushMenu("MainMenu", false);
    }
}

MainMenuIntroState::~MainMenuIntroState()
{
}

__attribute__((optnone)) MainMenuIntroState::MainMenuIntroState()
    : MenuState("MMIntro")
{
    m_unk_C1 = false;
    FlashManager::GetInstance();
    m_unk_90.push_back(0);
}

}
