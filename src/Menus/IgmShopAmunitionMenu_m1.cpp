#include "Menus/IgmShopAmunitionMenu.h"
#include "Menus/ConfrimForActionMenuState.h"
#include "game/Application.h"
#include "game/CGameProgress.h"
#include "game/CStrings.h"
#include "game/CUpgradesManager.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashButton.h"
#include "game/FlashEventableObject.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"

struct AmmoItemInfo
{
    std::string name;
    int m_unk_4;
    int m_unk_8;
    int itemId;
};

extern AmmoItemInfo *GetAmmoItemInfoIGM(int index);
extern void GXCharToChar(char *dst, const char *src, bool flag);
extern "C" int printf(const char *fmt, ...);

extern FlashEventManager *fn_0018324e(); // file-local GetFlashEventManager()
#define GetFlashEventManager fn_0018324e

namespace Menus {

void IgmShopAmunitionMenu::UpdateButtonPositions()
{
    m_unk_C1 = false;
    m_unk_C4 = 0;

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i)
    {
        FlashEventableObject *obj = m_unk_5C[i];
        if (obj->m_unk_C != 0)
            continue;

        int id = obj->m_unk_8;
        if (id == 0x14 || id == 0x93 || id == 0x92 ||
            id == 0x18 || id == 0xfa || id == 0x67 || id == 0xf6 ||
            id == 0xf7 || id == 0x15)
        {
            continue;
        }

        glitch::core::recti &bounds = obj->GetBounds();
        glitch::core::position2d<int> pos = m_unk_5C[i]->GetPos();
        m_unk_5C[i]->SetBounds(&bounds, pos.X, pos.Y);

        FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        unsigned int curIndex = static_cast<unsigned int>(arrowMenu->GetCurrentMenuIndex());
        if (i == curIndex || i == curIndex - 1 || i == curIndex + 1)
        {
            if (m_unk_5C[i]->m_unk_4 != 8)
            {
                m_unk_5C[i]->SetState(0);
            }
        }
        else
        {
            m_unk_5C[i]->SetState(1);
        }
    }
}

void IgmShopAmunitionMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);

    CStrings *strings = Application::GetInstance()->m_unk_44;
    char title[1024];
    GXCharToChar(title, strings->m_unk_0 + strings->m_unk_4[0x1094 / 4], false);
    flash->SetText("txt_atitle", title, false, true);
    flash->SetVisible("txt_atitle", true, false);

    FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    arrowMenu->AddMenuBtnsForEvents();
    arrowMenu->RefreshMenuButtons();

    UpdateButtonPositions();
    ShowMoney();
    SetItemTexts();

    GetFlashEventManager()->SetHandler(this);

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_8 == 0xf7)
        {
            if (!MpManager::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                       "../../src/MultiplayerManager/MpManager.h");
            bool disabled = MpManager::Singleton->IsBluetooth();
            if (!disabled)
            {
                if (!MpManager::Singleton)
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                           "../../src/MultiplayerManager/MpManager.h");
                disabled = MpManager::Singleton->IsWiFi();
            }
            m_unk_5C[i]->SetState(disabled ? 1 : 0);
        }
    }
}

void IgmShopAmunitionMenu::ShowConfirmDialog(int buttonId)
{
    if (static_cast<unsigned int>(buttonId - 0x95) >= 8)
        return;

    AmmoItemInfo info = *GetAmmoItemInfoIGM(buttonId - m_unk_C8);
    if (CGameProgress::Singleton[0] == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
    if (!CGameProgress::Singleton[0]->m_upgradesManager.IsItemAvailableForPurchase(info.itemId))
        return;

    if (CGameProgress::Singleton[0] == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
    if (CGameProgress::Singleton[0]->m_upgradesManager.CanAffordItem(info.itemId))
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedItemId(info.itemId);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(4);
    }
    else
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(0xd);
    }

    FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
}

}
