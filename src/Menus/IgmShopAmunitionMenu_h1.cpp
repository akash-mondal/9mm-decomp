// Menus/IgmShopAmunitionMenu_h1.cpp
#include "Menus/IgmShopAmunitionMenu.h"
#include "game/Application.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/CUpgradesManager.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashEventableObject.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include <cstdio>
#include <string>

struct AmmoItemInfo
{
    std::string name;
    int nameId;
    int descId;
    int itemId;
};

extern AmmoItemInfo *GetAmmoItemInfoIGM(int index);
extern void GXCharToChar(char *dst, const char *src, bool flag);
extern void FormatNumber(char *dst, int value, int width, bool grouped);
extern void fn_00443bc4(int level, char *format, ...);
#define FLASH_DBG fn_00443bc4
extern void GoToPrevFlashMenuInStack(const char *menu, const char *fallback);
extern const char *ReturnRightIgmMenuName();
extern void ReturnToGame();
extern "C" int printf(const char *format, ...);

extern FlashEventManager *fn_0018324e(); // file-local GetFlashEventManager()
#define GetFlashEventManager fn_0018324e

namespace {

const int ITEM_COUNT = 4;
const int LANGUAGE_9 = 9;

const char *const LANGUAGE_9_ITEM = "aitem7";

#define PLAY_SOUND(name)                                                        \
    do {                                                                         \
        glitch::core::vector3df zero(0.0f, 0.0f, 0.0f);                           \
        if (!VoxSoundManager::Singleton) {                                        \
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,          \
                   "../../src/IO/Audio/VoxSoundManager.h");                       \
        }                                                                        \
        VoxSoundManager::Singleton->Play(name, zero, 0, false);                   \
    } while (false)

}

namespace Menus {

int IgmShopAmunitionMenu::SetItemTexts()
{
    FlashManager *flash = FlashManager::GetInstance();

    std::string itemName;
    int i;
    char text[1024];
    char price[16];

    for (i = 0; i < ITEM_COUNT; ++i) {
        std::string elementName;
        const AmmoItemInfo *info = GetAmmoItemInfoIGM(i);
        itemName.assign(info->name);
        int nameId = info->nameId;
        int descId = info->descId;
        int itemId = info->itemId;

        const CStrings *strings = Application::GetInstance()->m_unk_44;
        GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[nameId], false);

        elementName = "txt_" + itemName + "_name";
        flash->SetText(elementName.c_str(), text, false,
                       Application::GetInstance()->m_unk_88 == LANGUAGE_9);
        flash->SetVisible(elementName.c_str(), true, false);

        const CStrings *descStrings = Application::GetInstance()->m_unk_44;
        GXCharToChar(text, descStrings->m_unk_0 + descStrings->m_unk_4[descId], false);
        elementName = "txt_" + itemName + "_desc";
        flash->SetText(elementName.c_str(), text, false,
                       Application::GetInstance()->m_unk_88 == LANGUAGE_9 && itemName == LANGUAGE_9_ITEM);
        flash->SetVisible(elementName.c_str(), true, false);

        if (!CGameProgress::Singleton[0]) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 27, "../../src/GameProgress.h");
        }
        int cost = CGameProgress::Singleton[0]->m_upgradesManager.GetItemCost(itemId);
        FormatNumber(price, cost, 15, true);

        elementName = "txt_" + itemName + "_price";
        flash->SetText(elementName.c_str(), price, false);
        flash->SetVisible(elementName.c_str(), true, false);
    }

    return 0;
}

