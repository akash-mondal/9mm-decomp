#include "Menus/IgmUnlockPistolsMenu.h"
#include "game/Application.h"
#include "game/CGameProgress.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashEventableObject.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include <cstdio>

extern FlashEventManager *fn_0018324e();
void FormatNumber(char *, int, int, bool);

namespace Menus {

bool IgmUnlockPistolsMenu::Notify(const MenuWidget *, int)
{
    return true;
}

IgmUnlockPistolsMenu::~IgmUnlockPistolsMenu()
{
}

void IgmUnlockPistolsMenu::FocusLowerControl()
{
    if (m_unk_B0 == m_unk_A4)
        return;

    FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrowMenu->IsSlideingNow() || m_unk_C1)
        return;

    int currentIndex = arrowMenu->GetCurrentMenuIndex();
    int itemCount = arrowMenu->GetItemCount();
    if (m_unk_A4 >= itemCount - 1)
        return;

    if (currentIndex + 1 == m_unk_A4 && currentIndex < itemCount - 2)
    {
        arrowMenu->GoForward(-1);
        m_unk_C1 = true;
        arrowMenu->GetCurrentMenuIndex();
    }
    FocusButton(m_unk_A4 + 1);
}

void IgmUnlockPistolsMenu::FocusUpperControl()
{
    if (m_unk_B0 == m_unk_A4)
        return;

    FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrowMenu->IsSlideingNow() || m_unk_C1)
        return;

    int currentIndex = arrowMenu->GetCurrentMenuIndex();
    if (m_unk_A4 <= 0)
        return;

    if (currentIndex - 1 == m_unk_A4 && currentIndex > 1)
    {
        arrowMenu->GoBackward(-1);
        m_unk_C1 = true;
        arrowMenu->GetCurrentMenuIndex();
    }
    FocusButton(m_unk_A4 - 1);
}

void IgmUnlockPistolsMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_unk_20 == 0)
        return;

    if (m_unk_A4 != -1 && m_unk_5C[m_unk_A4]->m_unk_8 == event.m_unk_20)
        return;

    FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    int currentIndex = arrowMenu->GetCurrentMenuIndex();

    int itemIndex = 0;
    while (itemIndex < static_cast<int>(m_unk_5C.size()) &&
           m_unk_5C[itemIndex]->m_unk_8 != event.m_unk_20)
    {
        ++itemIndex;
    }

    if (itemIndex != currentIndex &&
        itemIndex != currentIndex - 1 &&
        itemIndex != currentIndex + 1 &&
        itemIndex != m_unk_B0)
    {
        return;
    }

    if (m_unk_A4 != -1)
    {
        FlashEventableObject *previous = m_unk_5C[m_unk_A4];
        if (previous->m_unk_8 == event.m_unk_20)
            return;
        if (previous->m_unk_4 == FlashEventableObject::E_STATE_8)
            previous->SetState(FlashEventableObject::E_STATE_0);
        m_unk_A4 = -1;
    }

    m_unk_A4 = itemIndex;
    if (itemIndex != -1)
        m_unk_5C[itemIndex]->SetState(FlashEventableObject::E_STATE_8);
}

void IgmUnlockPistolsMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    fn_0018324e()->RemoveAllObjects();
    fn_0018324e()->SetHandler(NULL);
}

int IgmUnlockPistolsMenu::ShowMoney()
{
    char text[32];
    if (CGameProgress::Singleton[0] == 0)
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b,
                    "../../src/GameProgress.h");

    FormatNumber(text, CGameProgress::Singleton[0]->m_upgradesManager.m_unk_0,
                 0x1f, true);
    FlashManager::GetInstance()->SetText("txt_credits", text, false);
    return 0;
}

void IgmUnlockPistolsMenu::Update()
{
    MenuState::Update();
    if (!m_unk_C1)
        return;

    m_unk_C4 += Application::GetInstance()->m_unk_74;
    if (m_unk_C4 > 299)
        UpdateButtonPositions();
}

__attribute__((optnone)) IgmUnlockPistolsMenu::IgmUnlockPistolsMenu()
    : MenuState("IgmUnlockPistolsMenu")
{
    m_unk_C1 = false;
    m_unk_C4 = 0;
    m_unk_C8 = 0xba;
    m_unk_90.push_back(0x17);
    m_unk_90.push_back(0xd);

    if (MpManager::Singleton == 0)
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                    "../../src/MultiplayerManager/MpManager.h");

    if (MpManager::Singleton != 0 && MpManager::Singleton->IsMultiplayerGame())
        m_unk_90.push_back(0x14);
    else
        m_unk_90.push_back(0x13);

    InitButtons();
}

}
