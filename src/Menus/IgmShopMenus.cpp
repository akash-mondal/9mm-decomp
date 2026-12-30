#include "glitch/ps/PSConstants.h"
// Menus/IgmShopMenus.cpp
// The in-game shop: one overview page, seven item pages, and five weapon and skill unlock pages.
#include "Menus/IgmShopExtendedMagsMenu.h"
#include "Menus/IgmUnlockSkillsMenu.h"
#include "Menus/IgmUnlockAssaultRiflesMenu.h"
#include "Menus/IgmUnlockSmgsMenu.h"
#include "Menus/IgmUnlockShotgunsMenu.h"
#include "Menus/IgmUnlockPistolsMenu.h"
#include "Menus/IgmShopSpecialMenu.h"
#include "Menus/IgmShopProtectionMenu.h"
#include "Menus/IgmShopExplosiveAmmunitionMenu.h"
#include "Menus/IgmShopAmunitionMenu.h"
#include "Menus/IgmShopBuyMoreCoinsMenu.h"
#include "Menus/IgmShopAmmoMenu.h"
#include "Menus/IgmShopMenu.h"
#include "Menus/IgmShopUnlocksMenu.h"
#include "Menus/ConfrimForActionMenuState.h"
#include "game/Application.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/CUpgradesManager.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/MyMenuFX.h"
#include "game/TrackingLog.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerManager.h"
#include "game/gxGameState.h"
#include <cstdio>
#include <cstring>

struct ShopItemInfo
{
    std::string name;
    int titleId;
    int descriptionId; // -1: the text is put together from weapon and damage
    int itemId;
};

struct UnlockDescription
{
    int m_unk_0;
    int damageId;
    int weaponId;
    int m_unk_C;
    bool dual;
};

struct CoinItemInfo
{
    std::string name;
    int cashPackageId;
};

ShopItemInfo *GetAmmoItemInfoIGM(int);
ShopItemInfo *GetExplosiveAmmoItemInfoIGM(int);
ShopItemInfo *GetProtectionItemInfoIGM(int);
ShopItemInfo *GetSpecialItemInfoIGM(int);
ShopItemInfo *GetExtendedMagItemInfoIGM(int);
ShopItemInfo *GetUnlockPistolsInfoIGM(int);
ShopItemInfo *GetUnlockShotgunsInfoIGM(int);
ShopItemInfo *GetUnlockSmgsInfoIGM(int);
ShopItemInfo *GetUnlockAssaultRiflesInfoIGM(int);
ShopItemInfo *GetUnlockSkillsInfoIGM(int);
CoinItemInfo *GetCoinItemInfoIGM(int);
UnlockDescription *GetUnlockPistolsDescriptionsIGM(int);
UnlockDescription *GetUnlockShotgunsDescriptionsIGM(int);
UnlockDescription *GetUnlockSmgsDescriptionsIGM(int);
UnlockDescription *GetUnlockAssaultRiflesDescriptionsIGM(int);

void FLASH_DBG(int, char *, ...);
void FormatNumber(char *, int, int, bool);
void GXCharToChar(char *, const char *, bool);

enum
{
    EVENT_SLIDE = 0,
    EVENT_CLICK = 2,

    BUTTON_BACK = 20,
    BUTTON_RESTART = 21,
    BUTTON_OPTIONS = 24,
    BUTTON_SHOP = 103,
    BUTTON_PROTECTION = 104,
    BUTTON_AMMUNITION = 105,
    BUTTON_SPECIALS = 106,
    BUTTON_COINS = 107,
    BUTTON_UNLOCKS = 108,
    BUTTON_PISTOLS = 109,
    BUTTON_SHOTGUNS = 110,
    BUTTON_SMGS = 111,
    BUTTON_ASSAULT_RIFLES = 112,
    BUTTON_SKILLS = 113,
    BUTTON_NORMAL_AMMO = 142,
    BUTTON_EXPLOSIVE_AMMO = 143,
    BUTTON_EXTENDED_MAGS = 144,
    BUTTON_ARMORY = 246,
    BUTTON_INVITE_FRIEND = 247,
    BUTTON_RESUME = 250
};

static const float SMALL_TEXT = 0.8f;

static const char *GetString(int id)
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    return strings->m_unk_0 + strings->m_unk_4[id];
}

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

void GoToPrevFlashMenuInStack(const char *menu, const char *root)
{
    FlashManager *flash = FlashManager::GetInstance();
    MenuFX::State *state = flash->m_myMenuFX->GetCurrentState();
    if (state == NULL)
        return;

    const char *name = state->pad_8;
    if (strstr(name, menu) != NULL || strstr(name, root) != NULL)
        return;

    while (strstr(name, root) == NULL)
    {
        flash->PopMenu(false);
        state = flash->m_myMenuFX->GetCurrentState();
        if (state == NULL)
            break;
        name = state->pad_8;
        if (strstr(name, menu) != NULL)
            break;
    }
}

const char *ReturnRightIgmMenuName()
{
    if (MpManager::GetInstance() && MpManager::Singleton->IsMultiplayerGame())
        return "MpInGameMenu";
    return "InGameMenuState";
}

void ReturnToGame()
{
    if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(2))
    {
        FlashManager::GetInstance()->PopToMenu(ReturnRightIgmMenuName(), false);
        CGameSettings::GetInstance()->Save();
        Application::GetInstance()->m_gxStateStack.PopState();
    }
    else if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(1))
    {
        FlashManager::GetInstance()->PopToMenu("Hud", false);
    }
}

namespace Menus {

bool IgmShopMenu::Notify(const MenuWidget *, int)
{
    return true;
}

IgmShopMenu::~IgmShopMenu()
{
}

void IgmShopMenu::Update()
{
    MenuState::Update();
}

void IgmShopMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void IgmShopMenu::ShowMoney()
{
    char text[32];
    FormatNumber(text, CGameProgress::GetInstance()->m_upgradesManager.m_unk_0, 31, true);
    FlashManager::GetInstance()->SetText("txt_credits", text, false);
}

IgmShopMenu::IgmShopMenu()
    : MenuState("IgmShopMenu")
{
    m_unk_90.push_back(12);
    m_unk_90.push_back(13);

    if (MpManager::GetInstance() && MpManager::Singleton->IsMultiplayerGame())
        m_unk_90.push_back(20);
    else
        m_unk_90.push_back(19);

    m_unk_5C.push_back(new FlashButton("btn_get_more_coins", BUTTON_COINS, "txt_get_more_coins", 905, false, false));
    m_unk_5C.push_back(new FlashButton("btn_protection", BUTTON_PROTECTION, "txt_protection", 907, false, false));
    m_unk_5C.push_back(new FlashButton("btn_ammunition", BUTTON_AMMUNITION, "txt_ammunition", 908, false, false));
    m_unk_5C.push_back(new FlashButton("btn_specials", BUTTON_SPECIALS, "txt_specials", 909, false, false));
    m_unk_5C.push_back(new FlashButton("btn_unlocks", BUTTON_UNLOCKS, "txt_unlocks", 910, false, false));
    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 764, false, false));
}

void IgmShopMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("shop_title", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);
    flash->SetVisible("btn_maimmenu_igm", false, false);
    flash->SetVisible("btn_resume", false, false);
    flash->SetVisible("btn_invitefriends", false, false);
    flash->SetVisible("btn_shop", false, false);
    flash->SetVisible("btn_options", false, false);
    flash->SetVisible("btn_armory", false, false);
    flash->SetVisible("btn_restart", false, false);

    if (MpManager::GetInstance()->IsMultiplayerGame())
    {
        FlashCharacter *playerName = new FlashCharacter("txt_playername", false);
        playerName->SetText(XPlayerManager::GetInstance()->pad_12, true);

        for (int i = 0; i < m_unk_5C.size(); ++i)
        {
            if (m_unk_5C[i]->m_unk_8 == BUTTON_INVITE_FRIEND)
            {
                if (MpManager::GetInstance()->IsBluetooth() || MpManager::GetInstance()->IsWiFi())
                    m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
                else
                    m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_0);
            }
        }
    }
    else
    {
        FlashCharacter *playerName = new FlashCharacter("txt_playername", false);
        playerName->SetText("", true);
    }

    flash->SetVisible("shop_title", true, false);
    flash->SetVisible("txt_playername", true, false);
    flash->SetVisible("txt_credits", true, false);
    flash->SetVisible("coins_icon", true, false);
    flash->SetVisible("protection_icon", true, false);
    flash->SetVisible("ammunition_icon", true, false);
    flash->SetVisible("specials_icon", true, false);
    flash->SetVisible("mc_credits", true, false);

    if (MpManager::GetInstance()->IsMultiplayerGame())
    {
        GetFlashEventManager()->GetObject(BUTTON_UNLOCKS)->SetState(FlashEventableObject::E_STATE_1);
        GetFlashEventManager()->GetObject(BUTTON_UNLOCKS)->SetState(FlashEventableObject::E_STATE_0);
        flash->SetVisible("unlocks_icon", true, false);
    }
    else
    {
        GetFlashEventManager()->GetObject(BUTTON_UNLOCKS)->SetState(FlashEventableObject::E_STATE_4);
        flash->SetVisible("unlocks_icon", false, false);
    }

    ShowMoney();
    GetFlashEventManager()->SetHandler(this);
}

void IgmShopMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_CLICK)
        return;

    switch (event.m_unk_20)
    {
    case BUTTON_COINS:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        TrackingLog::GetInstance()->AddEntry(1960, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1);
        if (CGameProgress::GetInstance()->m_upgradesManager.CanUseAppstore())
        {
            FlashManager::GetInstance()->PushMenu("IgmShopCoinsMenu", false);
            FLASH_DBG(8, "IGM_SHOP_GET_MORE_COINS");
        }
        else
        {
            FLASH_DBG(8, "CAN'T CONNECT TO APPSTORE");
            FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
            FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(17);
            FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
        }
        break;
    case BUTTON_PROTECTION:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("IgmShopProtection", false);
        FLASH_DBG(8, "IGM_SHOP_PROTECTION");
        break;
    case BUTTON_AMMUNITION:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("IgmShopAmmoMenu", false);
        FLASH_DBG(8, "IGM_SHOP_AMMUNITION");
        break;
    case BUTTON_SPECIALS:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("IgmShopSpecial", false);
        FLASH_DBG(8, "IGM_SHOP_SPEC_WEAPONS");
        break;
    case BUTTON_UNLOCKS:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "IGM_SHOP_GET_MORE_COINS");
        FlashManager::GetInstance()->PushMenu("IgmShopUnlocksMenu", false);
        break;
    case BUTTON_BACK:
        FLASH_DBG(8, "IGM_BACK");
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        break;
    case BUTTON_RESUME:
        FLASH_DBG(8, "IGM_RESUME");
        CGameSettings::GetInstance()->Save();
        ReturnToGame();
        break;
    case BUTTON_SHOP:
        FLASH_DBG(8, "IGM_SHOP");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack("IgmShopMenu", "Hud");
        break;
    case BUTTON_OPTIONS:
        FLASH_DBG(8, "IGM_OPTIONS");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmOptions", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_INVITE_FRIEND:
        FLASH_DBG(8, "IGM_INVITE_FRIEND");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("OnlineInviteFriendsMenu", false);
        break;
    case BUTTON_ARMORY:
        FLASH_DBG(8, "IGM_ARMORY");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IGMWeaponSelectMenu", false);
        break;
    case BUTTON_RESTART:
        FLASH_DBG(8, "IGM_RESTART");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmRestartMenu", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
}

bool IgmShopAmmoMenu::Notify(const MenuWidget *, int)
{
    return true;
}

IgmShopAmmoMenu::~IgmShopAmmoMenu()
{
}

void IgmShopAmmoMenu::Update()
{
    MenuState::Update();
}

void IgmShopAmmoMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void IgmShopAmmoMenu::ShowMoney()
{
    char text[32];
    FormatNumber(text, CGameProgress::GetInstance()->m_upgradesManager.m_unk_0, 31, true);
    FlashManager::GetInstance()->SetText("txt_credits", text, false);
}

IgmShopAmmoMenu::IgmShopAmmoMenu()
    : MenuState("IgmShopAmmoMenu")
{
    m_unk_90.push_back(13);
    m_unk_90.push_back(28);

    if (MpManager::GetInstance() && MpManager::Singleton->IsMultiplayerGame())
        m_unk_90.push_back(20);
    else
        m_unk_90.push_back(19);

    m_unk_5C.push_back(new FlashButton("btn_acategory1", BUTTON_NORMAL_AMMO, "txt_normalammo", 1061, false, false));
    m_unk_5C.push_back(new FlashButton("btn_acategory2", BUTTON_EXPLOSIVE_AMMO, "txt_explosiveammo", 1062, false, false));
    m_unk_5C.push_back(new FlashButton("btn_acategory3", BUTTON_EXTENDED_MAGS, "txt_extendedmags", 1286, false, false));
    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 84, false, false));
}

void IgmShopAmmoMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);

    ShowMoney();
    GetFlashEventManager()->SetHandler(this);

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_8 == BUTTON_INVITE_FRIEND)
        {
            if (MpManager::GetInstance()->IsBluetooth() || MpManager::GetInstance()->IsWiFi())
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
            else
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_0);
        }
    }
}

void IgmShopAmmoMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_CLICK)
        return;

    switch (event.m_unk_20)
    {
    case BUTTON_NORMAL_AMMO:
        FLASH_DBG(8, "IGM_SHOP_NORMAL_AMMO");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("IgmShopAmunitionMenu", false);
        break;
    case BUTTON_EXPLOSIVE_AMMO:
        FLASH_DBG(8, "IGM_SHOP_EXPLOSIVE_AMMO");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("IgmShopExplosiveAmunitionMenu", false);
        break;
    case BUTTON_EXTENDED_MAGS:
        FLASH_DBG(8, "IGM_SHOP_EXTENDED_MAGS");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("IgmShopExtendedMagsMenu", false);
        break;
    case BUTTON_BACK:
        FLASH_DBG(8, "IGM_BACK");
        FlashManager::GetInstance()->PopMenu(false);
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_RESUME:
        FLASH_DBG(8, "IGM_RESUME");
        CGameSettings::GetInstance()->Save();
        ReturnToGame();
        break;
    case BUTTON_SHOP:
        FLASH_DBG(8, "IGM_SHOP");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack("IgmShopMenu", "Hud");
        break;
    case BUTTON_OPTIONS:
        FLASH_DBG(8, "IGM_OPTIONS");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmOptions", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_INVITE_FRIEND:
        FLASH_DBG(8, "IGM_INVITE_FRIEND");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("OnlineInviteFriendsMenu", false);
        break;
    case BUTTON_ARMORY:
        FLASH_DBG(8, "IGM_ARMORY");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IGMWeaponSelectMenu", false);
        break;
    case BUTTON_RESTART:
        FLASH_DBG(8, "IGM_RESTART");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmRestartMenu", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
}

bool IgmShopUnlocksMenu::Notify(const MenuWidget *, int)
{
    return true;
}

IgmShopUnlocksMenu::~IgmShopUnlocksMenu()
{
}

void IgmShopUnlocksMenu::Update()
{
    MenuState::Update();
}

void IgmShopUnlocksMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void IgmShopUnlocksMenu::ShowMoney()
{
    char text[32];
    FormatNumber(text, CGameProgress::GetInstance()->m_upgradesManager.m_unk_0, 31, true);
    FlashManager::GetInstance()->SetText("txt_credits", text, false);
}

IgmShopUnlocksMenu::IgmShopUnlocksMenu()
    : MenuState("IgmShopUnlocksMenu")
{
    m_unk_C8 = false;
    m_unk_CC = 0;
    m_unk_D4 = 0;
    m_unk_90.push_back(13);
    m_unk_90.push_back(22);

    if (MpManager::GetInstance() && MpManager::Singleton->IsMultiplayerGame())
        m_unk_90.push_back(20);
    else
        m_unk_90.push_back(19);

    m_unk_5C.push_back(new FlashButton("btn_upistols", BUTTON_PISTOLS, "txt_pistols", 1063, false, false));
    m_unk_5C.push_back(new FlashButton("btn_ushotguns", BUTTON_SHOTGUNS, "txt_shotguns", 1064, false, false));
    m_unk_5C.push_back(new FlashButton("btn_usmgs", BUTTON_SMGS, "txt_smgs", 1065, false, false));
    m_unk_5C.push_back(new FlashButton("btn_uassault", BUTTON_ASSAULT_RIFLES, "txt_assaultrifles", 1066, false, false));
    m_unk_5C.push_back(new FlashButton("btn_uskills", BUTTON_SKILLS, "txt_skills", 620, false, false));
    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 764, false, false));
}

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
    GetFlashEventManager()->SetHandler(this);

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_8 == BUTTON_INVITE_FRIEND)
        {
            if (MpManager::GetInstance()->IsBluetooth() || MpManager::GetInstance()->IsWiFi())
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
            else
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_0);
        }
    }
}

void IgmShopUnlocksMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_CLICK)
        return;

    switch (event.m_unk_20)
    {
    case BUTTON_PISTOLS:
        FLASH_DBG(8, "IGM_UNLOCK_PISTOLS");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("IgmUnlockPistolsMenu", false);
        break;
    case BUTTON_SHOTGUNS:
        FLASH_DBG(8, "IGM_UNLOCK_SHOTGUNS");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("IgmUnlockShotgunsMenu", false);
        break;
    case BUTTON_SMGS:
        FLASH_DBG(8, "IGM_UNLOCK_SMGS");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("IgmUnlockSmgsMenu", false);
        break;
    case BUTTON_ASSAULT_RIFLES:
        FLASH_DBG(8, "IGM_UNLOCK_ASSAULT_RIFLES");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("IgmUnlockAssaultRiflesMenu", false);
        break;
    case BUTTON_SKILLS:
        FLASH_DBG(8, "IGM_UNLOCK_SKILLS");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("IgmUnlockSkillsMenu", false);
        break;
    case BUTTON_BACK:
        FLASH_DBG(8, "IGM_BACK");
        FlashManager::GetInstance()->PopMenu(false);
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_RESUME:
        FLASH_DBG(8, "IGM_RESUME");
        CGameSettings::GetInstance()->Save();
        ReturnToGame();
        break;
    case BUTTON_SHOP:
        FLASH_DBG(8, "IGM_SHOP");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack("IgmShopMenu", "Hud");
        break;
    case BUTTON_OPTIONS:
        FLASH_DBG(8, "IGM_OPTIONS");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmOptions", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_INVITE_FRIEND:
        FLASH_DBG(8, "IGM_INVITE_FRIEND");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("OnlineInviteFriendsMenu", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_ARMORY:
        FLASH_DBG(8, "IGM_ARMORY");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IGMWeaponSelectMenu", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_RESTART:
        FLASH_DBG(8, "IGM_RESTART");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmRestartMenu", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
}

bool IgmShopExtendedMagsMenu::Notify(const MenuWidget *, int)
{
    return true;
}

IgmShopExtendedMagsMenu::~IgmShopExtendedMagsMenu()
{
}

void IgmShopExtendedMagsMenu::FocusLowerControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    const int count = arrow->GetItemCount();
    if (focused >= count - 1)
        return;

    if (current + 1 == focused && current < count - 2)
    {
        arrow->GoForward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused + 1);
}

void IgmShopExtendedMagsMenu::FocusUpperControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    if (focused <= 0)
        return;

    if (current - 1 == focused && current > 1)
    {
        arrow->GoBackward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused - 1);
}

void IgmShopExtendedMagsMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_unk_20 == 0)
        return;

    if (m_unk_A4 != -1 && m_unk_5C[m_unk_A4]->m_unk_8 == event.m_unk_20)
        return;

    const int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->GetCurrentMenuIndex();

    int index = 0;
    for (std::vector<FlashEventableObject *>::const_iterator it = m_unk_5C.begin(); it != m_unk_5C.end(); ++it)
    {
        if ((*it)->m_unk_8 == event.m_unk_20)
            break;
        ++index;
    }

    // only the item in the middle, its neighbours and the back button react
    if (index != current && index != current - 1 && index != current + 1 && index != m_unk_B0)
        return;

    if (m_unk_A4 != -1)
    {
        FlashEventableObject *previous = m_unk_5C[m_unk_A4];
        if (previous->m_unk_8 == event.m_unk_20)
            return;
        if (previous->m_unk_4 == FlashEventableObject::E_STATE_8)
            previous->SetState(FlashEventableObject::E_STATE_0);
        m_unk_A4 = -1;
    }

    m_unk_A4 = index;
    if (index != -1)
        m_unk_5C[index]->SetState(FlashEventableObject::E_STATE_8);
}

void IgmShopExtendedMagsMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void IgmShopExtendedMagsMenu::ShowMoney()
{
    char text[32];
    FormatNumber(text, CGameProgress::GetInstance()->m_upgradesManager.m_unk_0, 31, true);
    FlashManager::GetInstance()->SetText("txt_credits", text, false);
}

void IgmShopExtendedMagsMenu::Update()
{
    MenuState::Update();
    if (!m_unk_C1)
        return;

    m_unk_C4 += Application::GetInstance()->m_unk_74;
    if (m_unk_C4 > 299)
        UpdateButtonPositions();
}

void IgmShopExtendedMagsMenu::UpdateButtonPositions()
{
    m_unk_C1 = false;
    m_unk_C4 = 0;

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        const int id = m_unk_5C[i]->m_unk_8;
        if (m_unk_5C[i]->m_unk_C == 0 && (id >= 175 && id <= 180))
        {
            glitch::core::recti *bounds = &m_unk_5C[i]->GetBounds();
            glitch::core::position2d<int> pos = m_unk_5C[i]->GetPos();
            m_unk_5C[i]->SetBounds(bounds, pos.X, pos.Y);

            // only the item in the middle and its neighbours can be pressed
            const int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->GetCurrentMenuIndex();
            const bool isVisible = i == current || i == current - 1 || i == current + 1;
            if (isVisible)
            {
                ShopItemInfo info = *GetExtendedMagItemInfoIGM(id - m_unk_C8);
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

void IgmShopExtendedMagsMenu::ShowConfirmDialog(int id)
{
    if (id < 175 || id > 180)
        return;

    ShopItemInfo info = *GetExtendedMagItemInfoIGM(id - m_unk_C8);
    if (!CGameProgress::GetInstance()->m_upgradesManager.IsItemAvailableForPurchase(info.itemId))
        return;

    if (CGameProgress::GetInstance()->m_upgradesManager.CanAffordItem(info.itemId))
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedItemId(info.itemId);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(4);
    }
    else
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(13);
    }
    FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
}

void IgmShopExtendedMagsMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_SLIDE)
    {
        if (event.m_unk_20 == 171)
        {
            FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(171));
            if (!event.m_unk_24)
                arrow->Slide(event.m_unk_18, event.m_unk_1C);
        }
        return;
    }

    if (event.m_unk_C != EVENT_CLICK)
        return;

    FlashManager::GetInstance();
    switch (event.m_unk_20)
    {
    case 175:
        FLASH_DBG(8, "IGM_SHOP_M_ITEM1");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(175);
        break;
    case 176:
        FLASH_DBG(8, "IGM_SHOP_M_ITEM2");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(176);
        break;
    case 177:
        FLASH_DBG(8, "IGM_SHOP_M_ITEM3");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(177);
        break;
    case 178:
        FLASH_DBG(8, "IGM_SHOP_M_ITEM4");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(178);
        break;
    case 179:
        FLASH_DBG(8, "IGM_SHOP_M_ITEM5");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(179);
        break;
    case 180:
        FLASH_DBG(8, "IGM_SHOP_M_ITEM6");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(180);
        break;
    case 171:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(171));
        arrow->EndSlide(false);
        FLASH_DBG(8, "ST_ARM_SLIDE %d", arrow->GetCurrentMenuIndex());
        break;
    }
    case 173:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!arrow->IsSlideingNow() && !m_unk_C1)
        {
            if (arrow->GetCurrentMenuIndex() < arrow->GetItemCount() - 2)
            {
                arrow->GoForward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_FORWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 < arrow->GetCurrentMenuIndex() - 1)
                    FocusButton(arrow->GetCurrentMenuIndex() - 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_FORWARD WONT ACTIVATE PRESSED VIA SLIDE ");
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case 172:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!arrow->IsSlideingNow() && !m_unk_C1)
        {
            if (arrow->GetCurrentMenuIndex() > 1)
            {
                arrow->GoBackward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_BACKWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 > arrow->GetCurrentMenuIndex() + 1)
                    FocusButton(arrow->GetCurrentMenuIndex() + 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_BACKWARD WONT ACTIVATE PRESSED VIA SLIDE ");
            arrow->RefreshMenuButtons();
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case BUTTON_BACK:
        FLASH_DBG(8, "IGM_BACK");
        FlashManager::GetInstance()->PopMenu(false);
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_RESUME:
        FLASH_DBG(8, "IGM_RESUME");
        CGameSettings::GetInstance()->Save();
        ReturnToGame();
        break;
    case BUTTON_SHOP:
        FLASH_DBG(8, "IGM_SHOP");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack("IgmShopMenu", "Hud");
        break;
    case BUTTON_OPTIONS:
        FLASH_DBG(8, "IGM_OPTIONS");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmOptions", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_INVITE_FRIEND:
        FLASH_DBG(8, "IGM_INVITE_FRIEND");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("OnlineInviteFriendsMenu", false);
        break;
    case BUTTON_ARMORY:
        FLASH_DBG(8, "IGM_ARMORY");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IGMWeaponSelectMenu", false);
        break;
    case BUTTON_RESTART:
        FLASH_DBG(8, "IGM_RESTART");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmRestartMenu", false);
        break;
    }
}

void IgmShopExtendedMagsMenu::SetItemTexts()
{
    FlashManager *flash = FlashManager::GetInstance();
    ShopItemInfo info;
    std::string fieldName;
    std::string soldName;

    char sold[64];
    GXCharToChar(sold, GetString(1156), false);

    for (int i = 0; i < 6; ++i)
    {
        info = *GetExtendedMagItemInfoIGM(i);

        char text[1024];
        GXCharToChar(text, GetString(info.titleId), false);
        fieldName = "txt_" + info.name + "_name";
        flash->SetText(fieldName.c_str(), text, false, Application::GetInstance()->m_unk_88 == 9);
        flash->SetVisible(fieldName.c_str(), true, false);

        GXCharToChar(text, GetString(info.descriptionId), false);
        fieldName = "txt_" + info.name + "_desc";
        flash->SetText(fieldName.c_str(), text, false);
        flash->SetVisible(fieldName.c_str(), true, false);

        char price[16];
        FormatNumber(price, CGameProgress::GetInstance()->m_upgradesManager.GetItemCost(info.itemId), 15, true);
        fieldName = "txt_" + info.name + "_price";
        flash->SetText(fieldName.c_str(), price, false);
        flash->SetVisible(fieldName.c_str(), true, false);

        const bool isSold = !CGameProgress::GetInstance()->m_upgradesManager.IsItemAvailableForPurchase(info.itemId);
        soldName = info.name + "_sold";
        flash->SetVisible(soldName.c_str(), isSold, false);
        fieldName = "txt_" + soldName;
        flash->SetVisible(fieldName.c_str(), isSold, false);
        const int language = Application::GetInstance()->m_unk_88;
        flash->SetTextScaled(fieldName.c_str(), sold, false, language == 6 || language == 9 ? SMALL_TEXT : 1.0f);
    }
}

void IgmShopExtendedMagsMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);

    char title[1024];
    GXCharToChar(title, GetString(1285), false);
    flash->SetText("txt_extitle", title, false, true);
    flash->SetVisible("txt_extitle", true, false);

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    arrow->AddMenuBtnsForEvents();
    arrow->RefreshMenuButtons();

    UpdateButtonPositions();
    ShowMoney();
    SetItemTexts();

    GetFlashEventManager()->SetHandler(this);

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_8 == BUTTON_INVITE_FRIEND)
        {
            if (MpManager::GetInstance()->IsBluetooth() || MpManager::GetInstance()->IsWiFi())
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
            else
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_0);
        }
    }
}

void IgmShopExtendedMagsMenu::InitButtons()
{
    std::string buttonName;
    ShopItemInfo info;
    std::vector<std::string> names;

    for (int i = 0; i < 6; ++i)
    {
        info = *GetExtendedMagItemInfoIGM(i);
        buttonName = "btn_" + info.name;
        FlashEventableObject *button = new FlashButton(buttonName.c_str(), i + m_unk_C8, NULL, -1, false, false);
        m_unk_5C.push_back(button);
        names.push_back(buttonName);
    }

    FlashArrowMenu *arrow = new FlashArrowMenu("btn_extended_arrow_up", 172, "btn_extended_arrow_down", 173, names, 10, 1, false, 171, true);
    arrow->SetOffset(1, 1);
    arrow->SetDirection(true);
    m_unk_5C.push_back(arrow);
    m_unk_CC = static_cast<int>(m_unk_5C.size()) - 1;

    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 764, false, false));
}

IgmShopExtendedMagsMenu::IgmShopExtendedMagsMenu()
    : MenuState("IgmShopExtendedMagsMenu")
{
    m_unk_C1 = false;
    m_unk_C4 = 0;
    m_unk_C8 = 175;
    m_unk_90.push_back(32);
    m_unk_90.push_back(13);

    if (MpManager::GetInstance() && MpManager::Singleton->IsMultiplayerGame())
        m_unk_90.push_back(20);
    else
        m_unk_90.push_back(19);

    InitButtons();
}

bool IgmUnlockSkillsMenu::Notify(const MenuWidget *, int)
{
    return true;
}

IgmUnlockSkillsMenu::~IgmUnlockSkillsMenu()
{
}

void IgmUnlockSkillsMenu::FocusLowerControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    const int count = arrow->GetItemCount();
    if (focused >= count - 1)
        return;

    if (current + 1 == focused && current < count - 2)
    {
        arrow->GoForward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused + 1);
}

void IgmUnlockSkillsMenu::FocusUpperControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    if (focused <= 0)
        return;

    if (current - 1 == focused && current > 1)
    {
        arrow->GoBackward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused - 1);
}

void IgmUnlockSkillsMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_unk_20 == 0)
        return;

    if (m_unk_A4 != -1 && m_unk_5C[m_unk_A4]->m_unk_8 == event.m_unk_20)
        return;

    const int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->GetCurrentMenuIndex();

    int index = 0;
    for (std::vector<FlashEventableObject *>::const_iterator it = m_unk_5C.begin(); it != m_unk_5C.end(); ++it)
    {
        if ((*it)->m_unk_8 == event.m_unk_20)
            break;
        ++index;
    }

    // only the item in the middle, its neighbours and the back button react
    if (index != current && index != current - 1 && index != current + 1 && index != m_unk_B0)
        return;

    if (m_unk_A4 != -1)
    {
        FlashEventableObject *previous = m_unk_5C[m_unk_A4];
        if (previous->m_unk_8 == event.m_unk_20)
            return;
        if (previous->m_unk_4 == FlashEventableObject::E_STATE_8)
            previous->SetState(FlashEventableObject::E_STATE_0);
        m_unk_A4 = -1;
    }

    m_unk_A4 = index;
    if (index != -1)
        m_unk_5C[index]->SetState(FlashEventableObject::E_STATE_8);
}

void IgmUnlockSkillsMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void IgmUnlockSkillsMenu::ShowMoney()
{
    char text[32];
    FormatNumber(text, CGameProgress::GetInstance()->m_upgradesManager.m_unk_0, 31, true);
    FlashManager::GetInstance()->SetText("txt_credits", text, false);
}

void IgmUnlockSkillsMenu::Update()
{
    MenuState::Update();
    if (!m_unk_C1)
        return;

    m_unk_C4 += Application::GetInstance()->m_unk_74;
    if (m_unk_C4 > 299)
        UpdateButtonPositions();
}

void IgmUnlockSkillsMenu::UpdateButtonPositions()
{
    m_unk_C1 = false;
    m_unk_C4 = 0;

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        const int id = m_unk_5C[i]->m_unk_8;
        if (m_unk_5C[i]->m_unk_C == 0 && (id >= 229 && id <= 243))
        {
            glitch::core::recti *bounds = &m_unk_5C[i]->GetBounds();
            glitch::core::position2d<int> pos = m_unk_5C[i]->GetPos();
            m_unk_5C[i]->SetBounds(bounds, pos.X, pos.Y);

            // only the item in the middle and its neighbours can be pressed
            const int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->GetCurrentMenuIndex();
            const bool isVisible = i == current || i == current - 1 || i == current + 1;
            if (isVisible)
            {
                ShopItemInfo info = *GetUnlockSkillsInfoIGM(id - m_unk_C8);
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

void IgmUnlockSkillsMenu::ShowConfirmDialog(int id)
{
    if (id < 229 || id > 243)
        return;

    ShopItemInfo info = *GetUnlockSkillsInfoIGM(id - m_unk_C8);
    if (!CGameProgress::GetInstance()->m_upgradesManager.IsItemAvailableForPurchase(info.itemId))
        return;

    if (CGameProgress::GetInstance()->m_upgradesManager.IsItemLockedForPurchase(info.itemId))
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedItemId(info.itemId);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(14);
    }
    else if (CGameProgress::GetInstance()->m_upgradesManager.CanAffordItem(info.itemId))
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedItemId(info.itemId);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(4);
    }
    else
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(13);
    }
    FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
}

void IgmUnlockSkillsMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_SLIDE)
    {
        if (event.m_unk_20 == 225)
        {
            FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(225));
            if (!event.m_unk_24)
                arrow->Slide(event.m_unk_18, event.m_unk_1C);
        }
        return;
    }

    if (event.m_unk_C != EVENT_CLICK)
        return;

    FlashManager::GetInstance();
    const int id = event.m_unk_20;
    if (id >= 229 && id <= 243)
    {
        FLASH_DBG(8, "IGM_UNLOCK_SKILLS_ITEM%i", id - 229 + 1);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(id);
        return;
    }

    switch (id)
    {
    case 225:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(225));
        arrow->EndSlide(false);
        FLASH_DBG(8, "ST_ARM_SLIDE %d", arrow->GetCurrentMenuIndex());
        break;
    }
    case 227:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!arrow->IsSlideingNow() && !m_unk_C1)
        {
            if (arrow->GetCurrentMenuIndex() < arrow->GetItemCount() - 2)
            {
                arrow->GoForward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_FORWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 < arrow->GetCurrentMenuIndex() - 1)
                    FocusButton(arrow->GetCurrentMenuIndex() - 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_FORWARD WONT ACTIVATE PRESSED VIA SLIDE ");
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case 226:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!arrow->IsSlideingNow() && !m_unk_C1)
        {
            if (arrow->GetCurrentMenuIndex() > 1)
            {
                arrow->GoBackward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_BACKWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 > arrow->GetCurrentMenuIndex() + 1)
                    FocusButton(arrow->GetCurrentMenuIndex() + 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_BACKWARD WONT ACTIVATE PRESSED VIA SLIDE ");
            arrow->RefreshMenuButtons();
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case BUTTON_BACK:
        FLASH_DBG(8, "IGM_BACK");
        FlashManager::GetInstance()->PopMenu(false);
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_RESUME:
        FLASH_DBG(8, "IGM_RESUME");
        CGameSettings::GetInstance()->Save();
        ReturnToGame();
        break;
    case BUTTON_SHOP:
        FLASH_DBG(8, "IGM_SHOP");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack("IgmShopMenu", "Hud");
        break;
    case BUTTON_OPTIONS:
        FLASH_DBG(8, "IGM_OPTIONS");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmOptions", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_INVITE_FRIEND:
        FLASH_DBG(8, "IGM_INVITE_FRIEND");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("OnlineInviteFriendsMenu", false);
        break;
    case BUTTON_ARMORY:
        FLASH_DBG(8, "IGM_ARMORY");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IGMWeaponSelectMenu", false);
        break;
    case BUTTON_RESTART:
        FLASH_DBG(8, "IGM_RESTART");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmRestartMenu", false);
        break;
    }
}

void IgmUnlockSkillsMenu::SetItemTexts()
{
    FlashManager *flash = FlashManager::GetInstance();
    ShopItemInfo info;
    std::string fieldName;
    std::string soldName;

    char sold[64];
    GXCharToChar(sold, GetString(1156), false);

    for (int i = 0; i < 15; ++i)
    {
        info = *GetUnlockSkillsInfoIGM(i);

        char text[1024];
        GXCharToChar(text, GetString(info.titleId), false);
        fieldName = "txt_" + info.name + "_name";
        if (Application::GetInstance()->m_unk_88 == 9 &&
            (info.name == "uitem36" || info.name == "uitem37" || info.name == "uitem38"))
            flash->SetTextScaled(fieldName.c_str(), text, false, 0.6f);
        else
            flash->SetText(fieldName.c_str(), text, false, Application::GetInstance()->m_unk_88 == 9);
        flash->SetVisible(fieldName.c_str(), true, false);

        if (info.descriptionId != -1)
            GXCharToChar(text, GetString(info.descriptionId), false);
        else
            text[0] = 0;
        fieldName = "txt_" + info.name + "_desc";
        float scale;
        if (Application::GetInstance()->m_unk_88 == 6)
            scale = 0.7f;
        else if (Application::GetInstance()->m_unk_88 == 5)
            scale = 0.7f;
        else if (Application::GetInstance()->m_unk_88 == 3)
            scale = 0.9f;
        else if (Application::GetInstance()->m_unk_88 == 1)
            scale = 0.9f;
        else if (Application::GetInstance()->m_unk_88 == 9 && (info.name == "uitem30" || info.name == "uitem31" || info.name == "uitem32"))
            scale = 0.7f;
        else if (Application::GetInstance()->m_unk_88 == 0 && (info.name == "uitem25" || info.name == "uitem26"))
            scale = 0.9f;
        else if (Application::GetInstance()->m_unk_88 == 9)
            scale = SMALL_TEXT;
        else
            scale = 1.0f;
        flash->SetTextScaled(fieldName.c_str(), text, false, scale);
        flash->SetVisible(fieldName.c_str(), true, false);

        char price[16];
        FormatNumber(price, CGameProgress::GetInstance()->m_upgradesManager.GetItemCost(info.itemId), 15, true);
        fieldName = "txt_" + info.name + "_price";
        flash->SetText(fieldName.c_str(), price, false);
        flash->SetVisible(fieldName.c_str(), true, false);

        const bool isSold = !CGameProgress::GetInstance()->m_upgradesManager.IsItemAvailableForPurchase(info.itemId);
        soldName = info.name + "_sold";
        flash->SetVisible(soldName.c_str(), isSold, false);
        fieldName = "txt_" + soldName;
        flash->SetVisible(fieldName.c_str(), isSold, false);
        const int language = Application::GetInstance()->m_unk_88;
        flash->SetTextScaled(fieldName.c_str(), sold, false, language == 6 || language == 9 ? SMALL_TEXT : 1.0f);
    }
}

void IgmUnlockSkillsMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);

    char title[1024];
    GXCharToChar(title, GetString(620), false);
    flash->SetText("txt_uskillstitle", title, false);
    flash->SetVisible("txt_uskillstitle", true, false);

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    arrow->AddMenuBtnsForEvents();
    arrow->RefreshMenuButtons();

    UpdateButtonPositions();
    ShowMoney();
    SetItemTexts();

    GetFlashEventManager()->SetHandler(this);

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_8 == BUTTON_INVITE_FRIEND)
        {
            if (MpManager::GetInstance()->IsBluetooth() || MpManager::GetInstance()->IsWiFi())
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
            else
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_0);
        }
    }
}

void IgmUnlockSkillsMenu::InitButtons()
{
    std::string buttonName;
    ShopItemInfo info;
    std::vector<std::string> names;

    for (int i = 0; i < 15; ++i)
    {
        info = *GetUnlockSkillsInfoIGM(i);
        buttonName = "btn_" + info.name;
        FlashEventableObject *button = new FlashButton(buttonName.c_str(), i + m_unk_C8, NULL, -1, false, false);
        m_unk_5C.push_back(button);
        names.push_back(buttonName);
    }

    FlashArrowMenu *arrow = new FlashArrowMenu("btn_uskills_arrow_up", 226, "btn_uskills_arrow_down", 227, names, 7, 1, false, 225, true);
    arrow->SetOffset(1, 1);
    arrow->SetDirection(true);
    m_unk_5C.push_back(arrow);
    m_unk_CC = static_cast<int>(m_unk_5C.size()) - 1;

    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 764, false, false));
}

IgmUnlockSkillsMenu::IgmUnlockSkillsMenu()
    : MenuState("IgmUnlockSkillsMenu")
{
    m_unk_C1 = false;
    m_unk_C4 = 0;
    m_unk_C8 = 229;
    m_unk_90.push_back(27);
    m_unk_90.push_back(13);

    if (MpManager::GetInstance() && MpManager::Singleton->IsMultiplayerGame())
        m_unk_90.push_back(20);
    else
        m_unk_90.push_back(19);

    InitButtons();
}

bool IgmUnlockAssaultRiflesMenu::Notify(const MenuWidget *, int)
{
    return true;
}

IgmUnlockAssaultRiflesMenu::~IgmUnlockAssaultRiflesMenu()
{
}

void IgmUnlockAssaultRiflesMenu::FocusLowerControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    const int count = arrow->GetItemCount();
    if (focused >= count - 1)
        return;

    if (current + 1 == focused && current < count - 2)
    {
        arrow->GoForward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused + 1);
}

void IgmUnlockAssaultRiflesMenu::FocusUpperControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    if (focused <= 0)
        return;

    if (current - 1 == focused && current > 1)
    {
        arrow->GoBackward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused - 1);
}

void IgmUnlockAssaultRiflesMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_unk_20 == 0)
        return;

    if (m_unk_A4 != -1 && m_unk_5C[m_unk_A4]->m_unk_8 == event.m_unk_20)
        return;

    const int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->GetCurrentMenuIndex();

    int index = 0;
    for (std::vector<FlashEventableObject *>::const_iterator it = m_unk_5C.begin(); it != m_unk_5C.end(); ++it)
    {
        if ((*it)->m_unk_8 == event.m_unk_20)
            break;
        ++index;
    }

    // only the item in the middle, its neighbours and the back button react
    if (index != current && index != current - 1 && index != current + 1 && index != m_unk_B0)
        return;

    if (m_unk_A4 != -1)
    {
        FlashEventableObject *previous = m_unk_5C[m_unk_A4];
        if (previous->m_unk_8 == event.m_unk_20)
            return;
        if (previous->m_unk_4 == FlashEventableObject::E_STATE_8)
            previous->SetState(FlashEventableObject::E_STATE_0);
        m_unk_A4 = -1;
    }

    m_unk_A4 = index;
    if (index != -1)
        m_unk_5C[index]->SetState(FlashEventableObject::E_STATE_8);
}

void IgmUnlockAssaultRiflesMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void IgmUnlockAssaultRiflesMenu::ShowMoney()
{
    char text[32];
    FormatNumber(text, CGameProgress::GetInstance()->m_upgradesManager.m_unk_0, 31, true);
    FlashManager::GetInstance()->SetText("txt_credits", text, false);
}

void IgmUnlockAssaultRiflesMenu::Update()
{
    MenuState::Update();
    if (!m_unk_C1)
        return;

    m_unk_C4 += Application::GetInstance()->m_unk_74;
    if (m_unk_C4 > 299)
        UpdateButtonPositions();
}

void IgmUnlockAssaultRiflesMenu::UpdateButtonPositions()
{
    m_unk_C1 = false;
    m_unk_C4 = 0;

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        const int id = m_unk_5C[i]->m_unk_8;
        if (m_unk_5C[i]->m_unk_C == 0 && (id >= 219 && id <= 223))
        {
            glitch::core::recti *bounds = &m_unk_5C[i]->GetBounds();
            glitch::core::position2d<int> pos = m_unk_5C[i]->GetPos();
            m_unk_5C[i]->SetBounds(bounds, pos.X, pos.Y);

            // only the item in the middle and its neighbours can be pressed
            const int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->GetCurrentMenuIndex();
            const bool isVisible = i == current || i == current - 1 || i == current + 1;
            if (isVisible)
            {
                ShopItemInfo info = *GetUnlockAssaultRiflesInfoIGM(id - m_unk_C8);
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

void IgmUnlockAssaultRiflesMenu::ShowConfirmDialog(int id)
{
    if (id < 219 || id > 223)
        return;

    ShopItemInfo info = *GetUnlockAssaultRiflesInfoIGM(id - m_unk_C8);
    if (!CGameProgress::GetInstance()->m_upgradesManager.IsItemAvailableForPurchase(info.itemId))
        return;

    if (CGameProgress::GetInstance()->m_upgradesManager.CanAffordItem(info.itemId))
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedItemId(info.itemId);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(4);
    }
    else
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(13);
    }
    FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
}

void IgmUnlockAssaultRiflesMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_SLIDE)
    {
        if (event.m_unk_20 == 215)
        {
            FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(215));
            if (!event.m_unk_24)
                arrow->Slide(event.m_unk_18, event.m_unk_1C);
        }
        return;
    }

    if (event.m_unk_C != EVENT_CLICK)
        return;

    FlashManager::GetInstance();
    const int id = event.m_unk_20;
    if (id >= 219 && id <= 223)
    {
        FLASH_DBG(8, "IGM_UNLOCK_ASSAULT_ITEM%i", id - 219 + 1);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(id);
        return;
    }

    switch (id)
    {
    case 215:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(215));
        arrow->EndSlide(false);
        FLASH_DBG(8, "ST_ARM_SLIDE %d", arrow->GetCurrentMenuIndex());
        break;
    }
    case 217:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!arrow->IsSlideingNow() && !m_unk_C1)
        {
            if (arrow->GetCurrentMenuIndex() < arrow->GetItemCount() - 2)
            {
                arrow->GoForward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_FORWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 < arrow->GetCurrentMenuIndex() - 1)
                    FocusButton(arrow->GetCurrentMenuIndex() - 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_FORWARD WONT ACTIVATE PRESSED VIA SLIDE ");
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case 216:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!arrow->IsSlideingNow() && !m_unk_C1)
        {
            if (arrow->GetCurrentMenuIndex() > 1)
            {
                arrow->GoBackward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_BACKWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 > arrow->GetCurrentMenuIndex() + 1)
                    FocusButton(arrow->GetCurrentMenuIndex() + 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_BACKWARD WONT ACTIVATE PRESSED VIA SLIDE ");
            arrow->RefreshMenuButtons();
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case BUTTON_BACK:
        FLASH_DBG(8, "IGM_BACK");
        FlashManager::GetInstance()->PopMenu(false);
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_RESUME:
        FLASH_DBG(8, "IGM_RESUME");
        CGameSettings::GetInstance()->Save();
        ReturnToGame();
        break;
    case BUTTON_SHOP:
        FLASH_DBG(8, "IGM_SHOP");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack("IgmShopMenu", "Hud");
        break;
    case BUTTON_OPTIONS:
        FLASH_DBG(8, "IGM_OPTIONS");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmOptions", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_INVITE_FRIEND:
        FLASH_DBG(8, "IGM_INVITE_FRIEND");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("OnlineInviteFriendsMenu", false);
        break;
    case BUTTON_ARMORY:
        FLASH_DBG(8, "IGM_ARMORY");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IGMWeaponSelectMenu", false);
        break;
    case BUTTON_RESTART:
        FLASH_DBG(8, "IGM_RESTART");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmRestartMenu", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
}

void IgmUnlockAssaultRiflesMenu::SetItemTexts()
{
    FlashManager *flash = FlashManager::GetInstance();
    ShopItemInfo info;
    std::string fieldName;
    std::string soldName;

    char damage[32];
    GXCharToChar(damage, GetString(622), false);
    char weapon[32];
    GXCharToChar(weapon, GetString(624), false);
    char sold[64];
    GXCharToChar(sold, GetString(1156), false);

    for (int i = 0; i < 5; ++i)
    {
        info = *GetUnlockAssaultRiflesInfoIGM(i);
        UnlockDescription description = *GetUnlockAssaultRiflesDescriptionsIGM(i);

        char text[1024];
        GXCharToChar(text, GetString(info.titleId), false);
        fieldName = "txt_" + info.name + "_name";
        flash->SetText(fieldName.c_str(), text, false, Application::GetInstance()->m_unk_88 == 9);
        flash->SetVisible(fieldName.c_str(), true, false);

        if (info.descriptionId != -1)
        {
            GXCharToChar(text, GetString(info.descriptionId), false);
        }
        else
        {
            char weaponText[32];
            GXCharToChar(weaponText, GetString(description.weaponId), false);
            char damageText[32];
            GXCharToChar(damageText, GetString(description.damageId), false);
            if (description.dual)
                strcat(damageText, "x2");

            text[0] = 0;
            strcat(text, damage);
            strcat(text, ": ");
            strcat(text, weaponText);
            strcat(text, "\n");
            strcat(text, weapon);
            strcat(text, ": ");
            strcat(text, damageText);
        }

        float scale = 1.0f;
        if (Application::GetInstance()->m_unk_88 == 5 || Application::GetInstance()->m_unk_88 == 9)
            scale = SMALL_TEXT;
        fieldName = "txt_" + info.name + "_desc";
        flash->SetTextScaled(fieldName.c_str(), text, false, scale);
        flash->SetVisible(fieldName.c_str(), true, false);

        char price[16];
        FormatNumber(price, CGameProgress::GetInstance()->m_upgradesManager.GetItemCost(info.itemId), 15, true);
        fieldName = "txt_" + info.name + "_price";
        flash->SetText(fieldName.c_str(), price, false);
        flash->SetVisible(fieldName.c_str(), true, false);

        const bool isSold = !CGameProgress::GetInstance()->m_upgradesManager.IsItemAvailableForPurchase(info.itemId);
        soldName = info.name + "_sold";
        flash->SetVisible(soldName.c_str(), isSold, false);
        fieldName = "txt_" + soldName;
        flash->SetVisible(fieldName.c_str(), isSold, false);
        const int language = Application::GetInstance()->m_unk_88;
        flash->SetTextScaled(fieldName.c_str(), sold, false, language == 6 || language == 9 ? SMALL_TEXT : 1.0f);
    }
}

void IgmUnlockAssaultRiflesMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);

    char title[1024];
    GXCharToChar(title, GetString(1066), false);
    flash->SetText("txt_uassaultstitle", title, false);
    flash->SetVisible("txt_uassaultstitle", true, false);

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    arrow->AddMenuBtnsForEvents();
    arrow->RefreshMenuButtons();

    UpdateButtonPositions();
    ShowMoney();
    SetItemTexts();

    GetFlashEventManager()->SetHandler(this);

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_8 == BUTTON_INVITE_FRIEND)
        {
            if (MpManager::GetInstance()->IsBluetooth() || MpManager::GetInstance()->IsWiFi())
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
            else
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_0);
        }
    }
}

void IgmUnlockAssaultRiflesMenu::InitButtons()
{
    std::string buttonName;
    ShopItemInfo info;
    std::vector<std::string> names;

    for (int i = 0; i < 5; ++i)
    {
        info = *GetUnlockAssaultRiflesInfoIGM(i);
        buttonName = "btn_" + info.name;
        FlashEventableObject *button = new FlashButton(buttonName.c_str(), i + m_unk_C8, NULL, -1, false, false);
        m_unk_5C.push_back(button);
        names.push_back(buttonName);
    }

    FlashArrowMenu *arrow = new FlashArrowMenu("btn_uassaults_arrow_up", 216, "btn_uassaults_arrow_down", 217, names, 10, 1, false, 215, true);
    arrow->SetOffset(1, 1);
    arrow->SetDirection(true);
    m_unk_5C.push_back(arrow);
    m_unk_CC = static_cast<int>(m_unk_5C.size()) - 1;

    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 764, false, false));
}

IgmUnlockAssaultRiflesMenu::IgmUnlockAssaultRiflesMenu()
    : MenuState("IgmUnlockAssaultRiflesMenu")
{
    m_unk_C1 = false;
    m_unk_C4 = 0;
    m_unk_C8 = 219;
    m_unk_90.push_back(26);
    m_unk_90.push_back(13);

    if (MpManager::GetInstance() && MpManager::Singleton->IsMultiplayerGame())
        m_unk_90.push_back(20);
    else
        m_unk_90.push_back(19);

    InitButtons();
}

bool IgmUnlockSmgsMenu::Notify(const MenuWidget *, int)
{
    return true;
}

IgmUnlockSmgsMenu::~IgmUnlockSmgsMenu()
{
}

void IgmUnlockSmgsMenu::FocusLowerControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    const int count = arrow->GetItemCount();
    if (focused >= count - 1)
        return;

    if (current + 1 == focused && current < count - 2)
    {
        arrow->GoForward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused + 1);
}

void IgmUnlockSmgsMenu::FocusUpperControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    if (focused <= 0)
        return;

    if (current - 1 == focused && current > 1)
    {
        arrow->GoBackward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused - 1);
}

void IgmUnlockSmgsMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_unk_20 == 0)
        return;

    if (m_unk_A4 != -1 && m_unk_5C[m_unk_A4]->m_unk_8 == event.m_unk_20)
        return;

    const int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->GetCurrentMenuIndex();

    int index = 0;
    for (std::vector<FlashEventableObject *>::const_iterator it = m_unk_5C.begin(); it != m_unk_5C.end(); ++it)
    {
        if ((*it)->m_unk_8 == event.m_unk_20)
            break;
        ++index;
    }

    // only the item in the middle, its neighbours and the back button react
    if (index != current && index != current - 1 && index != current + 1 && index != m_unk_B0)
        return;

    if (m_unk_A4 != -1)
    {
        FlashEventableObject *previous = m_unk_5C[m_unk_A4];
        if (previous->m_unk_8 == event.m_unk_20)
            return;
        if (previous->m_unk_4 == FlashEventableObject::E_STATE_8)
            previous->SetState(FlashEventableObject::E_STATE_0);
        m_unk_A4 = -1;
    }

    m_unk_A4 = index;
    if (index != -1)
        m_unk_5C[index]->SetState(FlashEventableObject::E_STATE_8);
}

void IgmUnlockSmgsMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void IgmUnlockSmgsMenu::ShowMoney()
{
    char text[32];
    FormatNumber(text, CGameProgress::GetInstance()->m_upgradesManager.m_unk_0, 31, true);
    FlashManager::GetInstance()->SetText("txt_credits", text, false);
}

void IgmUnlockSmgsMenu::Update()
{
    MenuState::Update();
    if (!m_unk_C1)
        return;

    m_unk_C4 += Application::GetInstance()->m_unk_74;
    if (m_unk_C4 > 299)
        UpdateButtonPositions();
}

void IgmUnlockSmgsMenu::UpdateButtonPositions()
{
    m_unk_C1 = false;
    m_unk_C4 = 0;

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        const int id = m_unk_5C[i]->m_unk_8;
        if (m_unk_5C[i]->m_unk_C == 0 && (id >= 207 && id <= 213))
        {
            glitch::core::recti *bounds = &m_unk_5C[i]->GetBounds();
            glitch::core::position2d<int> pos = m_unk_5C[i]->GetPos();
            m_unk_5C[i]->SetBounds(bounds, pos.X, pos.Y);

            // only the item in the middle and its neighbours can be pressed
            const int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->GetCurrentMenuIndex();
            const bool isVisible = i == current || i == current - 1 || i == current + 1;
            if (isVisible)
            {
                ShopItemInfo info = *GetUnlockSmgsInfoIGM(id - m_unk_C8);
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

void IgmUnlockSmgsMenu::ShowConfirmDialog(int id)
{
    if (id < 207 || id > 213)
        return;

    ShopItemInfo info = *GetUnlockSmgsInfoIGM(id - m_unk_C8);
    if (!CGameProgress::GetInstance()->m_upgradesManager.IsItemAvailableForPurchase(info.itemId))
        return;

    if (CGameProgress::GetInstance()->m_upgradesManager.CanAffordItem(info.itemId))
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedItemId(info.itemId);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(4);
    }
    else
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(13);
    }
    FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
}

void IgmUnlockSmgsMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_SLIDE)
    {
        if (event.m_unk_20 == 203)
        {
            FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(203));
            if (!event.m_unk_24)
                arrow->Slide(event.m_unk_18, event.m_unk_1C);
        }
        return;
    }

    if (event.m_unk_C != EVENT_CLICK)
        return;

    FlashManager::GetInstance();
    const int id = event.m_unk_20;
    if (id >= 207 && id <= 213)
    {
        FLASH_DBG(8, "IGM_UNLOCK_SMGS_ITEM1");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(id);
        return;
    }

    switch (id)
    {
    case 203:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(203));
        arrow->EndSlide(false);
        FLASH_DBG(8, "ST_ARM_SLIDE %d", arrow->GetCurrentMenuIndex());
        break;
    }
    case 205:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!arrow->IsSlideingNow() && !m_unk_C1)
        {
            if (arrow->GetCurrentMenuIndex() < arrow->GetItemCount() - 2)
            {
                arrow->GoForward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_FORWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 < arrow->GetCurrentMenuIndex() - 1)
                    FocusButton(arrow->GetCurrentMenuIndex() - 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_FORWARD WONT ACTIVATE PRESSED VIA SLIDE ");
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case 204:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!arrow->IsSlideingNow() && !m_unk_C1)
        {
            if (arrow->GetCurrentMenuIndex() > 1)
            {
                arrow->GoBackward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_BACKWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 > arrow->GetCurrentMenuIndex() + 1)
                    FocusButton(arrow->GetCurrentMenuIndex() + 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_BACKWARD WONT ACTIVATE PRESSED VIA SLIDE ");
            arrow->RefreshMenuButtons();
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case BUTTON_BACK:
        FLASH_DBG(8, "IGM_BACK");
        FlashManager::GetInstance()->PopMenu(false);
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_RESUME:
        FLASH_DBG(8, "IGM_RESUME");
        CGameSettings::GetInstance()->Save();
        ReturnToGame();
        break;
    case BUTTON_SHOP:
        FLASH_DBG(8, "IGM_SHOP");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack("IgmShopMenu", "Hud");
        break;
    case BUTTON_OPTIONS:
        FLASH_DBG(8, "IGM_OPTIONS");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmOptions", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_INVITE_FRIEND:
        FLASH_DBG(8, "IGM_INVITE_FRIEND");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("OnlineInviteFriendsMenu", false);
        break;
    case BUTTON_ARMORY:
        FLASH_DBG(8, "IGM_ARMORY");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IGMWeaponSelectMenu", false);
        break;
    case BUTTON_RESTART:
        FLASH_DBG(8, "IGM_RESTART");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmRestartMenu", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
}

void IgmUnlockSmgsMenu::SetItemTexts()
{
    FlashManager *flash = FlashManager::GetInstance();
    ShopItemInfo info;
    std::string fieldName;
    std::string soldName;

    char damage[32];
    GXCharToChar(damage, GetString(622), false);
    char weapon[32];
    GXCharToChar(weapon, GetString(624), false);
    char sold[64];
    GXCharToChar(sold, GetString(1156), false);

    for (int i = 0; i < 7; ++i)
    {
        info = *GetUnlockSmgsInfoIGM(i);
        UnlockDescription description = *GetUnlockSmgsDescriptionsIGM(i);

        char text[1024];
        GXCharToChar(text, GetString(info.titleId), false);
        fieldName = "txt_" + info.name + "_name";
        flash->SetText(fieldName.c_str(), text, false, Application::GetInstance()->m_unk_88 == 9);
        flash->SetVisible(fieldName.c_str(), true, false);

        if (info.descriptionId != -1)
        {
            GXCharToChar(text, GetString(info.descriptionId), false);
        }
        else
        {
            char weaponText[32];
            GXCharToChar(weaponText, GetString(description.weaponId), false);
            char damageText[32];
            GXCharToChar(damageText, GetString(description.damageId), false);
            if (description.dual)
                strcat(damageText, "x2");

            text[0] = 0;
            strcat(text, damage);
            strcat(text, ": ");
            strcat(text, weaponText);
            strcat(text, "\n");
            strcat(text, weapon);
            strcat(text, ": ");
            strcat(text, damageText);
        }

        float scale = 1.0f;
        if (Application::GetInstance()->m_unk_88 == 5 || Application::GetInstance()->m_unk_88 == 9)
            scale = SMALL_TEXT;
        fieldName = "txt_" + info.name + "_desc";
        flash->SetTextScaled(fieldName.c_str(), text, false, scale);
        flash->SetVisible(fieldName.c_str(), true, false);

        char price[16];
        FormatNumber(price, CGameProgress::GetInstance()->m_upgradesManager.GetItemCost(info.itemId), 15, true);
        fieldName = "txt_" + info.name + "_price";
        flash->SetText(fieldName.c_str(), price, false);
        flash->SetVisible(fieldName.c_str(), true, false);

        const bool isSold = !CGameProgress::GetInstance()->m_upgradesManager.IsItemAvailableForPurchase(info.itemId);
        soldName = info.name + "_sold";
        flash->SetVisible(soldName.c_str(), isSold, false);
        fieldName = "txt_" + soldName;
        flash->SetVisible(fieldName.c_str(), isSold, false);
        const int language = Application::GetInstance()->m_unk_88;
        flash->SetTextScaled(fieldName.c_str(), sold, false, language == 6 || language == 9 ? SMALL_TEXT : 1.0f);
    }
}

void IgmUnlockSmgsMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);

    char title[1024];
    GXCharToChar(title, GetString(1065), false);
    flash->SetText("txt_utitle", title, false);
    flash->SetVisible("txt_utitle", true, false);

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    arrow->AddMenuBtnsForEvents();
    arrow->RefreshMenuButtons();

    UpdateButtonPositions();
    ShowMoney();
    SetItemTexts();

    GetFlashEventManager()->SetHandler(this);

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_8 == BUTTON_INVITE_FRIEND)
        {
            if (MpManager::GetInstance()->IsBluetooth() || MpManager::GetInstance()->IsWiFi())
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
            else
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_0);
        }
    }
}

void IgmUnlockSmgsMenu::InitButtons()
{
    std::string buttonName;
    ShopItemInfo info;
    std::vector<std::string> names;

    for (int i = 0; i < 7; ++i)
    {
        info = *GetUnlockSmgsInfoIGM(i);
        buttonName = "btn_" + info.name;
        FlashEventableObject *button = new FlashButton(buttonName.c_str(), i + m_unk_C8, NULL, -1, false, false);
        m_unk_5C.push_back(button);
        names.push_back(buttonName);
    }

    FlashArrowMenu *arrow = new FlashArrowMenu("btn_usmgs_arrow_up", 204, "btn_usmgs_arrow_down", 205, names, 10, 1, false, 203, true);
    arrow->SetOffset(1, 1);
    arrow->SetDirection(true);
    m_unk_5C.push_back(arrow);
    m_unk_CC = static_cast<int>(m_unk_5C.size()) - 1;

    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 764, false, false));
}

IgmUnlockSmgsMenu::IgmUnlockSmgsMenu()
    : MenuState("IgmUnlockSmgsMenu")
{
    m_unk_C1 = false;
    m_unk_C4 = 0;
    m_unk_C8 = 207;
    m_unk_90.push_back(25);
    m_unk_90.push_back(13);

    if (MpManager::GetInstance() && MpManager::Singleton->IsMultiplayerGame())
        m_unk_90.push_back(20);
    else
        m_unk_90.push_back(19);

    InitButtons();
}

bool IgmUnlockShotgunsMenu::Notify(const MenuWidget *, int)
{
    return true;
}

IgmUnlockShotgunsMenu::~IgmUnlockShotgunsMenu()
{
}

void IgmUnlockShotgunsMenu::FocusLowerControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    const int count = arrow->GetItemCount();
    if (focused >= count - 1)
        return;

    if (current + 1 == focused && current < count - 2)
    {
        arrow->GoForward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused + 1);
}

void IgmUnlockShotgunsMenu::FocusUpperControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    if (focused <= 0)
        return;

    if (current - 1 == focused && current > 1)
    {
        arrow->GoBackward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused - 1);
}

void IgmUnlockShotgunsMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_unk_20 == 0)
        return;

    if (m_unk_A4 != -1 && m_unk_5C[m_unk_A4]->m_unk_8 == event.m_unk_20)
        return;

    const int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->GetCurrentMenuIndex();

    int index = 0;
    for (std::vector<FlashEventableObject *>::const_iterator it = m_unk_5C.begin(); it != m_unk_5C.end(); ++it)
    {
        if ((*it)->m_unk_8 == event.m_unk_20)
            break;
        ++index;
    }

    // only the item in the middle, its neighbours and the back button react
    if (index != current && index != current - 1 && index != current + 1 && index != m_unk_B0)
        return;

    if (m_unk_A4 != -1)
    {
        FlashEventableObject *previous = m_unk_5C[m_unk_A4];
        if (previous->m_unk_8 == event.m_unk_20)
            return;
        if (previous->m_unk_4 == FlashEventableObject::E_STATE_8)
            previous->SetState(FlashEventableObject::E_STATE_0);
        m_unk_A4 = -1;
    }

    m_unk_A4 = index;
    if (index != -1)
        m_unk_5C[index]->SetState(FlashEventableObject::E_STATE_8);
}

void IgmUnlockShotgunsMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void IgmUnlockShotgunsMenu::ShowMoney()
{
    char text[32];
    FormatNumber(text, CGameProgress::GetInstance()->m_upgradesManager.m_unk_0, 31, true);
    FlashManager::GetInstance()->SetText("txt_credits", text, false);
}

void IgmUnlockShotgunsMenu::Update()
{
    MenuState::Update();
    if (!m_unk_C1)
        return;

    m_unk_C4 += Application::GetInstance()->m_unk_74;
    if (m_unk_C4 > 299)
        UpdateButtonPositions();
}

void IgmUnlockShotgunsMenu::UpdateButtonPositions()
{
    m_unk_C1 = false;
    m_unk_C4 = 0;

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        const int id = m_unk_5C[i]->m_unk_8;
        if (m_unk_5C[i]->m_unk_C == 0 && (id >= 199 && id <= 201) &&
            id != BUTTON_OPTIONS && id != BUTTON_RESUME && id != BUTTON_SHOP &&
            id != BUTTON_ARMORY && id != BUTTON_INVITE_FRIEND && id != BUTTON_RESTART)
        {
            glitch::core::recti *bounds = &m_unk_5C[i]->GetBounds();
            glitch::core::position2d<int> pos = m_unk_5C[i]->GetPos();
            m_unk_5C[i]->SetBounds(bounds, pos.X, pos.Y);

            // only the item in the middle and its neighbours can be pressed
            const int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->GetCurrentMenuIndex();
            const bool isVisible = i == current || i == current - 1 || i == current + 1;
            if (isVisible)
            {
                ShopItemInfo info = *GetUnlockShotgunsInfoIGM(id - m_unk_C8);
                if (m_unk_5C[i]->m_unk_4 != FlashEventableObject::E_STATE_8 &&
                    m_unk_5C[i]->m_unk_4 != FlashEventableObject::E_STATE_1)
                    m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_0);
            }
            else
            {
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
            }
        }
    }
}

void IgmUnlockShotgunsMenu::ShowConfirmDialog(int id)
{
    if (id < 199 || id > 201)
        return;

    ShopItemInfo info = *GetUnlockShotgunsInfoIGM(id - m_unk_C8);
    if (!CGameProgress::GetInstance()->m_upgradesManager.IsItemAvailableForPurchase(info.itemId))
        return;

    if (CGameProgress::GetInstance()->m_upgradesManager.CanAffordItem(info.itemId))
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedItemId(info.itemId);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(4);
    }
    else
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(13);
    }
    FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
}

void IgmUnlockShotgunsMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_SLIDE)
    {
        if (event.m_unk_20 == 195)
        {
            FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(195));
            if (!event.m_unk_24)
                arrow->Slide(event.m_unk_18, event.m_unk_1C);
        }
        return;
    }

    if (event.m_unk_C != EVENT_CLICK)
        return;

    FlashManager::GetInstance();
    const int id = event.m_unk_20;
    if (id >= 199 && id <= 201)
    {
        FLASH_DBG(8, "IGM_UNLOCK_SHOTGUNS_ITEM%i", id - 199 + 1);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(id);
        return;
    }

    switch (id)
    {
    case 197:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!arrow->IsSlideingNow() && !m_unk_C1)
        {
            if (arrow->GetCurrentMenuIndex() < arrow->GetItemCount() - 2)
            {
                arrow->GoForward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_FORWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 < arrow->GetCurrentMenuIndex() - 1)
                    FocusButton(arrow->GetCurrentMenuIndex() - 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_FORWARD WONT ACTIVATE PRESSED VIA SLIDE ");
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case 196:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!arrow->IsSlideingNow() && !m_unk_C1)
        {
            if (arrow->GetCurrentMenuIndex() > 1)
            {
                arrow->GoBackward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_BACKWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 > arrow->GetCurrentMenuIndex() + 1)
                    FocusButton(arrow->GetCurrentMenuIndex() + 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_BACKWARD WONT ACTIVATE PRESSED VIA SLIDE ");
            arrow->RefreshMenuButtons();
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case BUTTON_BACK:
        FLASH_DBG(8, "IGM_BACK");
        FlashManager::GetInstance()->PopMenu(false);
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_RESUME:
        FLASH_DBG(8, "IGM_RESUME");
        CGameSettings::GetInstance()->Save();
        ReturnToGame();
        break;
    case BUTTON_SHOP:
        FLASH_DBG(8, "IGM_SHOP");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack("IgmShopMenu", "Hud");
        break;
    case BUTTON_OPTIONS:
        FLASH_DBG(8, "IGM_OPTIONS");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmOptions", false);
        break;
    case BUTTON_INVITE_FRIEND:
        FLASH_DBG(8, "IGM_INVITE_FRIEND");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("OnlineInviteFriendsMenu", false);
        break;
    case BUTTON_ARMORY:
        FLASH_DBG(8, "IGM_ARMORY");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IGMWeaponSelectMenu", false);
        break;
    case BUTTON_RESTART:
        FLASH_DBG(8, "IGM_RESTART");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmRestartMenu", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
}

void IgmUnlockShotgunsMenu::SetItemTexts()
{
    FlashManager *flash = FlashManager::GetInstance();
    ShopItemInfo info;
    std::string fieldName;
    std::string soldName;

    char damage[32];
    GXCharToChar(damage, GetString(622), false);
    char weapon[32];
    GXCharToChar(weapon, GetString(624), false);
    char sold[64];
    GXCharToChar(sold, GetString(1156), false);

    for (int i = 0; i < 3; ++i)
    {
        info = *GetUnlockShotgunsInfoIGM(i);
        UnlockDescription description = *GetUnlockShotgunsDescriptionsIGM(i);

        char text[1024];
        GXCharToChar(text, GetString(info.titleId), false);
        fieldName = "txt_" + info.name + "_name";
        flash->SetText(fieldName.c_str(), text, false, Application::GetInstance()->m_unk_88 == 9);
        flash->SetVisible(fieldName.c_str(), true, false);

        if (info.descriptionId != -1)
        {
            GXCharToChar(text, GetString(info.descriptionId), false);
        }
        else
        {
            char weaponText[32];
            GXCharToChar(weaponText, GetString(description.weaponId), false);
            char damageText[32];
            GXCharToChar(damageText, GetString(description.damageId), false);
            if (description.dual)
                strcat(damageText, "x2");

            text[0] = 0;
            strcat(text, damage);
            strcat(text, ": ");
            strcat(text, weaponText);
            strcat(text, "\n");
            strcat(text, weapon);
            strcat(text, ": ");
            strcat(text, damageText);
        }

        float scale = 1.0f;
        if (Application::GetInstance()->m_unk_88 == 5 || Application::GetInstance()->m_unk_88 == 9)
            scale = SMALL_TEXT;
        fieldName = "txt_" + info.name + "_desc";
        flash->SetTextScaled(fieldName.c_str(), text, false, scale);
        flash->SetVisible(fieldName.c_str(), true, false);

        char price[16];
        FormatNumber(price, CGameProgress::GetInstance()->m_upgradesManager.GetItemCost(info.itemId), 15, true);
        fieldName = "txt_" + info.name + "_price";
        flash->SetText(fieldName.c_str(), price, false);
        flash->SetVisible(fieldName.c_str(), true, false);

        const bool isSold = !CGameProgress::GetInstance()->m_upgradesManager.IsItemAvailableForPurchase(info.itemId);
        soldName = info.name + "_sold";
        flash->SetVisible(soldName.c_str(), isSold, false);
        fieldName = "txt_" + soldName;
        flash->SetVisible(fieldName.c_str(), isSold, false);
        const int language = Application::GetInstance()->m_unk_88;
        flash->SetTextScaled(fieldName.c_str(), sold, false, language == 6 || language == 9 ? SMALL_TEXT : 1.0f);
    }
}

void IgmUnlockShotgunsMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);

    char title[1024];
    GXCharToChar(title, GetString(1064), false);
    flash->SetText("txt_ushotgunstitle", title, false);
    flash->SetVisible("txt_ushotgunstitle", true, false);

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    arrow->AddMenuBtnsForEvents();
    arrow->RefreshMenuButtons();

    UpdateButtonPositions();
    ShowMoney();
    SetItemTexts();

    GetFlashEventManager()->SetHandler(this);

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_8 == BUTTON_INVITE_FRIEND)
        {
            if (MpManager::GetInstance()->IsBluetooth() || MpManager::GetInstance()->IsWiFi())
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
            else
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_0);
        }
    }
}

