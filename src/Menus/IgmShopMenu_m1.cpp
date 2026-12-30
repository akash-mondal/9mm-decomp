#include "Menus/IgmShopMenu.h"
#include "game/FlashButton.h"
#include "game/MpManager.h"
#include <cstdio>

namespace Menus {

IgmShopMenu::~IgmShopMenu()
{
}

__attribute__((optnone)) IgmShopMenu::IgmShopMenu()
    : MenuState("IgmShopMenu")
{
    m_unk_90.push_back(0xc);
    m_unk_90.push_back(0xd);
    if (MpManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e, "../../src/MultiplayerManager/MpManager.h");
    if (MpManager::Singleton != 0 && MpManager::Singleton->IsMultiplayerGame())
        m_unk_90.push_back(0x14);
    else
        m_unk_90.push_back(0x13);

    m_unk_5C.push_back(new FlashButton("btn_get_more_coins", 0x6b, "txt_get_more_coins", 0x389, false, false));
    m_unk_5C.push_back(new FlashButton("btn_protection", 0x68, "txt_protection", 0x38b, false, false));
    m_unk_5C.push_back(new FlashButton("btn_ammunition", 0x69, "txt_ammunition", 0x38c, false, false));
    m_unk_5C.push_back(new FlashButton("btn_specials", 0x6a, "txt_specials", 0x38d, false, false));
    m_unk_5C.push_back(new FlashButton("btn_unlocks", 0x6c, "txt_unlocks", 0x38e, false, false));
    m_unk_5C.push_back(new FlashButton("btn_igmback", 0x14, "txt_back", 0x2fc, false, false));
}

}
