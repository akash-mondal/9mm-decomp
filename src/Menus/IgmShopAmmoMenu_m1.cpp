#include "Menus/IgmShopAmmoMenu.h"
#include "game/FlashButton.h"
#include "game/FlashEventableObject.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include <cstdio>

extern FlashEventManager *fn_0018324e();

namespace Menus {

void IgmShopAmmoMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);

    ShowMoney();
    fn_0018324e()->SetHandler(this);

    int i = 0;
    while (m_unk_5C.size() > static_cast<unsigned int>(i))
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
                if (!MpManager::Singleton->IsWiFi())
                    m_unk_5C[i]->SetState(0);
                else
                    m_unk_5C[i]->SetState(1);
            }
        }
        ++i;
    }
}

__attribute__((optnone)) IgmShopAmmoMenu::IgmShopAmmoMenu()
    : MenuState("IgmShopAmmoMenu")
{
    m_unk_90.push_back(0xd);
    m_unk_90.push_back(0x1c);

    if (MpManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");

    if (MpManager::Singleton != 0 && MpManager::Singleton->IsMultiplayerGame())
        m_unk_90.push_back(0x14);
    else
        m_unk_90.push_back(0x13);

    m_unk_5C.push_back(new FlashButton("btn_acategory1", 0x8e, "txt_normalammo", 0x425, false, false));
    m_unk_5C.push_back(new FlashButton("btn_acategory2", 0x8f, "txt_explosiveammo", 0x426, false, false));
    m_unk_5C.push_back(new FlashButton("btn_acategory3", 0x90, "txt_extendedmags", 0x506, false, false));
    m_unk_5C.push_back(new FlashButton("btn_igmback", 0x14, "txt_back", 0x54, false, false));
}

IgmShopAmmoMenu::~IgmShopAmmoMenu()
{
}

}
