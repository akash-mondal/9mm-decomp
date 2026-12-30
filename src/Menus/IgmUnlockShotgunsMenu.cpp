#include "Menus/IgmUnlockShotgunsMenu.h"
#include <stdio.h>
#include "game/Application.h"
#include "game/CGameProgress.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"

void FormatNumber(char *, int, int, bool);
FlashEventManager *fn_0018324e();

namespace Menus {

bool IgmUnlockShotgunsMenu::Notify(const MenuWidget *, int)
{
    return true;
}

IgmUnlockShotgunsMenu::~IgmUnlockShotgunsMenu()
{
}

void IgmUnlockShotgunsMenu::FocusLowerControl()
{
    const int currentControl = m_unk_A4;
    if (m_unk_B0 == currentControl)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int currentIndex = arrow->GetCurrentMenuIndex();
    const int itemCount = arrow->GetItemCount();
    if (currentControl >= itemCount - 1)
        return;

    if (currentIndex + 1 == currentControl && currentIndex < itemCount - 2) {
        arrow->GoForward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }

    FocusButton(currentControl + 1);
}

void IgmUnlockShotgunsMenu::FocusUpperControl()
{
    const int currentControl = m_unk_A4;
    if (m_unk_B0 == currentControl)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int currentIndex = arrow->GetCurrentMenuIndex();
    if (currentControl <= 0)
        return;

    if (currentIndex - 1 == currentControl && currentIndex >= 2) {
        arrow->GoBackward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }

    FocusButton(currentControl - 1);
}

void IgmUnlockShotgunsMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_unk_20 == 0)
        return;

    if (m_unk_A4 != -1 && m_unk_5C[m_unk_A4]->m_unk_8 == event.m_unk_20)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    const int currentIndex = arrow->GetCurrentMenuIndex();

    int newIndex = 0;
    std::vector<FlashEventableObject *>::iterator it = m_unk_5C.begin();
    FlashEventableObject *entry;
    while (m_unk_5C.end() != it) {
        entry = *it;
        it += 1;
        if (entry->m_unk_8 == event.m_unk_20)
            break;
        ++newIndex;
    }

    if (newIndex != currentIndex && newIndex != currentIndex - 1 &&
        newIndex != currentIndex + 1 && newIndex != m_unk_B0)
        return;

    if (m_unk_A4 != -1) {
        FlashEventableObject *previous = m_unk_5C[m_unk_A4];
        if (previous->m_unk_8 == event.m_unk_20)
            return;
        if (previous->m_unk_4 == 8)
            previous->SetState(0);
        m_unk_A4 = -1;
    }

    m_unk_A4 = newIndex;
    if (newIndex != -1)
        m_unk_5C[newIndex]->SetState(8);
}

void IgmUnlockShotgunsMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    fn_0018324e()->RemoveAllObjects();
    fn_0018324e()->SetHandler(NULL);
}

void IgmUnlockShotgunsMenu::ShowMoney()
{
    char text[32];
    if (!CGameProgress::Singleton[0])
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27, "../../src/GameProgress.h");

    FormatNumber(text, CGameProgress::Singleton[0]->m_upgradesManager.m_unk_0, 31, true);
    FlashManager::GetInstance()->SetText("txt_credits", text, false);
}

void IgmUnlockShotgunsMenu::Update()
{
    MenuState::Update();
    if (!m_unk_C1)
        return;

    m_unk_C4 += Application::GetInstance()->m_unk_74;
    if (m_unk_C4 > 299)
        UpdateButtonPositions();
}

IgmUnlockShotgunsMenu::IgmUnlockShotgunsMenu()
    : MenuState("IgmUnlockShotgunsMenu")
    , m_unk_C1(false)
    , m_unk_C4(0)
    , m_unk_C8(199)
{
    m_unk_90.push_back(24);
    m_unk_90.push_back(13);

    MpManager *manager = MpManager::Singleton;
    if (!manager) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
               "../../src/MultiplayerManager/MpManager.h");
        manager = MpManager::Singleton;
    }

    if (manager && manager->IsMultiplayerGame())
        m_unk_90.push_back(20);
    else
        m_unk_90.push_back(19);

    InitButtons();
}

}
