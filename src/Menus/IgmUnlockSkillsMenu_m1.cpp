#include "Menus/IgmUnlockSkillsMenu.h"
#include "Menus/ConfrimForActionMenuState.h"
#include "game/CGameProgress.h"
#include "game/CUpgradesManager.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"

struct UnlockSkillItemInfo
{
    std::string name;
    int m_unk_4;
    int m_unk_8;
    int itemId;
};

extern UnlockSkillItemInfo *GetUnlockSkillsInfoIGM(int index);
extern "C" int printf(const char *fmt, ...);

namespace Menus {

void IgmUnlockSkillsMenu::UpdateButtonPositions()
{
    m_unk_C1 = false;
    m_unk_C4 = 0;

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i)
    {
        FlashEventableObject *obj = m_unk_5C[i];
        int buttonId = obj->m_unk_8;
        if (obj->m_unk_C == 0 && static_cast<unsigned int>(buttonId - 0xe5) < 0xf)
        {
            glitch::core::recti &bounds = obj->GetBounds();
            glitch::core::position2d<int> pos = m_unk_5C[i]->GetPos();
            m_unk_5C[i]->SetBounds(&bounds, pos.X, pos.Y);

            FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
            unsigned int curIdx = static_cast<unsigned int>(arrowMenu->GetCurrentMenuIndex());
            if (i == curIdx || i == curIdx - 1 || i == curIdx + 1)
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

void IgmUnlockSkillsMenu::ShowConfirmDialog(int buttonId)
{
    if (static_cast<unsigned int>(buttonId - 0xe5) >= 0xf)
        return;

    UnlockSkillItemInfo info = *GetUnlockSkillsInfoIGM(buttonId - m_unk_C8);
    if (CGameProgress::Singleton[0] == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
    if (!CGameProgress::Singleton[0]->m_upgradesManager.IsItemAvailableForPurchase(info.itemId))
        return;

    if (CGameProgress::Singleton[0] == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
    if (CGameProgress::Singleton[0]->m_upgradesManager.IsItemLockedForPurchase(info.itemId))
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedItemId(info.itemId);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(0xe);
    }
    else
    {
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
    }
    FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
}

}
