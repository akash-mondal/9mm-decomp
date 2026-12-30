#include "Menus/IgmShopProtectionMenu.h"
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
#include <cstdio>

struct ProtectionItemInfo
{
    std::string name;
    int m_unk_4;
    int m_unk_8;
    int itemId;
};

extern ProtectionItemInfo *GetProtectionItemInfoIGM(int index);
extern void GXCharToChar(char *dst, const char *src, bool flag);
extern FlashEventManager *fn_0018324e();
extern std::string fn_00444f14(const char *lhs, const std::string &rhs);
extern void fn_00047b78(std::vector<FlashEventableObject *> *vec, FlashEventableObject *const &value);
extern void fn_00070872(std::vector<std::string> *vec, const std::string &value);

namespace Menus {

void IgmShopProtectionMenu::UpdateButtonPositions()
{
    m_unk_C1 = false;
    m_unk_C4 = 0;

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i)
    {
        FlashEventableObject *obj = m_unk_5C[i];
        int buttonId = obj->m_unk_8;
        if (obj->m_unk_C == 0 &&
            buttonId != 0x14 && buttonId != 0x74 && buttonId != 0x73 &&
            buttonId != 0x18 && buttonId != 0xfa && buttonId != 0x67 &&
            buttonId != 0xf6 && buttonId != 0xf7 && buttonId != 0x15)
        {
            glitch::core::recti &bounds = obj->GetBounds();
            glitch::core::position2d<int> pos = m_unk_5C[i]->GetPos();
            m_unk_5C[i]->SetBounds(&bounds, pos.X, pos.Y);

            FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
            unsigned int currentIndex = static_cast<unsigned int>(arrowMenu->GetCurrentMenuIndex());
            if (i == currentIndex || currentIndex - 1 == i || currentIndex + 1 == i)
            {
                FlashEventableObject *itemObj = m_unk_5C[i];
                if (itemObj->m_unk_4 != FlashEventableObject::E_STATE_8)
                    itemObj->SetState(FlashEventableObject::E_STATE_0);
            }
            else
            {
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
            }
        }
    }
}

void IgmShopProtectionMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);

    char title[1024];
    CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(title, strings->m_unk_0 + strings->m_unk_4[0xe2c / 4], false);
    flash->SetText("txt_ptitle", title, false);
    flash->SetVisible("txt_ptitle", true, false);

    FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    arrowMenu->AddMenuBtnsForEvents();
    arrowMenu->RefreshMenuButtons();

    UpdateButtonPositions();
    ShowMoney();
    SetItemTexts();

    fn_0018324e()->SetHandler(this);

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_8 == 0xf7)
        {
            if (!MpManager::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                       "../../src/MultiplayerManager/MpManager.h");
            if (MpManager::Singleton->IsBluetooth())
            {
                m_unk_5C[i]->SetState(1);
            }
            else
            {
                if (!MpManager::Singleton)
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                           "../../src/MultiplayerManager/MpManager.h");
                if (MpManager::Singleton->IsWiFi())
                    m_unk_5C[i]->SetState(1);
                else
                    m_unk_5C[i]->SetState(0);
            }
        }
    }
}

void IgmShopProtectionMenu::ShowConfirmDialog(int buttonId)
{
    if (static_cast<unsigned int>(buttonId - 0x76) >= 6)
        return;

    ProtectionItemInfo info = *GetProtectionItemInfoIGM(buttonId - m_unk_C8);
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

void IgmShopProtectionMenu::InitButtons()
{
    std::string buttonName;
    ProtectionItemInfo info;
    std::vector<std::string> names;

    for (int i = 0; i < 3; ++i)
    {
        ProtectionItemInfo *itemInfo = GetProtectionItemInfoIGM(i);
        info = *itemInfo;
        buttonName = fn_00444f14("btn_", info.name);
        FlashEventableObject *button = new FlashButton(buttonName.c_str(), i + m_unk_C8, 0, -1, true, false);
        fn_00047b78(&m_unk_5C, button);
        fn_00070872(&names, buttonName);
    }
    FlashArrowMenu *arrowMenu = new FlashArrowMenu(
        "btn_parrow_up", 0x73, "btn_parrow_d", 0x74, names, 0xa, 1, false, 0x72, true);
    arrowMenu->SetOffset(1, 1);
    arrowMenu->SetDirection(true);
    fn_00047b78(&m_unk_5C, arrowMenu);
    m_unk_CC = static_cast<int>(m_unk_5C.size()) - 1;
    FlashEventableObject *backButton = new FlashButton("btn_igmback", 0x14, "txt_back", 0x2fc, false, false);
    fn_00047b78(&m_unk_5C, backButton);
}

}
