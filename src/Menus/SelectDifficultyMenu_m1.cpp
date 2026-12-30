#include "Menus/SelectDifficultyMenu.h"
#include "game/Application.h"
#include "game/CArmorManager.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GS_Loading.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

extern void GXCharToChar(char *, const char *, bool);
extern void FLASH_DBG(int, char *, ...);
extern const char **GetLevelInfoSP(int);
extern FlashEventManager *fn_0004874f();

namespace Menus {

__attribute__((optnone))
SelectDifficultyMenu::SelectDifficultyMenu()
    : MenuState("SelectDifficultyMenu")
{
    m_unk_90.push_back(27);

    m_unk_C4 = new FlashButton("btn_easy", 0x106, "txt_easy", 0x422, false, false);
    m_unk_5C.push_back(m_unk_C4);
    m_unk_C8 = new FlashButton("btn_medium", 0x107, "txt_medium", 0x423, false, false);
    m_unk_5C.push_back(m_unk_C8);
    m_unk_CC = new FlashButton("btn_hard", 0x108, "txt_hard", 0x424, false, false);
    m_unk_5C.push_back(m_unk_CC);
    m_unk_D0 = new FlashButton("btn_hardcore", 0x109, "txt_hardcore", 0x4ed, false, false);
    m_unk_5C.push_back(m_unk_D0);
    m_unk_DC = new FlashButton("btn_back", 0x104, "txt_back", 0x54, false, false);
    m_unk_5C.push_back(m_unk_DC);

    m_unk_D4 = new FlashCharacter("btn_difficulty_title", false);
    m_unk_D8 = new FlashCharacter("txt_difficulty_title", false);
}

void SelectDifficultyMenu::StartNewGame(int difficulty)
{
    if (!CGameProgress::Singleton[0])
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
               "../../src/GameProgress.h");

    if (!CGameProgress::Singleton[0]->m_unk_8)
    {
        FlashManager::GetInstance()->PopMenu(false);
        return;
    }

    if (!CGameSettings::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    CGameSettings::Singleton->m_unk_58 = difficulty;

    LostFocus();

    GS_Loading *loading = new GS_Loading();
    loading->m_unk_18.assign(*GetLevelInfoSP(0));

    Application::GetInstance()->DeleteSaveGame();

    if (!CGameProgress::Singleton[0])
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
               "../../src/GameProgress.h");
    CGameProgress::Singleton[0]->m_unk_0 = 0;

    if (!CGameProgress::Singleton[0])
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
               "../../src/GameProgress.h");
    CGameProgress::Singleton[0]->m_unk_4 = 0;

    if (!CGameProgress::Singleton[0])
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
               "../../src/GameProgress.h");
    CGameProgress::Singleton[0]->Save();

    if (!CGameProgress::Singleton[0])
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
               "../../src/GameProgress.h");
    CGameProgress::Singleton[0]->m_trophyManager.OnSpLevelStart();

    if (!CGameProgress::Singleton[0])
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
               "../../src/GameProgress.h");
    CGameProgress::Singleton[0]->m_upgradesManager.m_armorManager->ActivateArmor(true);

    FlashManager::GetInstance()->PopAll();
    Application::GetInstance()->m_gxStateStack.ClearStateStack();
    Application::GetInstance()->m_gxStateStack.PushState(loading);
}

void SelectDifficultyMenu::GotFocus()
{
    MenuState::GotFocus();
    FlashManager::GetInstance()->SetVisible("widgetDifficulty", true, false);

    if (!CGameSettings::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    bool showHardcore = CGameSettings::Singleton->m_unk_5D;

    m_unk_D0->SetVisible(showHardcore);
    m_unk_D4->SetVisible(true);

    char buffer[64];
    CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(buffer, strings->m_unk_0 + strings->m_unk_4[0x1080 / 4], true);

    if (Application::GetInstance()->m_unk_88 == 9)
    {
        const char *name = m_unk_D8->GetName();
        FlashManager::GetInstance()->SetTextScaled(name, buffer, false, 0.6f);

        float scale = FlashManager::GetInstance()->m_unk_B8;
        name = m_unk_D8->GetName();
        int x;
        int y;
        FlashManager::GetInstance()->GetPosition(name, x, y);
        int offset = static_cast<int>(15.0f / scale);

        name = m_unk_D8->GetName();
        FlashManager::GetInstance()->SetPosition(name, x, y + offset);
    }
    else
    {
        m_unk_D8->SetText(buffer, false, true);
    }

    m_unk_D8->SetVisible(true);
    fn_0004874f()->SetHandler(this);
}

void SelectDifficultyMenu::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != 2)
        return;

    switch (event.m_unk_20)
    {
    case 0x104:
    {
        FLASH_DBG(8, "BACK");
        glitch::core::vector3df soundPos(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_back", soundPos, 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        return;
    }
    case 0x106:
    {
        FLASH_DBG(8, "DIFFICULTY_EASY");
        glitch::core::vector3df soundPos(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_confirm_level", soundPos, 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        StartNewGame(0);
        return;
    }
    case 0x107:
    {
        FLASH_DBG(8, "DIFFICULTY_MEDIUM");
        glitch::core::vector3df soundPos(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_confirm_level", soundPos, 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        StartNewGame(1);
        return;
    }
    case 0x108:
    {
        FLASH_DBG(8, "DIFFICULTY_HARD");
        glitch::core::vector3df soundPos(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_confirm_level", soundPos, 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        StartNewGame(2);
        return;
    }
    case 0x109:
    {
        FLASH_DBG(8, "DIFFICULTY_HARDCORE");
        glitch::core::vector3df soundPos(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_confirm_level", soundPos, 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        StartNewGame(3);
        return;
    }
    default:
        return;
    }
}

}
