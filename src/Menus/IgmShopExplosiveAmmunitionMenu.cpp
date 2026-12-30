#include "Menus/IgmShopExplosiveAmmunitionMenu.h"
#include "game/Application.h"
#include "game/CGameProgress.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"

void FormatNumber(char *, int, int, bool);
extern FlashEventManager *fn_0018324e();

namespace Menus {

bool IgmShopExplosiveAmmunitionMenu::Notify(const MenuWidget *, int)
{
    return true;
}

IgmShopExplosiveAmmunitionMenu::~IgmShopExplosiveAmmunitionMenu()
{
}

void IgmShopExplosiveAmmunitionMenu::FocusLowerControl()
{
    const int focusedIndex = m_unk_A4;
    if (m_unk_B0 == focusedIndex)
        return;

    FlashArrowMenu *menu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (menu->IsSlideingNow() || m_unk_C1)
        return;

    const int currentIndex = menu->GetCurrentMenuIndex();
    const int itemCount = menu->GetItemCount();
    if (focusedIndex >= itemCount - 1)
        return;

    if (currentIndex + 1 == focusedIndex && currentIndex < itemCount - 2)
    {
        menu->GoForward(-1);
        m_unk_C1 = true;
        (void)menu->GetCurrentMenuIndex();
    }

    FocusButton(focusedIndex + 1);
}

void IgmShopExplosiveAmmunitionMenu::FocusUpperControl()
{
    const int focusedIndex = m_unk_A4;
    if (m_unk_B0 == focusedIndex)
        return;

    FlashArrowMenu *menu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (menu->IsSlideingNow() || m_unk_C1)
        return;

    const int currentIndex = menu->GetCurrentMenuIndex();
    if (focusedIndex <= 0)
        return;

    if (currentIndex - 1 == focusedIndex && currentIndex - 1 > 0)
    {
        menu->GoBackward(-1);
        m_unk_C1 = true;
        (void)menu->GetCurrentMenuIndex();
    }

    FocusButton(focusedIndex - 1);
}

void IgmShopExplosiveAmmunitionMenu::Update()
{
    MenuState::Update();
    if (!m_unk_C1)
        return;

    m_unk_C4 += Application::GetInstance()->m_unk_74;
    if (m_unk_C4 > 299)
        UpdateButtonPositions();
}

void IgmShopExplosiveAmmunitionMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_unk_20 == 0)
        return;

    if (m_unk_A4 != -1 && m_unk_5C[m_unk_A4]->m_unk_8 == event.m_unk_20)
        return;

    FlashArrowMenu *menu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    const int currentIndex = menu->GetCurrentMenuIndex();

    int hoveredIndex = 0;
    std::vector<FlashEventableObject *>::iterator widget = m_unk_5C.begin();
    while (widget != m_unk_5C.end())
    {
        FlashEventableObject *object = *widget;
        ++widget;
        if (object->m_unk_8 == event.m_unk_20)
            break;
        ++hoveredIndex;
    }

    if (hoveredIndex != currentIndex
        && currentIndex - 1 != hoveredIndex
        && currentIndex + 1 != hoveredIndex
        && m_unk_B0 != hoveredIndex)
        return;

    if (m_unk_A4 != -1)
    {
        FlashEventableObject *previous = m_unk_5C[m_unk_A4];
        if (previous->m_unk_8 == event.m_unk_20)
            return;
        if (previous->m_unk_4 == FlashEventableObject::E_STATE_8)
            previous->SetState(0);
        m_unk_A4 = -1;
    }

    m_unk_A4 = hoveredIndex;
    if (hoveredIndex != -1)
        m_unk_5C[hoveredIndex]->SetState(8);
}

void IgmShopExplosiveAmmunitionMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    fn_0018324e()->RemoveAllObjects();
    fn_0018324e()->SetHandler(nullptr);
}

void IgmShopExplosiveAmmunitionMenu::ShowMoney()
{
    char text[32];

    if (CGameProgress::Singleton[0] != 0)
    {
    }
    else
    {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
               "../../src/GameProgress.h");
    }

    FormatNumber(text, CGameProgress::Singleton[0]->m_upgradesManager.m_unk_0,
                 31, true);
    FlashManager::GetInstance()->SetText("txt_credits", text, false);
}

IgmShopExplosiveAmmunitionMenu::IgmShopExplosiveAmmunitionMenu()
    : MenuState("IgmShopExplosiveAmunitionMenu")
{
    m_unk_C1 = false;
    m_unk_C4 = 0;
    m_unk_C8 = 162;
    m_unk_90.push_back(29);
    m_unk_90.push_back(13);

    if (MpManager::Singleton == 0)
    {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
               "../../src/MultiplayerManager/MpManager.h");
    }

    if (MpManager::Singleton && MpManager::Singleton->IsMultiplayerGame())
        m_unk_90.push_back(20);
    else
        m_unk_90.push_back(19);

    InitButtons();
}

}
