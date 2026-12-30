#include "Menus/IgmShopSpecialMenu.h"
#include "Menus/ConfrimForActionMenuState.h"
#include "game/Application.h"
#include "game/CGameProgress.h"
#include "game/CStrings.h"
#include "game/CUpgradesManager.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "glitch/core/position2d.h"

struct SpecialItemInfoIGM {
    std::string name;
    int m_unk_4;
    int m_unk_8;
    int itemId;
};

void GXCharToChar(char *, const char *, bool);
extern FlashEventManager *fn_0018324e();
SpecialItemInfoIGM *GetSpecialItemInfoIGM(int);

static CGameProgress *GetGameProgress()
{
    if (!CGameProgress::Singleton[0]) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
               "../../src/GameProgress.h");
    }
    return CGameProgress::Singleton[0];
}

static MpManager *GetMpManager()
{
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
               "../../src/MultiplayerManager/MpManager.h");
    }
    return MpManager::Singleton;
}

namespace Menus {

void IgmShopSpecialMenu::UpdateButtonPositions()
{
    m_unk_C1 = false;
    m_unk_C4 = 0;

    for (unsigned int index = 0; index < m_unk_5C.size(); ++index) {
        FlashEventableObject *button = m_unk_5C[index];
        if (button->m_unk_C == 0) {
            int buttonId = button->m_unk_8;
            if (static_cast<unsigned int>(buttonId - 0x81) < 2) {
            glitch::core::recti &bounds = button->GetBounds();
            glitch::core::position2d<int> pos = m_unk_5C[index]->GetPos();
            m_unk_5C[index]->SetBounds(&bounds, pos.X, pos.Y);

            FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
            unsigned int currentIndex = static_cast<unsigned int>(arrowMenu->GetCurrentMenuIndex());
            if (index == currentIndex || currentIndex - 1 == index || currentIndex + 1 == index) {
                SpecialItemInfoIGM info = *GetSpecialItemInfoIGM(buttonId - m_unk_C8);
                (void)info;
                FlashEventableObject *item = m_unk_5C[index];
                if (item->m_unk_4 != FlashEventableObject::E_STATE_8) {
                    item->SetState(FlashEventableObject::E_STATE_0);
                }
            } else {
                m_unk_5C[index]->SetState(FlashEventableObject::E_STATE_1);
            }
            }
        }
    }
}

void IgmShopSpecialMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);

    CStrings *strings = Application::GetInstance()->m_unk_44;
    char title[1024];
    GXCharToChar(title, strings->m_unk_0 + strings->m_unk_4[0xe34 / 4], false);
    flash->SetText("txt_stitle", title, false);
    flash->SetVisible("txt_stitle", true, false);

    FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    arrowMenu->AddMenuBtnsForEvents();
    arrowMenu->RefreshMenuButtons();

    UpdateButtonPositions();
    ShowMoney();
    SetItemTexts();

    fn_0018324e()->SetHandler(this);

    for (int i = 0; i < m_unk_5C.size(); ++i) {
        if (m_unk_5C[i]->m_unk_8 == 0xf7) {
            if (GetMpManager()->IsBluetooth() || GetMpManager()->IsWiFi()) {
                m_unk_5C[i]->SetState(1);
            } else {
                m_unk_5C[i]->SetState(0);
            }
        }
    }
}

void IgmShopSpecialMenu::ShowConfirmDialog(int buttonId)
{
    const int id = buttonId;
    if (static_cast<unsigned int>(id - 0x81) >= 2) {
        return;
    }

    SpecialItemInfoIGM info = *GetSpecialItemInfoIGM(id - m_unk_C8);
    if (!GetGameProgress()->m_upgradesManager.IsItemAvailableForPurchase(info.itemId)) {
        return;
    }

    if (GetGameProgress()->m_upgradesManager.CanAffordItem(info.itemId)) {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedItemId(info.itemId);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(4);
    } else {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(0xd);
    }

    FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
}

}