void IgmUnlockShotgunsMenu::InitButtons()
{
    std::string buttonName;
    ShopItemInfo info;
    std::vector<std::string> names;

    for (int i = 0; i < 3; ++i)
    {
        info = *GetUnlockShotgunsInfoIGM(i);
        buttonName = "btn_" + info.name;
        FlashEventableObject *button = new FlashButton(buttonName.c_str(), i + m_unk_C8, NULL, -1, false, false);
        m_unk_5C.push_back(button);
        names.push_back(buttonName);
    }

    FlashArrowMenu *arrow = new FlashArrowMenu("btn_ushotguns_arrow_up", 196, "btn_ushotguns_arrow_down", 197, names, 10, 1, false, 195, true);
    arrow->SetOffset(1, 1);
    arrow->SetDirection(true);
    m_unk_5C.push_back(arrow);
    m_unk_CC = static_cast<int>(m_unk_5C.size()) - 1;

    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 764, false, false));
}

IgmUnlockShotgunsMenu::IgmUnlockShotgunsMenu()
    : MenuState("IgmUnlockShotgunsMenu")
{
    m_unk_C1 = false;
    m_unk_C4 = 0;
    m_unk_C8 = 199;
    m_unk_90.push_back(24);
    m_unk_90.push_back(13);

    if (MpManager::GetInstance() && MpManager::Singleton->IsMultiplayerGame())
        m_unk_90.push_back(20);
    else
        m_unk_90.push_back(19);

    InitButtons();
}

bool IgmUnlockPistolsMenu::Notify(const MenuWidget *, int)
{
    return true;
}

IgmUnlockPistolsMenu::~IgmUnlockPistolsMenu()
{
}

void IgmUnlockPistolsMenu::FocusLowerControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    const int count = arrow->GetItemCount();
    if (focused >= count - 1)
        return;

    if (current + 1 == focused && current < count - 2)
    {
        arrow->GoForward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused + 1);
}

void IgmUnlockPistolsMenu::FocusUpperControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    if (focused <= 0)
        return;

    if (current - 1 == focused && current > 1)
    {
        arrow->GoBackward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused - 1);
}

void IgmUnlockPistolsMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_unk_20 == 0)
        return;

    if (m_unk_A4 != -1 && m_unk_5C[m_unk_A4]->m_unk_8 == event.m_unk_20)
        return;

    const int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->GetCurrentMenuIndex();

    int index = 0;
    for (std::vector<FlashEventableObject *>::const_iterator it = m_unk_5C.begin(); it != m_unk_5C.end(); ++it)
    {
        if ((*it)->m_unk_8 == event.m_unk_20)
            break;
        ++index;
    }

    // only the item in the middle, its neighbours and the back button react
    if (index != current && index != current - 1 && index != current + 1 && index != m_unk_B0)
        return;

    if (m_unk_A4 != -1)
    {
        FlashEventableObject *previous = m_unk_5C[m_unk_A4];
        if (previous->m_unk_8 == event.m_unk_20)
            return;
        if (previous->m_unk_4 == FlashEventableObject::E_STATE_8)
            previous->SetState(FlashEventableObject::E_STATE_0);
        m_unk_A4 = -1;
    }

    m_unk_A4 = index;
    if (index != -1)
        m_unk_5C[index]->SetState(FlashEventableObject::E_STATE_8);
}

void IgmUnlockPistolsMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void IgmUnlockPistolsMenu::ShowMoney()
{
    char text[32];
    FormatNumber(text, CGameProgress::GetInstance()->m_upgradesManager.m_unk_0, 31, true);
    FlashManager::GetInstance()->SetText("txt_credits", text, false);
}

void IgmUnlockPistolsMenu::Update()
{
    MenuState::Update();
    if (!m_unk_C1)
        return;

    m_unk_C4 += Application::GetInstance()->m_unk_74;
    if (m_unk_C4 > 299)
        UpdateButtonPositions();
}

void IgmUnlockPistolsMenu::UpdateButtonPositions()
{
    m_unk_C1 = false;
    m_unk_C4 = 0;

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        const int id = m_unk_5C[i]->m_unk_8;
        if (m_unk_5C[i]->m_unk_C == 0 && (id >= 186 && id <= 193) &&
            id != 133 && id != BUTTON_OPTIONS && id != BUTTON_RESUME && id != BUTTON_SHOP &&
            id != BUTTON_ARMORY && id != BUTTON_INVITE_FRIEND && id != BUTTON_RESTART)
        {
            glitch::core::recti *bounds = &m_unk_5C[i]->GetBounds();
            glitch::core::position2d<int> pos = m_unk_5C[i]->GetPos();
            m_unk_5C[i]->SetBounds(bounds, pos.X, pos.Y);

            // only the item in the middle and its neighbours can be pressed
            const int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->GetCurrentMenuIndex();
            const bool isVisible = i == current || i == current - 1 || i == current + 1;
            if (isVisible)
            {
                ShopItemInfo info = *GetUnlockPistolsInfoIGM(id - m_unk_C8);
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

void IgmUnlockPistolsMenu::ShowConfirmDialog(int id)
{
    if (id < 186 || id > 193)
        return;

    ShopItemInfo info = *GetUnlockPistolsInfoIGM(id - m_unk_C8);
    if (!CGameProgress::GetInstance()->m_upgradesManager.IsItemAvailableForPurchase(info.itemId))
        return;

    if (CGameProgress::GetInstance()->m_upgradesManager.CanAffordItem(info.itemId))
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedItemId(info.itemId);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(4);
    }
    else
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(13);
    }
    FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
}

void IgmUnlockPistolsMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_SLIDE)
    {
        if (event.m_unk_20 == 182)
        {
            FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(182));
            if (!event.m_unk_24)
                arrow->Slide(event.m_unk_18, event.m_unk_1C);
        }
        return;
    }

    if (event.m_unk_C != EVENT_CLICK)
        return;

    FlashManager::GetInstance();
    const int id = event.m_unk_20;
    if (id >= 186 && id <= 193)
    {
        FLASH_DBG(8, "IGM_UNLOCK_PISTOLS_ITEM%i", id - 186 + 1);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(id);
        return;
    }

    switch (id)
    {
    case 182:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(182));
        arrow->EndSlide(false);
        FLASH_DBG(8, "ST_ARM_SLIDE %d", arrow->GetCurrentMenuIndex());
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case 184:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!arrow->IsSlideingNow() && !m_unk_C1)
        {
            if (arrow->GetCurrentMenuIndex() < arrow->GetItemCount() - 2)
            {
                arrow->GoForward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_FORWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 < arrow->GetCurrentMenuIndex() - 1)
                    FocusButton(arrow->GetCurrentMenuIndex() - 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_FORWARD WONT ACTIVATE PRESSED VIA SLIDE ");
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case 183:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!arrow->IsSlideingNow() && !m_unk_C1)
        {
            if (arrow->GetCurrentMenuIndex() > 1)
            {
                arrow->GoBackward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_BACKWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 > arrow->GetCurrentMenuIndex() + 1)
                    FocusButton(arrow->GetCurrentMenuIndex() + 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_BACKWARD WONT ACTIVATE PRESSED VIA SLIDE ");
            arrow->RefreshMenuButtons();
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case BUTTON_BACK:
        FLASH_DBG(8, "IGM_BACK");
        FlashManager::GetInstance()->PopMenu(false);
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_RESUME:
        FLASH_DBG(8, "IGM_RESUME");
        CGameSettings::GetInstance()->Save();
        ReturnToGame();
        break;
    case BUTTON_SHOP:
        FLASH_DBG(8, "IGM_SHOP");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack("IgmShopMenu", "Hud");
        break;
    case BUTTON_OPTIONS:
        FLASH_DBG(8, "IGM_OPTIONS");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmOptions", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_INVITE_FRIEND:
        FLASH_DBG(8, "IGM_INVITE_FRIEND");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("OnlineInviteFriendsMenu", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_ARMORY:
        FLASH_DBG(8, "IGM_ARMORY");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IGMWeaponSelectMenu", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_RESTART:
        FLASH_DBG(8, "IGM_RESTART");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmRestartMenu", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
}

void IgmUnlockPistolsMenu::SetItemTexts()
{
    FlashManager *flash = FlashManager::GetInstance();
    ShopItemInfo info;
    std::string fieldName;
    std::string soldName;

    char damage[32];
    GXCharToChar(damage, GetString(622), false);
    char weapon[32];
    GXCharToChar(weapon, GetString(624), false);
    char sold[64];
    GXCharToChar(sold, GetString(1156), false);

    for (int i = 0; i < 8; ++i)
    {
        info = *GetUnlockPistolsInfoIGM(i);
        UnlockDescription description = *GetUnlockPistolsDescriptionsIGM(i);

        char text[1024];
        GXCharToChar(text, GetString(info.titleId), false);
        fieldName = "txt_" + info.name + "_name";
        flash->SetText(fieldName.c_str(), text, false, Application::GetInstance()->m_unk_88 == 9);
        flash->SetVisible(fieldName.c_str(), true, false);

        if (info.descriptionId != -1)
        {
            GXCharToChar(text, GetString(info.descriptionId), false);
        }
        else
        {
            char weaponText[32];
            GXCharToChar(weaponText, GetString(description.weaponId), false);
            char damageText[32];
            GXCharToChar(damageText, GetString(description.damageId), false);
            if (description.dual)
                strcat(damageText, "x2");

            text[0] = 0;
            strcat(text, damage);
            strcat(text, ": ");
            strcat(text, weaponText);
            strcat(text, "\n");
            strcat(text, weapon);
            strcat(text, ": ");
            strcat(text, damageText);
        }

        float scale = 1.0f;
        if (Application::GetInstance()->m_unk_88 == 5 || Application::GetInstance()->m_unk_88 == 9)
            scale = SMALL_TEXT;
        fieldName = "txt_" + info.name + "_desc";
        flash->SetTextScaled(fieldName.c_str(), text, false, scale);
        flash->SetVisible(fieldName.c_str(), true, false);

        char price[16];
        FormatNumber(price, CGameProgress::GetInstance()->m_upgradesManager.GetItemCost(info.itemId), 15, true);
        fieldName = "txt_" + info.name + "_price";
        flash->SetText(fieldName.c_str(), price, false);
        flash->SetVisible(fieldName.c_str(), true, false);

        const bool isSold = !CGameProgress::GetInstance()->m_upgradesManager.IsItemAvailableForPurchase(info.itemId);
        soldName = info.name + "_sold";
        flash->SetVisible(soldName.c_str(), isSold, false);
        fieldName = "txt_" + soldName;
        flash->SetVisible(fieldName.c_str(), isSold, false);
        const int language = Application::GetInstance()->m_unk_88;
        flash->SetTextScaled(fieldName.c_str(), sold, false, language == 6 || language == 9 ? SMALL_TEXT : 1.0f);
    }
}

void IgmUnlockPistolsMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);

    char title[1024];
    GXCharToChar(title, GetString(1063), false);
    flash->SetText("txt_upistolstitle", title, false);
    flash->SetVisible("txt_upistolstitle", true, false);

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    arrow->AddMenuBtnsForEvents();
    arrow->RefreshMenuButtons();

    UpdateButtonPositions();
    ShowMoney();
    SetItemTexts();

    GetFlashEventManager()->SetHandler(this);

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_8 == BUTTON_INVITE_FRIEND)
        {
            if (MpManager::GetInstance()->IsBluetooth() || MpManager::GetInstance()->IsWiFi())
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
            else
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_0);
        }
    }
}

void IgmUnlockPistolsMenu::InitButtons()
{
    std::string buttonName;
    ShopItemInfo info;
    std::vector<std::string> names;

    for (int i = 0; i < 8; ++i)
    {
        info = *GetUnlockPistolsInfoIGM(i);
        buttonName = "btn_" + info.name;
        FlashEventableObject *button = new FlashButton(buttonName.c_str(), i + m_unk_C8, NULL, -1, false, false);
        m_unk_5C.push_back(button);
        names.push_back(buttonName);
    }

    FlashArrowMenu *arrow = new FlashArrowMenu("btn_upistols_arrow_up", 183, "btn_upistols_arrow_down", 184, names, 10, 1, false, 182, true);
    arrow->SetOffset(1, 1);
    arrow->SetDirection(true);
    m_unk_5C.push_back(arrow);
    m_unk_CC = static_cast<int>(m_unk_5C.size()) - 1;

    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 764, false, false));
}

IgmUnlockPistolsMenu::IgmUnlockPistolsMenu()
    : MenuState("IgmUnlockPistolsMenu")
{
    m_unk_C1 = false;
    m_unk_C4 = 0;
    m_unk_C8 = 186;
    m_unk_90.push_back(23);
    m_unk_90.push_back(13);

    if (MpManager::GetInstance() && MpManager::Singleton->IsMultiplayerGame())
        m_unk_90.push_back(20);
    else
        m_unk_90.push_back(19);

    InitButtons();
}

bool IgmShopSpecialMenu::Notify(const MenuWidget *, int)
{
    return true;
}

IgmShopSpecialMenu::~IgmShopSpecialMenu()
{
}

void IgmShopSpecialMenu::FocusLowerControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    const int count = arrow->GetItemCount();
    if (focused >= count - 1)
        return;

    if (current + 1 == focused && current < count - 2)
    {
        arrow->GoForward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused + 1);
}

void IgmShopSpecialMenu::FocusUpperControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    if (focused <= 0)
        return;

    if (current - 1 == focused && current > 1)
    {
        arrow->GoBackward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused - 1);
}

void IgmShopSpecialMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_unk_20 == 0)
        return;

    if (m_unk_A4 != -1 && m_unk_5C[m_unk_A4]->m_unk_8 == event.m_unk_20)
        return;

    const int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->GetCurrentMenuIndex();

    int index = 0;
    for (std::vector<FlashEventableObject *>::const_iterator it = m_unk_5C.begin(); it != m_unk_5C.end(); ++it)
    {
        if ((*it)->m_unk_8 == event.m_unk_20)
            break;
        ++index;
    }

    // only the item in the middle, its neighbours and the back button react
    if (index != current && index != current - 1 && index != current + 1 && index != m_unk_B0)
        return;

    if (m_unk_A4 != -1)
    {
        FlashEventableObject *previous = m_unk_5C[m_unk_A4];
        if (previous->m_unk_8 == event.m_unk_20)
            return;
        if (previous->m_unk_4 == FlashEventableObject::E_STATE_8)
            previous->SetState(FlashEventableObject::E_STATE_0);
        m_unk_A4 = -1;
    }

    m_unk_A4 = index;
    if (index != -1)
        m_unk_5C[index]->SetState(FlashEventableObject::E_STATE_8);
}

void IgmShopSpecialMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void IgmShopSpecialMenu::ShowMoney()
{
    char text[32];
    FormatNumber(text, CGameProgress::GetInstance()->m_upgradesManager.m_unk_0, 31, true);
    FlashManager::GetInstance()->SetText("txt_credits", text, false);
}

void IgmShopSpecialMenu::Update()
{
    MenuState::Update();
    if (!m_unk_C1)
        return;

    m_unk_C4 += Application::GetInstance()->m_unk_74;
    if (m_unk_C4 > 299)
        UpdateButtonPositions();
}

