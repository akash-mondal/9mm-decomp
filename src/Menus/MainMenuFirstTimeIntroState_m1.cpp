#include "Menus/MainMenuFirstTimeIntroState.h"
#include "game/CGameSettings.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

extern FlashEventManager *fn_001ab4eb();

namespace Menus {

void MainMenuFirstTimeIntroState::GotFocus()
{
    MenuState::GotFocus();

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    if (CGameSettings::Singleton->m_unk_8 != 0) {
        CGameSettings::Singleton->m_unk_8 = 0;
    }

    FlashManager *flashManager = FlashManager::GetInstance();
    flashManager->SetVisible("mc_circle", true, false);
    flashManager->SetVisible("mc_lines", true, false);
    flashManager->SetVisible("mc_eagle", true, false);

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i) {
        FlashEventableObject *eventableObject = m_unk_5C[i];
        fn_001ab4eb()->Add(eventableObject);
    }
    fn_001ab4eb()->SetHandler(this);

    glitch::core::vector3df soundPos = { 0.0f, 0.0f, 0.0f };
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play("sfx_taurus_reload_st", soundPos, 0, false);

    FlashManager::GetInstance()->GotoFrame("widgetIntro", "fade_in", true);
    m_unk_C1 = true;
}

}
