#include "Menus/IgmShopAmmoMenu.h"
#include "game/CGameProgress.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include <cstdio>

void FormatNumber(char *, int, int, bool);
extern FlashEventManager *fn_0018324e();

namespace Menus {

bool IgmShopAmmoMenu::Notify(const MenuWidget *, int)
{
    return true;
}

void IgmShopAmmoMenu::Update()
{
    MenuState::Update();
}

IgmShopAmmoMenu::~IgmShopAmmoMenu()
{
}

void IgmShopAmmoMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    fn_0018324e()->RemoveAllObjects();
    fn_0018324e()->SetHandler(0);
}

int IgmShopAmmoMenu::ShowMoney()
{
    char text[32];
    if (CGameProgress::Singleton[0] == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");

    FormatNumber(text, CGameProgress::Singleton[0]->m_upgradesManager.m_unk_0, 0x1f, true);
    FlashManager::GetInstance()->SetText("txt_credits", text, false);
    return 0;
}

IgmShopAmmoMenu::IgmShopAmmoMenu()
    : MenuState("IgmShopAmmo")
{
}

}
