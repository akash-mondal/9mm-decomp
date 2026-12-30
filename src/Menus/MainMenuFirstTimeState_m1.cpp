#include "Menus/MainMenuFirstTimeState.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "glitch/core/rect.h"

extern FlashEventManager *fn_001ab4eb();
extern CGameProgress **g_005146a0;

namespace Menus {

__attribute__((optnone)) MainMenuFirstTimeState::MainMenuFirstTimeState()
    : MenuState("MainMenuFirstTime")
{
    m_unk_C1 = false;
    m_unk_C2 = false;
    m_unk_90.push_back(0x1f);

    m_unk_5C.push_back(new FlashButton(
        "btn_lok_newgame_first", 0x105, "txt_newgame_first", 0x31e, false, false));

    FlashButton *multiplayerButton = new FlashButton(
        "btn_lok_multiplayer_first", 0x10c, "txt_multiplayer_first", 0x31d, false, false);
    m_unk_5C.push_back(multiplayerButton);
    multiplayerButton->m_unk_10 = true;

    m_unk_5C.push_back(new FlashButton(
        "btn_lok_options_first", 0x10d, "txt_options_first", 0x30a, false, false));
    m_unk_5C.push_back(new FlashButton("btn_gllive", 0x113, 0, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_info", 0x10f, 0, -1, false, false));
    m_unk_5C.push_back(new FlashButton(
        "btn_moregames", 0x10e, "txt_moregames", 0x385, false, false));

    int x = 0;
    int y = 0;
    glitch::core::recti hitZone;
    hitZone.m_unk_0 = 0;
    hitZone.m_unk_4 = 0;
    hitZone.m_unk_8 = 0;
    hitZone.m_unk_C = 0;
    FlashManager::GetInstance()->GetBounds(hitZone, "multiplayer_first_hitzone");
    int width = hitZone.m_unk_8 - hitZone.m_unk_0;
    int height = hitZone.m_unk_C - hitZone.m_unk_4;
    FlashManager::GetInstance()->GetPosition("btn_lok_multiplayer_first", x, y);
    x = hitZone.m_unk_0 + x + (hitZone.m_unk_8 - hitZone.m_unk_0) / 2;
    y = hitZone.m_unk_4 + y + (hitZone.m_unk_C - hitZone.m_unk_4) / 2;
    multiplayerButton->SetBounds(x, y, width, height, false);
}

__attribute__((optnone)) void MainMenuFirstTimeState::GotFocus()
{
    MenuState::GotFocus();

    FlashManager *flashManager = FlashManager::GetInstance();
    flashManager->SetVisible("btn_lok_changename", false, false);
    flashManager->SetVisible("btn_lok_local_title", false, false);
    flashManager->SetVisible("btn_lok_joingame", false, false);
    flashManager->SetVisible("btn_lok_creategame", false, false);
    flashManager->SetVisible("btn_lok_multiplayer_title", false, false);
    flashManager->SetVisible("btn_lok_localbt", false, false);
    flashManager->SetVisible("btn_lok_localwifi", false, false);
    flashManager->SetVisible("btn_lok_online", false, false);
    flashManager->SetVisible("btn_lok_mm_language", false, false);
    flashManager->SetVisible("btn_lok_options_title", false, false);
    flashManager->SetVisible("btn_lok_mm_controls", false, false);
    flashManager->SetVisible("btn_lok_mm_sounds", false, false);
    flashManager->SetVisible("btn_lok_mm_advanced", false, false);
    flashManager->SetVisible("btn_lok_mm_help", false, false);
    flashManager->SetVisible("btn_lok_continue", false, false);
    flashManager->SetVisible("btn_lok_multiplayer", false, false);
    flashManager->SetVisible("btn_lok_newgame", false, false);
    flashManager->SetVisible("btn_lok_levels", false, false);
    flashManager->SetVisible("btn_lok_options", false, false);
    flashManager->SetVisible("btn_back", false, false);
    flashManager->SetVisible("btn_default", false, false);
    flashManager->SetVisible("btn_lok_newgame_first", false, false);
    flashManager->SetVisible("btn_lok_multiplayer_first", false, false);
    flashManager->SetVisible("btn_lok_options_first", false, false);

    FlashManager::GetInstance();
    for (unsigned int index = 0; index < m_unk_5C.size(); ++index) {
        m_unk_5C[index]->SetState(1);
        m_unk_5C[index]->SetState(0);
    }

    fn_001ab4eb()->SetHandler(this);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }
    if (!CGameSettings::Singleton->m_unk_62) {
        if (!*g_005146a0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
                   "../../src/GameProgress.h");
        }
        (*g_005146a0)->m_unk_8 = true;
        for (int index = 0; index < 11; ++index) {
            if (!*g_005146a0) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
                       "../../src/GameProgress.h");
            }
            (*g_005146a0)->pad_9[index] = false;
        }
    }
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }
    CGameSettings::Singleton->m_unk_4 = true;
}

}