void IgmShopSpecialMenu::UpdateButtonPositions()
{
    m_unk_C1 = false;
    m_unk_C4 = 0;

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        const int id = m_unk_5C[i]->m_unk_8;
        if (m_unk_5C[i]->m_unk_C == 0 && (id >= 129 && id <= 130))
        {
            glitch::core::recti *bounds = &m_unk_5C[i]->GetBounds();
            glitch::core::position2d<int> pos = m_unk_5C[i]->GetPos();
            m_unk_5C[i]->SetBounds(bounds, pos.X, pos.Y);

            // only the item in the middle and its neighbours can be pressed
            const int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->GetCurrentMenuIndex();
            const bool isVisible = i == current || i == current - 1 || i == current + 1;
            if (isVisible)
            {
                ShopItemInfo info = *GetSpecialItemInfoIGM(id - m_unk_C8);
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

void IgmShopSpecialMenu::ShowConfirmDialog(int id)
{
    if (id < 129 || id > 130)
        return;

    ShopItemInfo info = *GetSpecialItemInfoIGM(id - m_unk_C8);
    if (!CGameProgress::GetInstance()->m_upgradesManager.IsItemAvailableForPurchase(info.itemId))
        return;

    if (CGameProgress::GetInstance()->m_upgradesManager.CanAffordItem(info.itemId))
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedItemId(info.itemId);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(4);
    }
    else
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(13);
    }
    FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
}

void IgmShopSpecialMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_SLIDE)
    {
        if (event.m_unk_20 == 125)
        {
            FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(125));
            if (!event.m_unk_24)
                arrow->Slide(event.m_unk_18, event.m_unk_1C);
        }
        return;
    }

    if (event.m_unk_C != EVENT_CLICK)
        return;

    FlashManager::GetInstance();
    switch (event.m_unk_20)
    {
    case 129:
        FLASH_DBG(8, "IGM_SHOP_S_ITEM1");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(129);
        break;
    case 130:
        FLASH_DBG(8, "IGM_SHOP_S_ITEM2");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(130);
        break;
    case 125:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(125));
        arrow->EndSlide(false);
        FLASH_DBG(8, "ST_ARM_SLIDE %d", arrow->GetCurrentMenuIndex());
        break;
    }
    case 127:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!arrow->IsSlideingNow() && !m_unk_C1)
        {
            if (arrow->GetCurrentMenuIndex() < arrow->GetItemCount() - 2)
            {
                arrow->GoForward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_FORWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 < arrow->GetCurrentMenuIndex() - 1)
                    FocusButton(arrow->GetCurrentMenuIndex() - 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_FORWARD WONT ACTIVATE PRESSED VIA SLIDE ");
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case 126:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!arrow->IsSlideingNow() && !m_unk_C1)
        {
            if (arrow->GetCurrentMenuIndex() > 1)
            {
                arrow->GoBackward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_BACKWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 > arrow->GetCurrentMenuIndex() + 1)
                    FocusButton(arrow->GetCurrentMenuIndex() + 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_BACKWARD WONT ACTIVATE PRESSED VIA SLIDE ");
            arrow->RefreshMenuButtons();
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case BUTTON_BACK:
        FLASH_DBG(8, "IGM_BACK");
        FlashManager::GetInstance()->PopMenu(false);
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_RESUME:
        FLASH_DBG(8, "IGM_RESUME");
        CGameSettings::GetInstance()->Save();
        ReturnToGame();
        break;
    case BUTTON_SHOP:
        FLASH_DBG(8, "IGM_SHOP");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack("IgmShopMenu", "Hud");
        break;
    case BUTTON_OPTIONS:
        FLASH_DBG(8, "IGM_OPTIONS");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmOptions", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_INVITE_FRIEND:
        FLASH_DBG(8, "IGM_INVITE_FRIEND");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("OnlineInviteFriendsMenu", false);
        break;
    case BUTTON_ARMORY:
        FLASH_DBG(8, "IGM_ARMORY");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IGMWeaponSelectMenu", false);
        break;
    case BUTTON_RESTART:
        FLASH_DBG(8, "IGM_RESTART");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmRestartMenu", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
}

void IgmShopSpecialMenu::SetItemTexts()
{
    FlashManager *flash = FlashManager::GetInstance();
    ShopItemInfo info;
    std::string fieldName;
    std::string soldName;

    char sold[64];
    GXCharToChar(sold, GetString(1156), false);

    for (int i = 0; i < 2; ++i)
    {
        info = *GetSpecialItemInfoIGM(i);

        char text[1024];
        GXCharToChar(text, GetString(info.titleId), false);
        fieldName = "txt_" + info.name + "_name";
        flash->SetText(fieldName.c_str(), text, false);
        flash->SetVisible(fieldName.c_str(), true, false);

        GXCharToChar(text, GetString(info.descriptionId), false);
        fieldName = "txt_" + info.name + "_desc";
        flash->SetText(fieldName.c_str(), text, false);
        flash->SetVisible(fieldName.c_str(), true, false);

        char price[16];
        FormatNumber(price, CGameProgress::GetInstance()->m_upgradesManager.GetItemCost(info.itemId), 15, true);
        fieldName = "txt_" + info.name + "_price";
        const float offset = Application::GetInstance()->m_unk_88 == 5 ? -70.0f : 1.0f;
        const float scale = Application::GetInstance()->m_unk_88 == 5 ? 0.86f : 1.0f;
        flash->SetTextWithCorrection(fieldName.c_str(), price, false, offset, scale);
        flash->SetVisible(fieldName.c_str(), true, false);

        const bool isSold = !CGameProgress::GetInstance()->m_upgradesManager.IsItemAvailableForPurchase(info.itemId);
        soldName = info.name + "_sold";
        flash->SetVisible(soldName.c_str(), isSold, false);
        fieldName = "txt_" + soldName;
        if (FlashManager::GetInstance()->FindElement(fieldName.c_str()) != NULL)
        {
            flash->SetVisible(fieldName.c_str(), isSold, false);
            const int language = Application::GetInstance()->m_unk_88;
            flash->SetTextScaled(fieldName.c_str(), sold, false, language == 6 || language == 9 ? SMALL_TEXT : 1.0f);
        }
    }
}

void IgmShopSpecialMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);

    char title[1024];
    GXCharToChar(title, GetString(909), false);
    flash->SetText("txt_stitle", title, false);
    flash->SetVisible("txt_stitle", true, false);

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    arrow->AddMenuBtnsForEvents();
    arrow->RefreshMenuButtons();

    UpdateButtonPositions();
    ShowMoney();
    SetItemTexts();

    GetFlashEventManager()->SetHandler(this);

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_8 == BUTTON_INVITE_FRIEND)
        {
            if (MpManager::GetInstance()->IsBluetooth() || MpManager::GetInstance()->IsWiFi())
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
            else
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_0);
        }
    }
}

void IgmShopSpecialMenu::InitButtons()
{
    std::string buttonName;
    ShopItemInfo info;
    std::vector<std::string> names;

    for (int i = 0; i < 2; ++i)
    {
        info = *GetSpecialItemInfoIGM(i);
        buttonName = "btn_" + info.name;
        FlashEventableObject *button = new FlashButton(buttonName.c_str(), i + m_unk_C8, NULL, -1, false, false);
        m_unk_5C.push_back(button);
        names.push_back(buttonName);
    }

    FlashArrowMenu *arrow = new FlashArrowMenu("btn_specials_arrow_up", 126, "btn_specials_arrow_down", 127, names, 10, 1, false, 125, true);
    arrow->SetOffset(1, 1);
    arrow->SetDirection(true);
    m_unk_5C.push_back(arrow);
    m_unk_CC = static_cast<int>(m_unk_5C.size()) - 1;

    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 764, false, false));
}

IgmShopSpecialMenu::IgmShopSpecialMenu()
    : MenuState("IgmShopSpecial")
{
    m_unk_C1 = false;
    m_unk_C4 = 0;
    m_unk_C8 = 129;
    m_unk_90.push_back(15);
    m_unk_90.push_back(13);

    if (MpManager::GetInstance() && MpManager::Singleton->IsMultiplayerGame())
        m_unk_90.push_back(20);
    else
        m_unk_90.push_back(19);

    InitButtons();
}

bool IgmShopProtectionMenu::Notify(const MenuWidget *, int)
{
    return true;
}

IgmShopProtectionMenu::~IgmShopProtectionMenu()
{
}

void IgmShopProtectionMenu::FocusLowerControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    const int count = arrow->GetItemCount();
    if (focused >= count - 1)
        return;

    if (current + 1 == focused && current < count - 2)
    {
        arrow->GoForward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused + 1);
}

void IgmShopProtectionMenu::FocusUpperControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    if (focused <= 0)
        return;

    if (current - 1 == focused && current > 1)
    {
        arrow->GoBackward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused - 1);
}

void IgmShopProtectionMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_unk_20 == 0)
        return;

    if (m_unk_A4 != -1 && m_unk_5C[m_unk_A4]->m_unk_8 == event.m_unk_20)
        return;

    const int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->GetCurrentMenuIndex();

    int index = 0;
    for (std::vector<FlashEventableObject *>::const_iterator it = m_unk_5C.begin(); it != m_unk_5C.end(); ++it)
    {
        if ((*it)->m_unk_8 == event.m_unk_20)
            break;
        ++index;
    }

    // only the item in the middle, its neighbours and the back button react
    if (index != current && index != current - 1 && index != current + 1 && index != m_unk_B0)
        return;

    if (m_unk_A4 != -1)
    {
        FlashEventableObject *previous = m_unk_5C[m_unk_A4];
        if (previous->m_unk_8 == event.m_unk_20)
            return;
        if (previous->m_unk_4 == FlashEventableObject::E_STATE_8)
            previous->SetState(FlashEventableObject::E_STATE_0);
        m_unk_A4 = -1;
    }

    m_unk_A4 = index;
    if (index != -1)
        m_unk_5C[index]->SetState(FlashEventableObject::E_STATE_8);
}

void IgmShopProtectionMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void IgmShopProtectionMenu::ShowMoney()
{
    char text[32];
    FormatNumber(text, CGameProgress::GetInstance()->m_upgradesManager.m_unk_0, 31, true);
    FlashManager::GetInstance()->SetText("txt_credits", text, false);
}

void IgmShopProtectionMenu::Update()
{
    MenuState::Update();
    if (!m_unk_C1)
        return;

    m_unk_C4 += Application::GetInstance()->m_unk_74;
    if (m_unk_C4 > 299)
        UpdateButtonPositions();
}

void IgmShopProtectionMenu::UpdateButtonPositions()
{
    m_unk_C1 = false;
    m_unk_C4 = 0;

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_C == 0 && m_unk_5C[i]->m_unk_8 != BUTTON_BACK && m_unk_5C[i]->m_unk_8 != 116 && m_unk_5C[i]->m_unk_8 != 115 &&
            m_unk_5C[i]->m_unk_8 != BUTTON_OPTIONS && m_unk_5C[i]->m_unk_8 != BUTTON_RESUME && m_unk_5C[i]->m_unk_8 != BUTTON_SHOP &&
            m_unk_5C[i]->m_unk_8 != BUTTON_ARMORY && m_unk_5C[i]->m_unk_8 != BUTTON_INVITE_FRIEND && m_unk_5C[i]->m_unk_8 != BUTTON_RESTART)
        {
            glitch::core::recti *bounds = &m_unk_5C[i]->GetBounds();
            glitch::core::position2d<int> pos = m_unk_5C[i]->GetPos();
            m_unk_5C[i]->SetBounds(bounds, pos.X, pos.Y);

            // only the item in the middle and its neighbours can be pressed
            const unsigned int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->GetCurrentMenuIndex();
            const bool isVisible = i == current || i == current - 1 || i == current + 1;
            if (isVisible)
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

void IgmShopProtectionMenu::ShowConfirmDialog(int id)
{
    if (id < 118 || id > 123)
        return;

    ShopItemInfo info = *GetProtectionItemInfoIGM(id - m_unk_C8);
    if (!CGameProgress::GetInstance()->m_upgradesManager.IsItemAvailableForPurchase(info.itemId))
        return;

    if (CGameProgress::GetInstance()->m_upgradesManager.CanAffordItem(info.itemId))
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedItemId(info.itemId);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(4);
    }
    else
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(13);
    }
    FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
}

void IgmShopProtectionMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_SLIDE)
    {
        if (event.m_unk_20 == 114)
        {
            FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(114));
            if (!event.m_unk_24)
                arrow->Slide(event.m_unk_18, event.m_unk_1C);
        }
        return;
    }

    if (event.m_unk_C != EVENT_CLICK)
        return;

    FlashManager::GetInstance();
    switch (event.m_unk_20)
    {
    case 118:
        FLASH_DBG(8, "IGM_SHOP_P_ITEM1");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(118);
        break;
    case 119:
        FLASH_DBG(8, "IGM_SHOP_P_ITEM2");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(119);
        break;
    case 120:
        FLASH_DBG(8, "IGM_SHOP_P_ITEM3");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(120);
        break;
    case 121:
        FLASH_DBG(8, "IGM_SHOP_P_ITEM4");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(121);
        break;
    case 122:
        FLASH_DBG(8, "IGM_SHOP_P_ITEM5");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(122);
        break;
    case 123:
        FLASH_DBG(8, "IGM_SHOP_P_ITEM6");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(123);
        break;
    case 114:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(114));
        arrow->EndSlide(false);
        FLASH_DBG(8, "ST_ARM_SLIDE %d", arrow->GetCurrentMenuIndex());
        break;
    }
    case 116:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!arrow->IsSlideingNow() && !m_unk_C1)
        {
            if (arrow->GetCurrentMenuIndex() < arrow->GetItemCount() - 2)
            {
                arrow->GoForward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_FORWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 < arrow->GetCurrentMenuIndex() - 1)
                    FocusButton(arrow->GetCurrentMenuIndex() - 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_FORWARD WONT ACTIVATE PRESSED VIA SLIDE ");
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case 115:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!arrow->IsSlideingNow() && !m_unk_C1)
        {
            if (arrow->GetCurrentMenuIndex() > 1)
            {
                arrow->GoBackward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_BACKWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 > arrow->GetCurrentMenuIndex() + 1)
                    FocusButton(arrow->GetCurrentMenuIndex() + 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_BACKWARD WONT ACTIVATE PRESSED VIA SLIDE ");
            arrow->RefreshMenuButtons();
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case BUTTON_BACK:
        FLASH_DBG(8, "IGM_BACK");
        FlashManager::GetInstance()->PopMenu(false);
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_RESUME:
        FLASH_DBG(8, "IGM_RESUME");
        CGameSettings::GetInstance()->Save();
        ReturnToGame();
        break;
    case BUTTON_SHOP:
        FLASH_DBG(8, "IGM_SHOP");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack("IgmShopMenu", "Hud");
        break;
    case BUTTON_OPTIONS:
        FLASH_DBG(8, "IGM_OPTIONS");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmOptions", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_INVITE_FRIEND:
        FLASH_DBG(8, "IGM_INVITE_FRIEND");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("OnlineInviteFriendsMenu", false);
        break;
    case BUTTON_ARMORY:
        FLASH_DBG(8, "IGM_ARMORY");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IGMWeaponSelectMenu", false);
        break;
    case BUTTON_RESTART:
        FLASH_DBG(8, "IGM_RESTART");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmRestartMenu", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
}

void IgmShopProtectionMenu::SetItemTexts()
{
    FlashManager *flash = FlashManager::GetInstance();
    ShopItemInfo info;
    std::string fieldName;

    for (int i = 0; i < 3; ++i)
    {
        info = *GetProtectionItemInfoIGM(i);

        char text[1024];
        char price[32];
        GXCharToChar(text, GetString(info.titleId), false);
        char suffix[32];
        GXCharToChar(suffix, GetString(1350), false);
        strcat(text, " ");
        strcat(text, suffix);
        fieldName = "txt_" + info.name + "_name";
        flash->SetText(fieldName.c_str(), text, false, Application::GetInstance()->m_unk_88 == 9);
        flash->SetVisible(fieldName.c_str(), true, false);

        GXCharToChar(text, GetString(info.descriptionId), false);
        fieldName = "txt_" + info.name + "_desc";
        if (info.name == "pitem5" && Application::GetInstance()->m_unk_88 == 4)
            flash->SetTextScaled(fieldName.c_str(), text, false, 0.9f);
        else
            flash->SetText(fieldName.c_str(), text, false, Application::GetInstance()->m_unk_88 == 9);
        flash->SetVisible(fieldName.c_str(), true, false);

        FormatNumber(price, CGameProgress::GetInstance()->m_upgradesManager.GetItemCost(info.itemId), 15, true);
        fieldName = "txt_" + info.name + "_price";
        flash->SetText(fieldName.c_str(), price, false);
        flash->SetVisible(fieldName.c_str(), true, false);
    }
}

void IgmShopProtectionMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);

    char title[1024];
    GXCharToChar(title, GetString(907), false);
    flash->SetText("txt_ptitle", title, false);
    flash->SetVisible("txt_ptitle", true, false);

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    arrow->AddMenuBtnsForEvents();
    arrow->RefreshMenuButtons();

    UpdateButtonPositions();
    ShowMoney();
    SetItemTexts();

    GetFlashEventManager()->SetHandler(this);

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_8 == BUTTON_INVITE_FRIEND)
        {
            if (MpManager::GetInstance()->IsBluetooth() || MpManager::GetInstance()->IsWiFi())
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
            else
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_0);
        }
    }
}

void IgmShopProtectionMenu::InitButtons()
{
    std::string buttonName;
    ShopItemInfo info;
    std::vector<std::string> names;

    for (int i = 0; i < 3; ++i)
    {
        info = *GetProtectionItemInfoIGM(i);
        buttonName = "btn_" + info.name;
        FlashEventableObject *button = new FlashButton(buttonName.c_str(), i + m_unk_C8, NULL, -1, true, false);
        m_unk_5C.push_back(button);
        names.push_back(buttonName);
    }

    FlashArrowMenu *arrow = new FlashArrowMenu("btn_parrow_up", 115, "btn_parrow_d", 116, names, 10, 1, false, 114, true);
    arrow->SetOffset(1, 1);
    arrow->SetDirection(true);
    m_unk_5C.push_back(arrow);
    m_unk_CC = static_cast<int>(m_unk_5C.size()) - 1;

    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 764, false, false));
}

