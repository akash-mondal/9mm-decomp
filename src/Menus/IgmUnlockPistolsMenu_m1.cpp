#include "Menus/IgmUnlockPistolsMenu.h"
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
#include "glitch/core/rect.h"
#include <cstdio>

struct UnlockPistolItemInfo
{
    std::string name;
    int m_unk_4;
    int m_unk_8;
    int itemId;
};

extern UnlockPistolItemInfo *GetUnlockPistolsInfoIGM(int index);
extern void GXCharToChar(char *dst, const char *src, bool flag);
extern FlashEventManager *fn_0018324e(); // file-local GetFlashEventManager()

namespace Menus {

void IgmUnlockPistolsMenu::UpdateButtonPositions()
{
    m_unk_C1 = false;
    m_unk_C4 = 0;

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i) {
        FlashEventableObject *obj = m_unk_5C[i];
        int buttonId = obj->m_unk_8;
        if (obj->m_unk_C == 0 && static_cast<unsigned int>(buttonId - 0xba) < 8) {
            glitch::core::recti &bounds = obj->GetBounds();
            glitch::core::position2d<int> pos = m_unk_5C[i]->GetPos();
            m_unk_5C[i]->SetBounds(&bounds, pos.X, pos.Y);

            FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
            unsigned int curIdx = static_cast<unsigned int>(arrowMenu->GetCurrentMenuIndex());
            if (i == curIdx || i == curIdx - 1 || i == curIdx + 1) {
                UnlockPistolItemInfo info = *GetUnlockPistolsInfoIGM(buttonId - m_unk_C8);
                (void)info;
                FlashEventableObject *itemObj = m_unk_5C[i];
                if (itemObj->m_unk_4 != FlashEventableObject::E_STATE_8) {
                    itemObj->SetState(FlashEventableObject::E_STATE_0);
                }
            } else {
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
            }
        }
    }
}

void IgmUnlockPistolsMenu::ShowConfirmDialog(int buttonId)
{
    if (static_cast<unsigned int>(buttonId - 0xba) >= 8) {
        return;
    }

    UnlockPistolItemInfo info = *GetUnlockPistolsInfoIGM(buttonId - m_unk_C8);
    if (!CGameProgress::Singleton[0]) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
    }
    if (!CGameProgress::Singleton[0]->m_upgradesManager.IsItemAvailableForPurchase(info.itemId)) {
        return;
    }

    if (!CGameProgress::Singleton[0]) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
    }
    if (CGameProgress::Singleton[0]->m_upgradesManager.CanAffordItem(info.itemId)) {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedItemId(info.itemId);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(4);
    } else {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(0xd);
    }
    FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
}

void IgmUnlockPistolsMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);

    CStrings *strings = Application::GetInstance()->m_unk_44;
    char title[1024];
    GXCharToChar(title, strings->m_unk_0 + strings->m_unk_4[0x109c / 4], false);
    flash->SetText("txt_upistolstitle", title, false);
    flash->SetVisible("txt_upistolstitle", true, false);

    FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    arrowMenu->AddMenuBtnsForEvents();
    arrowMenu->RefreshMenuButtons();

    UpdateButtonPositions();
    ShowMoney();
    SetItemTexts();

    fn_0018324e()->SetHandler(this);

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i) {
        if (m_unk_5C[i]->m_unk_8 == 0xf7) {
            if (!MpManager::Singleton) {
                std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                            "../../src/MultiplayerManager/MpManager.h");
            }
            bool disabled = MpManager::Singleton->IsBluetooth();
            if (!disabled) {
                if (!MpManager::Singleton) {
                    std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                                "../../src/MultiplayerManager/MpManager.h");
                }
                disabled = MpManager::Singleton->IsWiFi();
            }
            m_unk_5C[i]->SetState(disabled ? 1 : 0);
        }
    }
}

}
