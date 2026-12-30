#include "Menus/IgmShopExplosiveAmmunitionMenu.h"
#include "Menus/ConfrimForActionMenuState.h"
#include "game/CGameProgress.h"
#include "game/CUpgradesManager.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"
#include <cstdio>

struct ExplosiveAmmoItemInfo
{
    std::string name;
    int m_unk_4;
    int m_unk_8;
    int itemId;
};

extern ExplosiveAmmoItemInfo *GetExplosiveAmmoItemInfoIGM(int index);

namespace Menus {

void IgmShopExplosiveAmmunitionMenu::UpdateButtonPositions()
{
    m_unk_C1 = false;
    m_unk_C4 = 0;

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i)
    {
        FlashEventableObject *obj = m_unk_5C[i];
        if (obj->m_unk_C == 0 &&
            obj->m_unk_8 != 0x14 && obj->m_unk_8 != 0xa0 && obj->m_unk_8 != 0x9f &&
            obj->m_unk_8 != 0x18 && obj->m_unk_8 != 0xfa && obj->m_unk_8 != 0x67 &&
            obj->m_unk_8 != 0xf6 && obj->m_unk_8 != 0xf7 && obj->m_unk_8 != 0x15)
        {
            glitch::core::recti &bounds = obj->GetBounds();
            glitch::core::position2d<int> pos = m_unk_5C[i]->GetPos();
            m_unk_5C[i]->SetBounds(&bounds, pos.X, pos.Y);

            FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
            int curIdx = arrowMenu->GetCurrentMenuIndex();
            int idx = static_cast<int>(i);
            if (curIdx == idx || curIdx - 1 == idx || curIdx + 1 == idx)
            {
                if (m_unk_5C[i]->m_unk_4 != FlashEventableObject::E_STATE_8)
                    m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_0);
            }
            else
            {
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
            }
        }
    }
}

void IgmShopExplosiveAmmunitionMenu::ShowConfirmDialog(int buttonId)
{
    if (static_cast<unsigned int>(buttonId - 0xa2) >= 8)
        return;

    ExplosiveAmmoItemInfo info = *GetExplosiveAmmoItemInfoIGM(buttonId - m_unk_C8);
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
