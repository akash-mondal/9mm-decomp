#include "Menus/InGameMenuState.h"
#include "Menus/ConfrimForActionMenuState.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

struct LevelInfoSP
{
    int m_unk_0;
    int m_unk_4;
    int m_unk_8;
    int m_unk_C;
};

extern void GXCharToChar(char *, const char *, bool);
extern LevelInfoSP *GetLevelInfoSP(int);
extern FlashEventManager *fn_0005468d();
void FLASH_DBG(int, char *, ...);

static __attribute__((noinline)) FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

namespace Menus {

__attribute__((optnone)) void InGameMenuState::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *manager = FlashManager::GetInstance();
    manager->SetVisible("mc_objectivesbg", true, false);
    manager->SetVisible("btn_igmback", false, false);
    manager->SetVisible("btn_armory", false, false);
    manager->SetVisible("btn_score", false, false);
    manager->SetVisible("btn_default", false, false);
    manager->SetVisible("btn_maimmenu", true, false);

    char text[1024];
    CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0x30b], false);
    manager->SetText("txt_mainmenu_IGM", text, false);
    manager->SetVisible("txt_mainmenu_IGM", true, false);

    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0x8d], false);
    FlashManager::GetInstance()->SetText("txt_title_objective", text, false);
    FlashManager::GetInstance()->SetVisible("txt_title_objective", true, false);

    bool showObjective = true;
    if (CLevel::GetLevel()->m_unk_5C != -1) {
        Application *app = Application::GetInstance();
        app->m_unk_44 = app->m_unk_4C;

        int messageId = CLevel::GetLevel()->m_unk_5C;
        strings = Application::GetInstance()->m_unk_44;
        GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[messageId], true);

        app = Application::GetInstance();
        app->m_unk_44 = app->m_unk_48;

        CLevel *level = CLevel::GetLevel();
        messageId = level->m_unk_5C;
        CLevel *target = CLevel::GetLevel();
        target->FormatMessage(messageId, text);

        FlashManager::GetInstance()->SetText("txt_objective", text, false);
    } else {
        Application *app = Application::GetInstance();
        app->m_unk_44 = app->m_unk_48;

        const char *levelName = CLevel::GetLevel()->m_unk_6C.c_str();
        int levelIndex = Application::GetInstance()->GetLevelIndexSP(levelName);
        LevelInfoSP *info = GetLevelInfoSP(levelIndex);
        int messageId = info->m_unk_C;
        if (messageId < 0) {
            showObjective = false;
        } else {
            strings = Application::GetInstance()->m_unk_44;
            GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[messageId], true);
            FlashManager::GetInstance()->SetText("txt_objective", text, false);
        }
    }

    FlashManager::GetInstance()->SetVisible("txt_objective", showObjective, false);

    fn_0005468d()->SetHandler(this);
    m_flashEventableObject = fn_0005468d()->GetObject(0xfa);
    fn_0005468d()->SetMenuBehavior(FlashEventManager::MENU_BEHAVIOR_1);
}

__attribute__((optnone))
InGameMenuState::InGameMenuState()
    : MenuState("InGameMenuState")
{
    m_unk_90.push_back(1);
    m_unk_90.push_back(0x13);

    m_unk_5C.push_back(new FlashButton("btn_resume", 0xfa, "txt_resume", 0x306, false, false));
    m_unk_5C.push_back(new FlashButton("btn_shop", 0x67, "txt_shop", 0x386, false, false));
    m_unk_5C.push_back(new FlashButton("btn_options", 0x18, "txt_options", 0x30a, false, false));
    m_unk_5C.push_back(new FlashButton("btn_restart", 0x15, "txt_restart", 0x263, false, false));
    m_unk_5C.push_back(new FlashButton("btn_maimmenu_igm", 0x62, "txt_mainmenu_igm", 0x30b, false, false));
}

__attribute__((optnone)) void InGameMenuState::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2) {
        m_eventInfo.m_weaponSwitcher = event.m_weaponSwitcher;
        m_eventInfo.m_unk_4 = event.m_unk_4;
        *reinterpret_cast<int *>(&m_eventInfo.m_unk_8) =
            *reinterpret_cast<const int *>(&event.m_unk_8);
        m_eventInfo.m_unk_C = event.m_unk_C;
        m_eventInfo.m_unk_10 = event.m_unk_10;
        m_eventInfo.m_unk_14 = event.m_unk_14;
        m_eventInfo.m_unk_18 = event.m_unk_18;
        m_eventInfo.m_unk_1C = event.m_unk_1C;
        m_eventInfo.m_unk_20 = event.m_unk_20;
        m_eventInfo.m_unk_24 = event.m_unk_24;
    }

    if (event.m_unk_C != 2) {
        m_eventInfo.m_unk_4 = 0;
        return;
    }

    switch (event.m_unk_20) {
    case 0x15: {
        FLASH_DBG(8, "IGM_RESTART");
        FlashManager::GetInstance()->PushMenu("IgmRestartMenu", false);

        glitch::core::vector3df soundPos(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);

        CLevel::GetLevel()->SetRestarting(true);
        break;
    }
    case 0x18: {
        FLASH_DBG(8, "IGM_OPTIONS");
        FlashManager::GetInstance()->PushMenu("IgmOptions", false);

        glitch::core::vector3df soundPos(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);
        break;
    }
    case 0x62: {
        FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
        FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(3);
        FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();

        glitch::core::vector3df soundPos(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);

        CLevel::GetLevel()->SetRestarting(true);
        break;
    }
    case 0x67: {
        FLASH_DBG(8, "IGM_SHOP");

        glitch::core::vector3df soundPos(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);

        FlashManager::GetInstance()->PushMenu("IgmShopMenu", false);
        break;
    }
    case 0xfa: {
        FLASH_DBG(8, "IGM_RESUME");

        if (!CGameSettings::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
                   "../../src/GameSettings.h");
        CGameSettings::Singleton->m_unk_D = true;
        if (!CGameSettings::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
                   "../../src/GameSettings.h");
        CGameSettings::Singleton->Save();

        Application::GetInstance()->m_gxStateStack.PopState();
        break;
    }
    default:
        break;
    }

    m_eventInfo.m_unk_4 = 0;
}

}
