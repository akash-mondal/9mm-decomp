#include "Menus/IgmShopBuyMoreCoinsMenu.h"
#include "Menus/ConfrimForActionMenuState.h"
#include "game/Application.h"
#include "game/CGameProgress.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/XPlayerManager.h"
#include <cstdio>

struct CoinItemInfo
{
    std::string m_name;
    int m_cashPackageId;
};

extern const CoinItemInfo *GetCoinItemInfoIGM(int);
extern void FormatNumber(char *, int, int, bool);
extern FlashEventManager *fn_0018324e();
extern int g_005146dc __attribute__((visibility("internal")));
extern "C" void __stack_chk_fail();

namespace Menus {

bool IgmShopBuyMoreCoinsMenu::Notify(const MenuWidget *, int)
{
    return true;
}

void IgmShopBuyMoreCoinsMenu::Update()
{
    MenuState::Update();
    if (!m_unk_C8)
        return;

    m_unk_CC += Application::GetInstance()->m_unk_74;
    if (m_unk_CC > 299)
        UpdateButtonPositions();
}

IgmShopBuyMoreCoinsMenu::~IgmShopBuyMoreCoinsMenu()
{
}

void IgmShopBuyMoreCoinsMenu::FocusLowerControl()
{
    int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4]);
    if (arrowMenu->IsSlideingNow() || m_unk_C8)
        return;

    int currentIndex = arrowMenu->GetCurrentMenuIndex();
    int itemCount = arrowMenu->GetItemCount();
    if (focused >= itemCount - 1)
        return;

    if (currentIndex + 1 == focused && currentIndex < itemCount - 2)
    {
        arrowMenu->GoForward(-1);
        m_unk_C8 = true;
        arrowMenu->GetCurrentMenuIndex();
    }
    FocusButton(focused + 1);
}

void IgmShopBuyMoreCoinsMenu::FocusUpperControl()
{
    int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4]);
    if (arrowMenu->IsSlideingNow() || m_unk_C8)
        return;

    int currentIndex = arrowMenu->GetCurrentMenuIndex();
    if (focused <= 0)
        return;

    if (currentIndex - 1 == focused && currentIndex > 1)
    {
        arrowMenu->GoBackward(-1);
        m_unk_C8 = true;
        arrowMenu->GetCurrentMenuIndex();
    }
    FocusButton(focused - 1);
}

void IgmShopBuyMoreCoinsMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_unk_20 == 0)
        return;

    if (m_unk_A4 != -1 && m_unk_5C[m_unk_A4]->m_unk_8 == event.m_unk_20)
        return;

    FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4]);
    int currentIndex = arrowMenu->GetCurrentMenuIndex();

    int itemIndex = 0;
    std::vector<FlashEventableObject *>::const_iterator it = m_unk_5C.begin();
    while (it != m_unk_5C.end())
    {
        if ((*it)->m_unk_8 == event.m_unk_20)
            break;
        ++it;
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

void IgmShopBuyMoreCoinsMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    FlashManager::GetInstance()->SetVisible("mc_objectivesbg", false, false);
    fn_0018324e()->RemoveAllObjects();
    fn_0018324e()->SetHandler(0);
}

__attribute__((optimize("no-stack-protector")))
void IgmShopBuyMoreCoinsMenu::ShowMoney()
{
    char text[32];
    int guard = g_005146dc;
    if (CGameProgress::Singleton[0] == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");

    FormatNumber(text, CGameProgress::Singleton[0]->m_upgradesManager.m_unk_0, 0x1f, true);
    FlashManager::GetInstance()->SetText("txt_credits", text, false);
    FlashManager::GetInstance()->SetVisible("txt_credits", true, false);
    FlashManager::GetInstance()->SetVisible("mc_credits", true, false);
    if (guard != g_005146dc)
        __stack_chk_fail();
}

void IgmShopBuyMoreCoinsMenu::ShowUsername()
{
    FlashCharacter *playerName = new FlashCharacter("txt_playername", false);
    playerName->SetVisible(true);

    if (MpManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");

    if (MpManager::Singleton->IsMultiplayerGame())
    {
        if (XPlayerManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                   "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        playerName->SetText(XPlayerManager::Singleton->pad_12, true);
    }
    else
    {
        playerName->SetText("", true);
    }
}

void IgmShopBuyMoreCoinsMenu::ShowConfirmDialog(int buttonId)
{
    if (static_cast<unsigned int>(buttonId - 0x88) > 4)
        return;

    int itemIndex = buttonId;
    itemIndex -= m_unk_D0;
    CoinItemInfo info = *GetCoinItemInfoIGM(itemIndex);
    FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
    FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedCashPackageId(info.m_cashPackageId);
    FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(5);
    FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
}

IgmShopBuyMoreCoinsMenu::IgmShopBuyMoreCoinsMenu()
    : MenuState("IgmShopCoinsMenu")
{
    m_unk_C8 = false;
    m_unk_CC = 0;
    m_unk_D0 = 0x88;
    m_unk_90.push_back(0xd);
    m_unk_90.push_back(0x15);

    if (MpManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");

    if (MpManager::Singleton != 0 && MpManager::Singleton->IsMultiplayerGame())
        m_unk_90.push_back(0x14);
    else
        m_unk_90.push_back(0x13);

    InitButtons();
}

}