IgmShopProtectionMenu::IgmShopProtectionMenu()
    : MenuState("IgmShopProtection")
{
    m_unk_C1 = false;
    m_unk_C4 = 0;
    m_unk_C8 = 118;
    m_unk_90.push_back(14);
    m_unk_90.push_back(13);

    if (MpManager::GetInstance() && MpManager::Singleton->IsMultiplayerGame())
        m_unk_90.push_back(20);
    else
        m_unk_90.push_back(19);

    InitButtons();
}

bool IgmShopExplosiveAmmunitionMenu::Notify(const MenuWidget *, int)
{
    return true;
}

IgmShopExplosiveAmmunitionMenu::~IgmShopExplosiveAmmunitionMenu()
{
}

void IgmShopExplosiveAmmunitionMenu::FocusLowerControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    const int count = arrow->GetItemCount();
    if (focused >= count - 1)
        return;

    if (current + 1 == focused && current < count - 2)
    {
        arrow->GoForward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused + 1);
}

void IgmShopExplosiveAmmunitionMenu::FocusUpperControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    if (focused <= 0)
        return;

    if (current - 1 == focused && current > 1)
    {
        arrow->GoBackward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused - 1);
}

void IgmShopExplosiveAmmunitionMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_unk_20 == 0)
        return;

    if (m_unk_A4 != -1 && m_unk_5C[m_unk_A4]->m_unk_8 == event.m_unk_20)
        return;

    const int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->GetCurrentMenuIndex();

    int index = 0;
    for (std::vector<FlashEventableObject *>::const_iterator it = m_unk_5C.begin(); it != m_unk_5C.end(); ++it)
    {
        if ((*it)->m_unk_8 == event.m_unk_20)
            break;
        ++index;
    }

    // only the item in the middle, its neighbours and the back button react
    if (index != current && index != current - 1 && index != current + 1 && index != m_unk_B0)
        return;

    if (m_unk_A4 != -1)
    {
        FlashEventableObject *previous = m_unk_5C[m_unk_A4];
        if (previous->m_unk_8 == event.m_unk_20)
            return;
        if (previous->m_unk_4 == FlashEventableObject::E_STATE_8)
            previous->SetState(FlashEventableObject::E_STATE_0);
        m_unk_A4 = -1;
    }

    m_unk_A4 = index;
    if (index != -1)
        m_unk_5C[index]->SetState(FlashEventableObject::E_STATE_8);
}

void IgmShopExplosiveAmmunitionMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void IgmShopExplosiveAmmunitionMenu::ShowMoney()
{
    char text[32];
    FormatNumber(text, CGameProgress::GetInstance()->m_upgradesManager.m_unk_0, 31, true);
    FlashManager::GetInstance()->SetText("txt_credits", text, false);
}

void IgmShopExplosiveAmmunitionMenu::Update()
{
    MenuState::Update();
    if (!m_unk_C1)
        return;

    m_unk_C4 += Application::GetInstance()->m_unk_74;
    if (m_unk_C4 > 299)
        UpdateButtonPositions();
}

void IgmShopExplosiveAmmunitionMenu::UpdateButtonPositions()
{
    m_unk_C1 = false;
    m_unk_C4 = 0;

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_C == 0 && m_unk_5C[i]->m_unk_8 != BUTTON_BACK && m_unk_5C[i]->m_unk_8 != 160 && m_unk_5C[i]->m_unk_8 != 159 &&
            m_unk_5C[i]->m_unk_8 != BUTTON_OPTIONS && m_unk_5C[i]->m_unk_8 != BUTTON_RESUME && m_unk_5C[i]->m_unk_8 != BUTTON_SHOP &&
            m_unk_5C[i]->m_unk_8 != BUTTON_ARMORY && m_unk_5C[i]->m_unk_8 != BUTTON_INVITE_FRIEND && m_unk_5C[i]->m_unk_8 != BUTTON_RESTART)
        {
            glitch::core::recti *bounds = &m_unk_5C[i]->GetBounds();
            glitch::core::position2d<int> pos = m_unk_5C[i]->GetPos();
            m_unk_5C[i]->SetBounds(bounds, pos.X, pos.Y);

            // only the item in the middle and its neighbours can be pressed
            const unsigned int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->GetCurrentMenuIndex();
            const bool isVisible = i == current || i == current - 1 || i == current + 1;
            if (isVisible)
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

void IgmShopExplosiveAmmunitionMenu::ShowConfirmDialog(int id)
{
    if (id < 162 || id > 169)
        return;

    ShopItemInfo info = *GetExplosiveAmmoItemInfoIGM(id - m_unk_C8);
    if (!CGameProgress::GetInstance()->m_upgradesManager.IsItemAvailableForPurchase(info.itemId))
        return;

    if (CGameProgress::GetInstance()->m_upgradesManager.CanAffordItem(info.itemId))
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedItemId(info.itemId);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(4);
    }
    else
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(13);
    }
    FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
}

void IgmShopExplosiveAmmunitionMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_SLIDE)
    {
        if (event.m_unk_20 == 158)
        {
            FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(158));
            if (!event.m_unk_24)
                arrow->Slide(event.m_unk_18, event.m_unk_1C);
        }
        return;
    }

    if (event.m_unk_C != EVENT_CLICK)
        return;

    FlashManager::GetInstance();
    switch (event.m_unk_20)
    {
    case 162:
        FLASH_DBG(8, "IGM_SHOP_EA_ITEM1");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(162);
        break;
    case 163:
        FLASH_DBG(8, "IGM_SHOP_EA_ITEM2");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(163);
        break;
    case 164:
        FLASH_DBG(8, "IGM_SHOP_EA_ITEM3");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(164);
        break;
    case 165:
        FLASH_DBG(8, "IGM_SHOP_EA_ITEM4");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(165);
        break;
    case 166:
        FLASH_DBG(8, "IGM_SHOP_EA_ITEM5");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(166);
        break;
    case 167:
        FLASH_DBG(8, "IGM_SHOP_EA_ITEM6");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(167);
        break;
    case 168:
        FLASH_DBG(8, "IGM_SHOP_EA_ITEM7");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(168);
        break;
    case 169:
        FLASH_DBG(8, "IGM_SHOP_EA_ITEM8");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(169);
        break;
    case 158:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(158));
        arrow->EndSlide(false);
        FLASH_DBG(8, "ST_ARM_SLIDE %d", arrow->GetCurrentMenuIndex());
        break;
    }
    case 160:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!arrow->IsSlideingNow() && !m_unk_C1)
        {
            if (arrow->GetCurrentMenuIndex() < arrow->GetItemCount() - 2)
            {
                arrow->GoForward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_FORWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 < arrow->GetCurrentMenuIndex() - 1)
                    FocusButton(arrow->GetCurrentMenuIndex() - 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_FORWARD WONT ACTIVATE PRESSED VIA SLIDE ");
            arrow->RefreshMenuButtons();
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case 159:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!arrow->IsSlideingNow() && !m_unk_C1)
        {
            if (arrow->GetCurrentMenuIndex() > 1)
            {
                arrow->GoBackward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_BACKWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 > arrow->GetCurrentMenuIndex() + 1)
                    FocusButton(arrow->GetCurrentMenuIndex() + 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_BACKWARD WONT ACTIVATE PRESSED VIA SLIDE ");
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case BUTTON_BACK:
        FLASH_DBG(8, "IGM_BACK");
        FlashManager::GetInstance()->PopMenu(false);
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_RESUME:
        FLASH_DBG(8, "IGM_RESUME");
        CGameSettings::GetInstance()->Save();
        ReturnToGame();
        break;
    case BUTTON_SHOP:
        FLASH_DBG(8, "IGM_SHOP");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack("IgmShopMenu", "Hud");
        break;
    case BUTTON_OPTIONS:
        FLASH_DBG(8, "IGM_OPTIONS");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmOptions", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_INVITE_FRIEND:
        FLASH_DBG(8, "IGM_INVITE_FRIEND");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("OnlineInviteFriendsMenu", false);
        break;
    case BUTTON_ARMORY:
        FLASH_DBG(8, "IGM_ARMORY");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IGMWeaponSelectMenu", false);
        break;
    case BUTTON_RESTART:
        FLASH_DBG(8, "IGM_RESTART");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmRestartMenu", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
}

void IgmShopExplosiveAmmunitionMenu::SetItemTexts()
{
    FlashManager *flash = FlashManager::GetInstance();
    ShopItemInfo info;
    std::string fieldName;

    for (int i = 0; i < 4; ++i)
    {
        info = *GetExplosiveAmmoItemInfoIGM(i);

        char text[1024];
        GXCharToChar(text, GetString(info.titleId), false);
        fieldName = "txt_" + info.name + "_name";
        if (Application::GetInstance()->m_unk_88 == 9 && info.name == "eaitem7")
            flash->SetTextScaled(fieldName.c_str(), text, false, 0.65f);
        else
            flash->SetText(fieldName.c_str(), text, false, Application::GetInstance()->m_unk_88 == 9);
        flash->SetVisible(fieldName.c_str(), true, false);

        GXCharToChar(text, GetString(info.descriptionId), false);
        fieldName = "txt_" + info.name + "_desc";
        if (info.name == "eaitem7" && Application::GetInstance()->m_unk_88 == 4)
            flash->SetTextScaled(fieldName.c_str(), text, false, 0.9f);
        else
            flash->SetText(fieldName.c_str(), text, false, Application::GetInstance()->m_unk_88 == 9);
        flash->SetVisible(fieldName.c_str(), true, false);

        char price[16];
        FormatNumber(price, CGameProgress::GetInstance()->m_upgradesManager.GetItemCost(info.itemId), 15, true);
        fieldName = "txt_" + info.name + "_price";
        flash->SetText(fieldName.c_str(), price, false);
        flash->SetVisible(fieldName.c_str(), true, false);
    }
}

void IgmShopExplosiveAmmunitionMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);

    char title[1024];
    GXCharToChar(title, GetString(1062), false);
    flash->SetText("txt_eatitle", title, false, true);
    flash->SetVisible("txt_eatitle", true, false);

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    arrow->AddMenuBtnsForEvents();
    arrow->RefreshMenuButtons();

    UpdateButtonPositions();
    ShowMoney();
    SetItemTexts();

    GetFlashEventManager()->SetHandler(this);

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_8 == BUTTON_INVITE_FRIEND)
        {
            if (MpManager::GetInstance()->IsBluetooth() || MpManager::GetInstance()->IsWiFi())
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
            else
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_0);
        }
    }
}

void IgmShopExplosiveAmmunitionMenu::InitButtons()
{
    std::string buttonName;
    ShopItemInfo info;
    std::vector<std::string> names;

    for (int i = 0; i < 4; ++i)
    {
        info = *GetExplosiveAmmoItemInfoIGM(i);
        buttonName = "btn_" + info.name;
        FlashEventableObject *button = new FlashButton(buttonName.c_str(), i + m_unk_C8, NULL, -1, true, false);
        m_unk_5C.push_back(button);
        names.push_back(buttonName);
    }

    FlashArrowMenu *arrow = new FlashArrowMenu("btn_earrow_up", 159, "btn_earrow_d", 160, names, 10, 1, false, 158, true);
    arrow->SetOffset(1, 1);
    arrow->SetDirection(true);
    m_unk_5C.push_back(arrow);
    m_unk_CC = static_cast<int>(m_unk_5C.size()) - 1;

    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 764, false, false));
}

IgmShopExplosiveAmmunitionMenu::IgmShopExplosiveAmmunitionMenu()
    : MenuState("IgmShopExplosiveAmunitionMenu")
{
    m_unk_C1 = false;
    m_unk_C4 = 0;
    m_unk_C8 = 162;
    m_unk_90.push_back(29);
    m_unk_90.push_back(13);

    if (MpManager::GetInstance() && MpManager::Singleton->IsMultiplayerGame())
        m_unk_90.push_back(20);
    else
        m_unk_90.push_back(19);

    InitButtons();
}

bool IgmShopAmunitionMenu::Notify(const MenuWidget *, int)
{
    return true;
}

IgmShopAmunitionMenu::~IgmShopAmunitionMenu()
{
}

void IgmShopAmunitionMenu::FocusLowerControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    const int count = arrow->GetItemCount();
    if (focused >= count - 1)
        return;

    if (current + 1 == focused && current < count - 2)
    {
        arrow->GoForward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused + 1);
}

void IgmShopAmunitionMenu::FocusUpperControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    if (arrow->IsSlideingNow() || m_unk_C1)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    if (focused <= 0)
        return;

    if (current - 1 == focused && current > 1)
    {
        arrow->GoBackward(-1);
        m_unk_C1 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused - 1);
}

void IgmShopAmunitionMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_unk_20 == 0)
        return;

    if (m_unk_A4 != -1 && m_unk_5C[m_unk_A4]->m_unk_8 == event.m_unk_20)
        return;

    const int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->GetCurrentMenuIndex();

    int index = 0;
    for (std::vector<FlashEventableObject *>::const_iterator it = m_unk_5C.begin(); it != m_unk_5C.end(); ++it)
    {
        if ((*it)->m_unk_8 == event.m_unk_20)
            break;
        ++index;
    }

    // only the item in the middle, its neighbours and the back button react
    if (index != current && index != current - 1 && index != current + 1 && index != m_unk_B0)
        return;

    if (m_unk_A4 != -1)
    {
        FlashEventableObject *previous = m_unk_5C[m_unk_A4];
        if (previous->m_unk_8 == event.m_unk_20)
            return;
        if (previous->m_unk_4 == FlashEventableObject::E_STATE_8)
            previous->SetState(FlashEventableObject::E_STATE_0);
        m_unk_A4 = -1;
    }

    m_unk_A4 = index;
    if (index != -1)
        m_unk_5C[index]->SetState(FlashEventableObject::E_STATE_8);
}

void IgmShopAmunitionMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void IgmShopAmunitionMenu::ShowMoney()
{
    char text[32];
    FormatNumber(text, CGameProgress::GetInstance()->m_upgradesManager.m_unk_0, 31, true);
    FlashManager::GetInstance()->SetText("txt_credits", text, false);
}

void IgmShopAmunitionMenu::Update()
{
    MenuState::Update();
    if (!m_unk_C1)
        return;

    m_unk_C4 += Application::GetInstance()->m_unk_74;
    if (m_unk_C4 > 299)
        UpdateButtonPositions();
}

void IgmShopAmunitionMenu::UpdateButtonPositions()
{
    m_unk_C1 = false;
    m_unk_C4 = 0;

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_C == 0 && m_unk_5C[i]->m_unk_8 != BUTTON_BACK && m_unk_5C[i]->m_unk_8 != 147 && m_unk_5C[i]->m_unk_8 != 146 &&
            m_unk_5C[i]->m_unk_8 != BUTTON_OPTIONS && m_unk_5C[i]->m_unk_8 != BUTTON_RESUME && m_unk_5C[i]->m_unk_8 != BUTTON_SHOP &&
            m_unk_5C[i]->m_unk_8 != BUTTON_ARMORY && m_unk_5C[i]->m_unk_8 != BUTTON_INVITE_FRIEND && m_unk_5C[i]->m_unk_8 != BUTTON_RESTART)
        {
            glitch::core::recti *bounds = &m_unk_5C[i]->GetBounds();
            glitch::core::position2d<int> pos = m_unk_5C[i]->GetPos();
            m_unk_5C[i]->SetBounds(bounds, pos.X, pos.Y);

            // only the item in the middle and its neighbours can be pressed
            const unsigned int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->GetCurrentMenuIndex();
            const bool isVisible = i == current || i == current - 1 || i == current + 1;
            if (isVisible)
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

void IgmShopAmunitionMenu::ShowConfirmDialog(int id)
{
    if (id < 149 || id > 156)
        return;

    ShopItemInfo info = *GetAmmoItemInfoIGM(id - m_unk_C8);
    if (!CGameProgress::GetInstance()->m_upgradesManager.IsItemAvailableForPurchase(info.itemId))
        return;

    if (CGameProgress::GetInstance()->m_upgradesManager.CanAffordItem(info.itemId))
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedItemId(info.itemId);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(4);
    }
    else
    {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(13);
    }
    FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
}

void IgmShopAmunitionMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_SLIDE)
    {
        if (event.m_unk_20 == 145)
        {
            FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(145));
            if (!event.m_unk_24)
                arrow->Slide(event.m_unk_18, event.m_unk_1C);
        }
        return;
    }

    if (event.m_unk_C != EVENT_CLICK)
        return;

    FlashManager::GetInstance();
    switch (event.m_unk_20)
    {
    case 149:
        FLASH_DBG(8, "IGM_SHOP_A_ITEM1");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(149);
        break;
    case 150:
        FLASH_DBG(8, "IGM_SHOP_A_ITEM2");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(150);
        break;
    case 151:
        FLASH_DBG(8, "IGM_SHOP_A_ITEM3");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(151);
        break;
    case 152:
        FLASH_DBG(8, "IGM_SHOP_A_ITEM4");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(152);
        break;
    case 153:
        FLASH_DBG(8, "IGM_SHOP_A_ITEM5");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(153);
        break;
    case 154:
        FLASH_DBG(8, "IGM_SHOP_A_ITEM6");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(154);
        break;
    case 155:
        FLASH_DBG(8, "IGM_SHOP_A_ITEM7");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(155);
        break;
    case 156:
        FLASH_DBG(8, "IGM_SHOP_A_ITEM8");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(156);
        break;
    case 145:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(145));
        arrow->EndSlide(false);
        FLASH_DBG(8, "ST_ARM_SLIDE %d", arrow->GetCurrentMenuIndex());
        break;
    }
    case 147:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!arrow->IsSlideingNow() && !m_unk_C1)
        {
            if (arrow->GetCurrentMenuIndex() < arrow->GetItemCount() - 2)
            {
                arrow->GoForward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_FORWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 < arrow->GetCurrentMenuIndex() - 1)
                    FocusButton(arrow->GetCurrentMenuIndex() - 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_FORWARD WONT ACTIVATE PRESSED VIA SLIDE ");
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case 146:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!arrow->IsSlideingNow() && !m_unk_C1)
        {
            if (arrow->GetCurrentMenuIndex() > 1)
            {
                arrow->GoBackward(-1);
                m_unk_C1 = true;
                FLASH_DBG(8, "ST_ARM_BACKWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 > arrow->GetCurrentMenuIndex() + 1)
                    FocusButton(arrow->GetCurrentMenuIndex() + 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_BACKWARD WONT ACTIVATE PRESSED VIA SLIDE ");
            arrow->RefreshMenuButtons();
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case BUTTON_BACK:
        FLASH_DBG(8, "IGM_BACK");
        FlashManager::GetInstance()->PopMenu(false);
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_RESUME:
        FLASH_DBG(8, "IGM_RESUME");
        CGameSettings::GetInstance()->Save();
        ReturnToGame();
        break;
    case BUTTON_SHOP:
        FLASH_DBG(8, "IGM_SHOP");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack("IgmShopMenu", "Hud");
        break;
    case BUTTON_OPTIONS:
        FLASH_DBG(8, "IGM_OPTIONS");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmOptions", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_INVITE_FRIEND:
        FLASH_DBG(8, "IGM_INVITE_FRIEND");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("OnlineInviteFriendsMenu", false);
        break;
    case BUTTON_ARMORY:
        FLASH_DBG(8, "IGM_ARMORY");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IGMWeaponSelectMenu", false);
        break;
    case BUTTON_RESTART:
        FLASH_DBG(8, "IGM_RESTART");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmRestartMenu", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
}

void IgmShopAmunitionMenu::SetItemTexts()
{
    FlashManager *flash = FlashManager::GetInstance();
    ShopItemInfo info;
    std::string fieldName;

    for (int i = 0; i < 4; ++i)
    {
        info = *GetAmmoItemInfoIGM(i);

        char text[1024];
        GXCharToChar(text, GetString(info.titleId), false);
        fieldName = "txt_" + info.name + "_name";
        flash->SetText(fieldName.c_str(), text, false, Application::GetInstance()->m_unk_88 == 9);
        flash->SetVisible(fieldName.c_str(), true, false);

        GXCharToChar(text, GetString(info.descriptionId), false);
        fieldName = "txt_" + info.name + "_desc";
        flash->SetText(fieldName.c_str(), text, false, Application::GetInstance()->m_unk_88 == 9 && info.name == "aitem7");
        flash->SetVisible(fieldName.c_str(), true, false);

        char price[16];
        FormatNumber(price, CGameProgress::GetInstance()->m_upgradesManager.GetItemCost(info.itemId), 15, true);
        fieldName = "txt_" + info.name + "_price";
        flash->SetText(fieldName.c_str(), price, false);
        flash->SetVisible(fieldName.c_str(), true, false);
    }
}

void IgmShopAmunitionMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);

    char title[1024];
    GXCharToChar(title, GetString(1061), false);
    flash->SetText("txt_atitle", title, false, true);
    flash->SetVisible("txt_atitle", true, false);

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
    arrow->AddMenuBtnsForEvents();
    arrow->RefreshMenuButtons();

    UpdateButtonPositions();
    ShowMoney();
    SetItemTexts();

    GetFlashEventManager()->SetHandler(this);

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_8 == BUTTON_INVITE_FRIEND)
        {
            if (MpManager::GetInstance()->IsBluetooth() || MpManager::GetInstance()->IsWiFi())
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
            else
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_0);
        }
    }
}

void IgmShopAmunitionMenu::InitButtons()
{
    std::string buttonName;
    ShopItemInfo info;
    std::vector<std::string> names;

    for (int i = 0; i < 4; ++i)
    {
        info = *GetAmmoItemInfoIGM(i);
        buttonName = "btn_" + info.name;
        FlashEventableObject *button = new FlashButton(buttonName.c_str(), i + m_unk_C8, NULL, -1, false, false);
        m_unk_5C.push_back(button);
        names.push_back(buttonName);
    }

    FlashArrowMenu *arrow = new FlashArrowMenu("btn_arrow_up", 146, "btn_arrow_d", 147, names, 10, 1, false, 145, true);
    arrow->SetOffset(1, 1);
    arrow->SetDirection(true);
    m_unk_5C.push_back(arrow);
    m_unk_CC = static_cast<int>(m_unk_5C.size()) - 1;

    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 764, false, false));
}

IgmShopAmunitionMenu::IgmShopAmunitionMenu()
    : MenuState("IgmShopAmunitionMenu")
{
    m_unk_C1 = false;
    m_unk_C4 = 0;
    m_unk_C8 = 149;
    m_unk_90.push_back(16);
    m_unk_90.push_back(13);

    if (MpManager::GetInstance() && MpManager::Singleton->IsMultiplayerGame())
        m_unk_90.push_back(20);
    else
        m_unk_90.push_back(19);

    InitButtons();
}

bool IgmShopBuyMoreCoinsMenu::Notify(const MenuWidget *, int)
{
    return true;
}

IgmShopBuyMoreCoinsMenu::~IgmShopBuyMoreCoinsMenu()
{
}

void IgmShopBuyMoreCoinsMenu::FocusLowerControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4]);
    if (arrow->IsSlideingNow() || m_unk_C8)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    const int count = arrow->GetItemCount();
    if (focused >= count - 1)
        return;

    if (current + 1 == focused && current < count - 2)
    {
        arrow->GoForward(-1);
        m_unk_C8 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused + 1);
}

void IgmShopBuyMoreCoinsMenu::FocusUpperControl()
{
    const int focused = m_unk_A4;
    if (m_unk_B0 == focused)
        return;

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4]);
    if (arrow->IsSlideingNow() || m_unk_C8)
        return;

    const int current = arrow->GetCurrentMenuIndex();
    if (focused <= 0)
        return;

    if (current - 1 == focused && current > 1)
    {
        arrow->GoBackward(-1);
        m_unk_C8 = true;
        arrow->GetCurrentMenuIndex();
    }
    FocusButton(focused - 1);
}

void IgmShopBuyMoreCoinsMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_unk_20 == 0)
        return;

    if (m_unk_A4 != -1 && m_unk_5C[m_unk_A4]->m_unk_8 == event.m_unk_20)
        return;

    const int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4])->GetCurrentMenuIndex();

    int index = 0;
    for (std::vector<FlashEventableObject *>::const_iterator it = m_unk_5C.begin(); it != m_unk_5C.end(); ++it)
    {
        if ((*it)->m_unk_8 == event.m_unk_20)
            break;
        ++index;
    }

    // only the item in the middle, its neighbours and the back button react
    if (index != current && index != current - 1 && index != current + 1 && index != m_unk_B0)
        return;

    if (m_unk_A4 != -1)
    {
        FlashEventableObject *previous = m_unk_5C[m_unk_A4];
        if (previous->m_unk_8 == event.m_unk_20)
            return;
        if (previous->m_unk_4 == FlashEventableObject::E_STATE_8)
            previous->SetState(FlashEventableObject::E_STATE_0);
        m_unk_A4 = -1;
    }

    m_unk_A4 = index;
    if (index != -1)
        m_unk_5C[index]->SetState(FlashEventableObject::E_STATE_8);
}

void IgmShopBuyMoreCoinsMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance()->SetVisible("widgetIGM", false, false);
    FlashManager::GetInstance()->SetVisible("mc_objectivesbg", false, false);
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

void IgmShopBuyMoreCoinsMenu::ShowMoney()
{
    char text[32];
    FormatNumber(text, CGameProgress::GetInstance()->m_upgradesManager.m_unk_0, 31, true);
    FlashManager::GetInstance()->SetText("txt_credits", text, false);
    FlashManager::GetInstance()->SetVisible("txt_credits", true, false);
    FlashManager::GetInstance()->SetVisible("mc_credits", true, false);
}

void IgmShopBuyMoreCoinsMenu::Update()
{
    MenuState::Update();
    if (!m_unk_C8)
        return;

    m_unk_CC += Application::GetInstance()->m_unk_74;
    if (m_unk_CC > 299)
        UpdateButtonPositions();
}

void IgmShopBuyMoreCoinsMenu::UpdateButtonPositions()
{
    m_unk_C8 = false;
    m_unk_CC = 0;

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_C == 0 && m_unk_5C[i]->m_unk_8 != BUTTON_BACK && m_unk_5C[i]->m_unk_8 != 134 && m_unk_5C[i]->m_unk_8 != 133 &&
            m_unk_5C[i]->m_unk_8 != BUTTON_OPTIONS && m_unk_5C[i]->m_unk_8 != BUTTON_RESUME && m_unk_5C[i]->m_unk_8 != BUTTON_SHOP &&
            m_unk_5C[i]->m_unk_8 != BUTTON_ARMORY && m_unk_5C[i]->m_unk_8 != BUTTON_INVITE_FRIEND && m_unk_5C[i]->m_unk_8 != BUTTON_RESTART)
        {
            glitch::core::recti *bounds = &m_unk_5C[i]->GetBounds();
            glitch::core::position2d<int> pos = m_unk_5C[i]->GetPos();
            m_unk_5C[i]->SetBounds(bounds, pos.X, pos.Y);

            // only the item in the middle and its neighbours can be pressed
            const unsigned int current = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4])->GetCurrentMenuIndex();
            const bool isVisible = i == current || i == current - 1 || i == current + 1;
            if (isVisible)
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

void IgmShopBuyMoreCoinsMenu::ShowConfirmDialog(int id)
{
    if (id < 136 || id > 140)
        return;

    CoinItemInfo info = *GetCoinItemInfoIGM(id - m_unk_D0);
    FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
    FlashManager::GetInstance()->ConfrimForActionMenu()->SetWantedCashPackageId(info.cashPackageId);
    FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(5);
    FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
}

void IgmShopBuyMoreCoinsMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_SLIDE && event.m_unk_20 == 132)
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(132));
        if (!event.m_unk_24)
            arrow->Slide(event.m_unk_18, event.m_unk_1C);
    }

    if (event.m_unk_C != EVENT_CLICK)
        return;

    switch (event.m_unk_20)
    {
    case 136:
        FLASH_DBG(8, "IGM_SHOP_C_ITEM1");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(136);
        break;
    case 137:
        FLASH_DBG(8, "IGM_SHOP_C_ITEM2");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(137);
        break;
    case 138:
        FLASH_DBG(8, "IGM_SHOP_C_ITEM3");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(138);
        break;
    case 139:
        FLASH_DBG(8, "IGM_SHOP_C_ITEM4");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(139);
        break;
    case 140:
        FLASH_DBG(8, "IGM_SHOP_C_ITEM5");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        ShowConfirmDialog(140);
        break;
    case 132:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(132));
        arrow->EndSlide(false);
        FLASH_DBG(8, "ST_ARM_SLIDE %d", arrow->GetCurrentMenuIndex());
        break;
    }
    case 134:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4]);
        if (!m_unk_C8)
        {
            if (arrow->GetCurrentMenuIndex() < arrow->GetItemCount() - 2)
            {
                arrow->GoForward(-1);
                m_unk_C8 = true;
                printf("ST_ARM_FORWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 < arrow->GetCurrentMenuIndex() - 1)
                    FocusButton(arrow->GetCurrentMenuIndex() - 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_FORWARD WONT ACTIVATE PRESSED VIA SLIDE ");
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case 133:
    {
        FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4]);
        if (!m_unk_C8)
        {
            if (arrow->GetCurrentMenuIndex() > 1)
            {
                arrow->GoBackward(-1);
                m_unk_C8 = true;
                printf("ST_ARM_BACKWARD %d", arrow->GetCurrentMenuIndex());
                if (m_unk_A4 > arrow->GetCurrentMenuIndex() + 1)
                    FocusButton(arrow->GetCurrentMenuIndex() + 1);
            }
        }
        else
        {
            FLASH_DBG(8, "ST_ARM_BACKWARD WONT ACTIVATE PRESSED VIA SLIDE ");
            arrow->RefreshMenuButtons();
        }
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
    case BUTTON_BACK:
        FLASH_DBG(8, "IGM_BACK");
        FlashManager::GetInstance()->PopMenu(false);
        VoxSoundManager::GetInstance()->Play("sfx_dealer_int_wrong_answer", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_RESUME:
        FLASH_DBG(8, "IGM_RESUME");
        CGameSettings::GetInstance()->Save();
        ReturnToGame();
        break;
    case BUTTON_SHOP:
        FLASH_DBG(8, "IGM_SHOP");
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        GoToPrevFlashMenuInStack("IgmShopMenu", "Hud");
        break;
    case BUTTON_OPTIONS:
        FLASH_DBG(8, "IGM_OPTIONS");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmOptions", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_INVITE_FRIEND:
        FLASH_DBG(8, "IGM_INVITE_FRIEND");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("OnlineInviteFriendsMenu", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_ARMORY:
        FLASH_DBG(8, "IGM_ARMORY");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IGMWeaponSelectMenu", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    case BUTTON_RESTART:
        FLASH_DBG(8, "IGM_RESTART");
        GoToPrevFlashMenuInStack(ReturnRightIgmMenuName(), "Hud");
        FlashManager::GetInstance()->PushMenu("IgmRestartMenu", false);
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        break;
    }
}

void IgmShopBuyMoreCoinsMenu::SetItemTexts()
{
    FlashManager *flash = FlashManager::GetInstance();
    CoinItemInfo info;
    std::string fieldName;
    std::string amount;

    char coins[256];
    GXCharToChar(coins, GetString(835), false);
    char getIt[64];
    GXCharToChar(getIt, GetString(911), false);

    for (int i = 0; i < 5; ++i)
    {
        info = *GetCoinItemInfoIGM(i);

        char number[16];
        FormatNumber(number, CGameProgress::GetInstance()->m_upgradesManager.GetFakeMoneyGainFromRealMoneyPack(info.cashPackageId), 15, true);

        fieldName = "txt_" + info.name + "_name";
        flash->SetVisible(fieldName.c_str(), false, false);

        fieldName = "txt_" + info.name + "_desc";
        amount = number;
        amount += " ";
        amount += coins;
        flash->SetText(fieldName.c_str(), amount.c_str(), false);
        flash->SetVisible(fieldName.c_str(), true, false);

        fieldName = "txt_" + info.name + "_getit";
        flash->SetText(fieldName.c_str(), getIt, false);
        flash->SetVisible(fieldName.c_str(), true, false);

        float scale = 1.0f;
        if (Application::GetInstance()->m_unk_88 == 6)
            scale = SMALL_TEXT;
        if (Application::GetInstance()->m_unk_88 == 7)
            scale = SMALL_TEXT;
        if (Application::GetInstance()->m_unk_88 == 5)
            scale = 0.6f;
        fieldName = "txt_" + info.name + "_num";
        flash->SetTextScaled(fieldName.c_str(), number, false, scale);
        flash->SetVisible(fieldName.c_str(), true, false);
    }
}

void IgmShopBuyMoreCoinsMenu::ShowUsername()
{
    FlashCharacter *playerName = new FlashCharacter("txt_playername", false);
    playerName->SetVisible(true);

    if (MpManager::GetInstance()->IsMultiplayerGame())
        playerName->SetText(XPlayerManager::GetInstance()->pad_12, true);
    else
        playerName->SetText("", true);
}

void IgmShopBuyMoreCoinsMenu::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("widgetIGM", true, false);
    flash->SetVisible("mc_objectivesbg", true, false);
    flash->SetVisible("btn_invitefriends", false, false);
    flash->SetVisible("txt_invitefriends", false, false);

    char title[1024];
    GXCharToChar(title, GetString(905), false);
    flash->SetText("txt_gmctitle", title, false);
    flash->SetVisible("txt_gmctitle", true, false);

    FlashArrowMenu *arrow = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_D4]);
    arrow->AddMenuBtnsForEvents();
    arrow->RefreshMenuButtons();

    UpdateButtonPositions();
    ShowMoney();
    ShowUsername();
    SetItemTexts();

    GetFlashEventManager()->SetHandler(this);

    for (int i = 0; i < m_unk_5C.size(); ++i)
    {
        if (m_unk_5C[i]->m_unk_8 == BUTTON_INVITE_FRIEND)
        {
            if (MpManager::GetInstance()->IsBluetooth() || MpManager::GetInstance()->IsWiFi())
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_1);
            else
                m_unk_5C[i]->SetState(FlashEventableObject::E_STATE_0);
        }
    }
}

void IgmShopBuyMoreCoinsMenu::InitButtons()
{
    std::string buttonName;
    CoinItemInfo info;
    std::vector<std::string> names;

    for (int i = 0; i < 5; ++i)
    {
        info = *GetCoinItemInfoIGM(i);
        buttonName = "btn_" + info.name;
        FlashEventableObject *button = new FlashButton(buttonName.c_str(), i + m_unk_D0, NULL, -1, false, false);
        m_unk_5C.push_back(button);
        names.push_back(buttonName);
    }

    FlashArrowMenu *arrow = new FlashArrowMenu("btn_gtc_arrow_up", 133, "btn_gtc_arrow_down", 134, names, 10, 1, false, 132, true);
    arrow->SetOffset(1, 1);
    arrow->SetDirection(true);
    m_unk_5C.push_back(arrow);
    m_unk_D4 = static_cast<int>(m_unk_5C.size()) - 1;

    m_unk_5C.push_back(new FlashButton("btn_igmback", BUTTON_BACK, "txt_back", 764, false, false));
}

IgmShopBuyMoreCoinsMenu::IgmShopBuyMoreCoinsMenu()
    : MenuState("IgmShopCoinsMenu")
{
    m_unk_C8 = false;
    m_unk_CC = 0;
    m_unk_D0 = 136;
    m_unk_90.push_back(13);
    m_unk_90.push_back(21);

    if (MpManager::GetInstance() && MpManager::Singleton->IsMultiplayerGame())
        m_unk_90.push_back(20);
    else
        m_unk_90.push_back(19);

    InitButtons();
}

}
