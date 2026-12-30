#include "Menus/IgmUnlockShotgunsMenu.h"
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

struct UnlockShotgunsItemInfo
{
    std::string name;
    int m_unk_4;
    int m_unk_8;
    int itemId;
};

extern UnlockShotgunsItemInfo *GetUnlockShotgunsInfoIGM(int index);
extern "C" int printf(const char *fmt, ...);
extern void GXCharToChar(char *dst, const char *src, bool flag);
extern FlashEventManager *fn_0018324e();
extern std::string fn_00444f14(const char *prefix, const std::string &name);
extern void fn_00047b78(std::vector<FlashEventableObject *> *vec, FlashEventableObject *const &value);
extern void fn_00070872(std::vector<std::string> *vec, const std::string &value);

namespace Menus {

#pragma clang optimize off
void IgmUnlockShotgunsMenu::InitButtons()
{
    std::string buttonName;
    UnlockShotgunsItemInfo info;
    std::vector<std::string> names;

    for (int index = 0; index < 3; ++index)
    {
        info = *GetUnlockShotgunsInfoIGM(index);
        buttonName = fn_00444f14("btn_", info.name);
        FlashEventableObject *button =
            new FlashButton(buttonName.c_str(), index + m_unk_C8, 0, -1, false, false);
        fn_00047b78(&m_unk_5C, button);
        fn_00070872(&names, buttonName);
    }

    FlashArrowMenu *arrowMenu = new FlashArrowMenu(
        "btn_ushotguns_arrow_up", 0xc4, "btn_ushotguns_arrow_down", 0xc5,
        names, 0xa, 1, false, 0xc3, true);
    arrowMenu->SetOffset(1, 1);
    arrowMenu->SetDirection(true);
    fn_00047b78(&m_unk_5C, arrowMenu);
    m_unk_CC = static_cast<int>(m_unk_5C.size()) - 1;

    FlashEventableObject *backButton =
        new FlashButton("btn_igmback", 0x14, "txt_back", 0x2fc, false, false);
    fn_00047b78(&m_unk_5C, backButton);
}
#pragma clang optimize on

void IgmUnlockShotgunsMenu::ShowConfirmDialog(int buttonId)
{
    const int id = buttonId;
    if (static_cast<unsigned int>(id - 0xc7) >= 3)
        return;

    int infoIndex = id - m_unk_C8;
    UnlockShotgunsItemInfo info = *GetUnlockShotgunsInfoIGM(infoIndex);
    CGameProgress **singletons = CGameProgress::Singleton;
    int itemId = info.itemId;
    if (singletons[0] == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
    if (!singletons[0]->m_upgradesManager.IsItemAvailableForPurchase(itemId))
        return;

    int nextItemId = info.itemId;
    if (singletons[0] == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
    if (singletons[0]->m_upgradesManager.CanAffordItem(nextItemId))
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

void IgmUnlockShotgunsMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);

    char title[1024];
    CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(title, strings->m_unk_0 + strings->m_unk_4[0x10a0 / 4], false);
    flash->SetText("txt_ushotgunstitle", title, false);
    flash->SetVisible("txt_ushotgunstitle", true, false);

    FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    arrowMenu->AddMenuBtnsForEvents();
    arrowMenu->RefreshMenuButtons();

    UpdateButtonPositions();
    ShowMoney();
    SetItemTexts();

    fn_0018324e()->SetHandler(this);

    for (unsigned int index = 0; index < m_unk_5C.size(); ++index)
    {
        if (m_unk_5C[index]->m_unk_8 == 0xf7)
        {
            if (!MpManager::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                       "../../src/MultiplayerManager/MpManager.h");
            if (MpManager::Singleton->IsBluetooth())
                m_unk_5C[index]->SetState(1);
            else
            {
                if (!MpManager::Singleton)
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                           "../../src/MultiplayerManager/MpManager.h");
                if (MpManager::Singleton->IsWiFi())
                    m_unk_5C[index]->SetState(1);
                else
                    m_unk_5C[index]->SetState(0);
            }
        }
    }
}

void IgmUnlockShotgunsMenu::UpdateButtonPositions()
{
    m_unk_C1 = false;
    m_unk_C4 = 0;

    for (unsigned int index = 0; index < m_unk_5C.size(); ++index)
    {
        FlashEventableObject *button = m_unk_5C[index];
        int buttonId = button->m_unk_8;
        if (button->m_unk_C == 0 &&
            static_cast<unsigned int>(buttonId - 0xc7) <= 2 &&
            buttonId != 0x18 && buttonId != 0xfa && buttonId != 0x67 &&
            buttonId != 0xf6 && buttonId != 0xf7 && buttonId != 0x15)
        {
            glitch::core::recti &bounds = button->GetBounds();
            glitch::core::position2d<int> pos = m_unk_5C[index]->GetPos();
            m_unk_5C[index]->SetBounds(&bounds, pos.X, pos.Y);

            FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
            unsigned int currentIndex = static_cast<unsigned int>(arrowMenu->GetCurrentMenuIndex());
            if (index == currentIndex || currentIndex - 1 == index || currentIndex + 1 == index)
            {
                int infoIndex = buttonId - m_unk_C8;
                UnlockShotgunsItemInfo info = *GetUnlockShotgunsInfoIGM(infoIndex);
                FlashEventableObject *item = m_unk_5C[index];
                if (item->m_unk_4 != FlashEventableObject::E_STATE_8 &&
                    item->m_unk_4 != FlashEventableObject::E_STATE_1)
                {
                    item->SetState(FlashEventableObject::E_STATE_0);
                }
            }
            else
            {
                m_unk_5C[index]->SetState(FlashEventableObject::E_STATE_1);
            }
        }
    }
}

}
