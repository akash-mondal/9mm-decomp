#include "Menus/MainMenuState.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

static __attribute__((noinline)) int *HideGlobalButtons()
{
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
    flashManager->SetVisible("btn_lok_exit", false, false);
    return flashManager->SetVisible("btn_lok_exit_first", false, false);
}

static __attribute__((noinline)) FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

namespace Menus {

void SetAlternativeTouchZone(FlashButton *button, const char *screen);

__attribute__((optnone)) MainMenuState::MainMenuState()
    : MenuState("MainMenu")
{
    m_unk_C1 = false;
    m_unk_C2 = false;
    m_unk_C3 = false;
    m_unk_90.push_back(1);

    FlashButton *button = new FlashButton("btn_lok_continue", 0x10a, "txt_continue", 0x31c, false, false);
    SetAlternativeTouchZone(button, "continue_hitzone");
    m_unk_5C.push_back(button);

    button = new FlashButton("btn_lok_multiplayer", 0x105, "txt_multiplayer_main", 0x31e, true, false);
    SetAlternativeTouchZone(button, "multiplayer_hitzone");
    m_unk_5C.push_back(button);

    button = new FlashButton("btn_lok_newgame", 0x10c, "txt_newgame", 0x31d, true, false);
    SetAlternativeTouchZone(button, "newgame_hitzone");
    m_unk_5C.push_back(button);

    button = new FlashButton("btn_lok_levels", 0x10b, "txt_levels", 0x76, false, false);
    SetAlternativeTouchZone(button, "levels_hitzone");
    m_unk_5C.push_back(button);

    button = new FlashButton("btn_lok_options", 0x10d, "txt_options", 0x30a, false, false);
    SetAlternativeTouchZone(button, "options_hitzone");
    m_unk_5C.push_back(button);

    button = new FlashButton("btn_lok_exit", 0x118, "txt_exit", 799, false, false);
    SetAlternativeTouchZone(button, "exit_hitzone");
    m_unk_5C.push_back(button);

    m_unk_5C.push_back(new FlashButton("btn_gllive", 0x113, 0, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_info", 0x10f, "txt_i", 0x543, false, false));
    m_unk_5C.push_back(new FlashButton("btn_moregames", 0x10e, "txt_moregames", 0x385, false, false));

    m_unk_CC[0] = 0;
    m_unk_CC[1] = 1;
    m_unk_CC[2] = 2;
    m_unk_CC[3] = 3;
    m_unk_CC[4] = 4;
    m_unk_CC[5] = 5;
    m_unk_E4[0] = 6;
    m_unk_E4[1] = 7;
    m_unk_E4[2] = 8;
}

void MainMenuState::GotFocus()
{
    MenuState::GotFocus();
    HideGlobalButtons();
    FlashManager::GetInstance()->m_unk_1F0 = 0;

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i) {
        m_unk_5C[i]->SetState(1);
        if (Application::GetInstance()->ExistsSave() || m_unk_5C[i]->m_unk_8 != 0x10a)
            m_unk_5C[i]->SetState(0);
    }

    FlashEventManager *eventManager = GetFlashEventManager();
    return;
    eventManager->SetHandler(this);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    CGameSettings::Singleton->m_unk_4 = 1;

    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Stop("sfx_pause", 0);

    m_unk_C4 = 0;
    m_unk_C8 = !Application::GetInstance()->ExistsSave();
    m_unk_E4[3] = 0;
    m_unk_E4[4] = 1;
}

void MainMenuState::HandleMouseMoveEvent(const SEventInfo &event)
{
    MenuState::HandleMouseMoveEvent(event);

    if (m_unk_A4 <= 5) {
        if (m_unk_A4 != m_unk_C8 && m_unk_C8 != m_unk_E4[3]) {
            glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
            if (!VoxSoundManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
            }
            VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);
        }

        if (m_unk_C4 == 1)
            m_unk_E4[4] = m_unk_C8;
        m_unk_C4 = 0;
        m_unk_C8 = m_unk_A4;
    } else {
        if (m_unk_C8 != m_unk_A4 - 6 && m_unk_C8 != m_unk_E4[4]) {
            glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
            if (!VoxSoundManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
            }
            VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);
        }

        if (m_unk_C4 == 0)
            m_unk_E4[3] = m_unk_C8;
        m_unk_C4 = 1;
        m_unk_C8 = m_unk_A4 - 6;
    }
}

}
