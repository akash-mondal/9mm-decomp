#include "Menus/SummaryScreen.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/FlashEventManager.h"

extern FlashEventManager *fn_001ac7ab();

namespace Menus {

bool SummaryScreen::Notify(const MenuWidget *, int)
{
    return true;
}

void SummaryScreen::FocusUpperControl()
{
}

void SummaryScreen::FocusLowerControl()
{
}

void SummaryScreen::HandleMouseMoveEvent(const SEventInfo &)
{
}

void SummaryScreen::ChangePage(int direction)
{
    if (direction == 1) {
        ++m_unk_3C0;
        if (m_unk_3C0 > m_unk_3C4) {
            m_unk_3C0 = 1;
        }
    } else if (direction == -1) {
        --m_unk_3C0;
        if (m_unk_3C0 <= 0) {
            m_unk_3C0 = m_unk_3C4;
        }
    }

    ShowAchievements();
}

void SummaryScreen::LostFocus()
{
    MenuState::LostFocus();
    fn_001ac7ab()->RemoveAllObjects();
    fn_001ac7ab()->SetHandler(0);
    m_unk_3F0.SetVisible(false);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }
    CGameSettings::Singleton->m_unk_F = false;
    Application::GetInstance()->m_unk_99 = true;
}

SummaryScreen::SummaryScreen()
    : MenuState("SummaryScreen")
{
}

void SummaryScreen::FocusLeftControl()
{
    --m_unk_418;
    int index = m_unk_41C - 1;
    m_unk_41C = index;

    if (index < 0) {
        m_unk_41C = static_cast<int>(m_unk_3CC.size()) - 1;
        m_unk_418 = m_unk_41C & 3;
        m_unk_3C0 = m_unk_3C4;
        ShowAchievements();
        index = m_unk_41C;
    } else if (m_unk_418 == -1) {
        m_unk_418 = 3;
        ChangePage(-1);
        index = m_unk_3C0 * 4 - 1;
        m_unk_41C = index;
    }

    FocusAchievement(index);
}

void SummaryScreen::FocusRightControl()
{
    ++m_unk_418;
    int index = m_unk_41C + 1;
    m_unk_41C = index;

    if (index >= static_cast<int>(m_unk_3CC.size())) {
        m_unk_41C = 0;
        m_unk_418 = 0;
        m_unk_3C0 = 1;
        ShowAchievements();
        index = m_unk_41C;
    } else if (m_unk_418 == 4) {
        m_unk_418 = 0;
        ChangePage(1);
        index = m_unk_3C0 * 4 - 4;
        m_unk_41C = index;
    }

    FocusAchievement(index);
}

}
