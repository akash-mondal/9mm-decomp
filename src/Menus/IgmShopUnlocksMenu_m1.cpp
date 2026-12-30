#include "Menus/IgmShopUnlocksMenu.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include <cstdio>

extern FlashEventManager *fn_0018324e();

static inline bool IsBluetoothOrWiFi()
{
    if (!MpManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    return MpManager::Singleton->IsBluetooth() ||
           ((MpManager::Singleton == 0 &&
             printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                    "../../src/MultiplayerManager/MpManager.h")),
            MpManager::Singleton->IsWiFi());
}

namespace Menus {

void IgmShopUnlocksMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);
    flash->SetVisible("unlocks_pistols_icon", true, false);
    flash->SetVisible("unlocks_shotguns_icon", true, false);
    flash->SetVisible("unlocks_smgs_icon", true, false);
    flash->SetVisible("unlocks_assault_icon", true, false);
    flash->SetVisible("unlocks_skills_icon", true, false);

    ShowMoney();
    fn_0018324e()->SetHandler(this);

    int i = 0;
    while (i < m_unk_5C.size())
    {
        int id = m_unk_5C[i]->m_unk_8;
        if (id != 0xf7)
        {
            ++i;
            continue;
        }

        if (IsBluetoothOrWiFi())
            m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
        else
            m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_0);
        ++i;
    }
}

__attribute__((optnone)) IgmShopUnlocksMenu::IgmShopUnlocksMenu()
    : MenuState("IgmShopUnlocksMenu")
{
    m_unk_C8 = false;
    m_unk_CC = 0;
    m_unk_D4 = 0;
    m_unk_90.push_back(0xd);
    m_unk_90.push_back(0x16);

    if (MpManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");

    if (MpManager::Singleton != 0 && MpManager::Singleton->IsMultiplayerGame())
        m_unk_90.push_back(0x14);
    else
        m_unk_90.push_back(0x13);

    m_unk_5C.push_back(new FlashButton("btn_upistols", 0x6d, "txt_pistols", 0x427, false, false));
    m_unk_5C.push_back(new FlashButton("btn_ushotguns", 0x6e, "txt_shotguns", 0x428, false, false));
    m_unk_5C.push_back(new FlashButton("btn_usmgs", 0x6f, "txt_smgs", 0x429, false, false));
    m_unk_5C.push_back(new FlashButton("btn_uassault", 0x70, "txt_assaultrifles", 0x42a, false, false));
    m_unk_5C.push_back(new FlashButton("btn_uskills", 0x71, "txt_skills", 0x26c, false, false));
    m_unk_5C.push_back(new FlashButton("btn_igmback", 0x14, "txt_back", 0x2fc, false, false));
}

}
