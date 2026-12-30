#include "Menus/MainMenuIntroState.h"
#include "game/CGameSettings.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

extern FlashEventManager *fn_0004874f();
#define GetFlashEventManager fn_0004874f

namespace Menus {

void MainMenuIntroState::GotFocus()
{
    MenuState::GotFocus();

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
    }
    if (CGameSettings::Singleton->m_unk_8 != 0) {
        CGameSettings::Singleton->m_unk_8 = 0;
    }

    FlashManager *flash = FlashManager::GetInstance();
    flash->SetVisible("mc_circle", true, false);
    flash->SetVisible("mc_lines", true, false);
    flash->SetVisible("mc_eagle", true, false);

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i) {
        GetFlashEventManager()->Add(m_unk_5C[i]);
    }

    GetFlashEventManager()->SetHandler(this);

    glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play("sfx_gun_menu_popup", soundPos, 0, false);

    FlashManager::GetInstance()->GotoFrame("widgetIntro", "fade_in", true);
    m_unk_C1 = true;
}

}
