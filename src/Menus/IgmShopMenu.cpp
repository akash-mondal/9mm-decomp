#include "Menus/IgmShopMenu.h"
#include "game/CGameProgress.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include <cstdio>

extern FlashEventManager *fn_0018324e();
void FormatNumber(char *, int, int, bool);

namespace Menus {

bool IgmShopMenu::Notify(const MenuWidget *, int)
{
    return true;
}

void IgmShopMenu::Update()
{
    MenuState::Update();
}

IgmShopMenu::~IgmShopMenu()
{
}

void IgmShopMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    fn_0018324e()->RemoveAllObjects();
    fn_0018324e()->SetHandler(0);
}

int IgmShopMenu::ShowMoney()
{
    char text[32];
    if (CGameProgress::Singleton[0] == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");

    FormatNumber(text, CGameProgress::Singleton[0]->m_upgradesManager.m_unk_0, 0x1f, true);
    FlashManager::GetInstance()->SetText("txt_credits", text, false);
    return 0;
}

IgmShopMenu::IgmShopMenu()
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