void IgmShopAmunitionMenu::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2)
        m_eventInfo = event;

    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == 0) {
        if (event.m_unk_20 != 0x91)
            return;

        FlashArrowMenu *arrowMenu =
            static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(0x91));
        if (event.m_unk_24)
            return;

        arrowMenu->Slide(event.m_unk_18, event.m_unk_1C);
        return;
    }

    if (event.m_unk_C != 2)
        return;

    FlashManager::GetInstance();

    switch (event.m_unk_20) {
    case 0x95: // IGM_SHOP_A_ITEM1
        FLASH_DBG(8, "IGM_SHOP_A_ITEM1");
        PLAY_SOUND("sfx_menu_confirm");
        ShowConfirmDialog(0x95);
        return;

    case 0x96: // IGM_SHOP_A_ITEM2
        FLASH_DBG(8, "IGM_SHOP_A_ITEM2");
        PLAY_SOUND("sfx_menu_confirm");
        ShowConfirmDialog(0x96);
        return;

    case 0x97: // IGM_SHOP_A_ITEM3
        FLASH_DBG(8, "IGM_SHOP_A_ITEM3");
        PLAY_SOUND("sfx_menu_confirm");
        ShowConfirmDialog(0x97);
        return;

    case 0x98: // IGM_SHOP_A_ITEM4
        FLASH_DBG(8, "IGM_SHOP_A_ITEM4");
        PLAY_SOUND("sfx_menu_confirm");
        ShowConfirmDialog(0x98);
        return;

    case 0x99: // IGM_SHOP_A_ITEM5
        FLASH_DBG(8, "IGM_SHOP_A_ITEM5");
        PLAY_SOUND("sfx_menu_confirm");
        ShowConfirmDialog(0x99);
        return;

    case 0x9a: // IGM_SHOP_A_ITEM6
        FLASH_DBG(8, "IGM_SHOP_A_ITEM6");
        PLAY_SOUND("sfx_menu_confirm");
        ShowConfirmDialog(0x9a);
        return;

    case 0x9b: // IGM_SHOP_A_ITEM7
        FLASH_DBG(8, "IGM_SHOP_A_ITEM7");
        PLAY_SOUND("sfx_menu_confirm");
        ShowConfirmDialog(0x9b);
        return;

    case 0x9c: // IGM_SHOP_A_ITEM8
        FLASH_DBG(8, "IGM_SHOP_A_ITEM8");
        PLAY_SOUND("sfx_menu_confirm");
        ShowConfirmDialog(0x9c);
        return;

    case 0x91: // slide finished
        {
            FlashArrowMenu *arrowMenu =
                static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(0x91));
            arrowMenu->EndSlide(false);
            FLASH_DBG(8, "ST_ARM_SLIDE %d", arrowMenu->GetCurrentMenuIndex());
        }
        return;

    case 0x92: // ST_ARM_FORWARD
        {
            FlashArrowMenu *arrowMenu =
                static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
            if (arrowMenu->IsSlideingNow() || m_unk_C1) {
                FLASH_DBG(8, "ST_ARM_FORWARD WONT ACTIVATE PRESSED VIA SLIDE ");
            } else if (arrowMenu->GetCurrentMenuIndex() < arrowMenu->GetItemCount() - 2) {
                arrowMenu->GoForward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_FORWARD %d", arrowMenu->GetCurrentMenuIndex());
                if (m_unk_A4 < arrowMenu->GetCurrentMenuIndex() - 1)
                    FocusButton(arrowMenu->GetCurrentMenuIndex() - 1);
            }
            PLAY_SOUND("sfx_tap_continue");
        }
        return;

    case 0x93: // ST_ARM_BACKWARD
        {
            FlashArrowMenu *arrowMenu =
                static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
            if (arrowMenu->IsSlideingNow() || m_unk_C1) {
                FLASH_DBG(8, "ST_ARM_BACKWARD WONT ACTIVATE PRESSED VIA SLIDE ");
                arrowMenu->RefreshMenuButtons();
            } else if (arrowMenu->GetCurrentMenuIndex() >= 2) {
                arrowMenu->GoBackward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_BACKWARD %d", arrowMenu->GetCurrentMenuIndex());
                if (arrowMenu->GetCurrentMenuIndex() + 1 < m_unk_A4)
                    FocusButton(arrowMenu->GetCurrentMenuIndex() + 1);
            }
            PLAY_SOUND("sfx_tap_continue");
        }
        return;

    case 0x14: // IGM_BACK
        FLASH_DBG(8, "IGM_BACK");
        FlashManager::GetInstance()->PopMenu(false);
        PLAY_SOUND("sfx_dealer_int_wrong_answer");
        return;

    case 0xfa: // IGM_RESUME
        FLASH_DBG(8, "IGM_RESUME");
        if (!CGameSettings::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
                   "../../src/GameSettings.h");
        }
        CGameSettings::Singleton->Save();
        ReturnToGame();
        return;

    case 0x67: // IGM_SHOP
        FLASH_DBG(8, "IGM_SHOP");
        PLAY_SOUND("sfx_menu_confirm");
        GoToPrevFlashMenuInStack("IgmShopMenu", "Hud");
        return;

    case 0x18: // IGM_OPTIONS
        FLASH_DBG(8, "IGM_OPTIONS");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmOptions", false);
        PLAY_SOUND("sfx_menu_confirm");
        return;

    case 0xf7: // IGM_INVITE_FRIEND
        FLASH_DBG(8, "IGM_INVITE_FRIEND");
        PLAY_SOUND("sfx_menu_confirm");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("OnlineInviteFriendsMenu", false);
        return;

    case 0xf6: // IGM_ARMORY
        FLASH_DBG(8, "IGM_ARMORY");
        PLAY_SOUND("sfx_menu_confirm");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IGMWeaponSelectMenu", false);
        return;

    case 0x15: // IGM_RESTART
        FLASH_DBG(8, "IGM_RESTART");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmRestartMenu", false);
        PLAY_SOUND("sfx_menu_confirm");
        return;

    default:
        return;
    }
}

}
