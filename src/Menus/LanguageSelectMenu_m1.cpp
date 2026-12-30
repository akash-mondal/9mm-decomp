#include "Menus/LanguageSelectMenu.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GS_FlashMainMenu.h"
#include "game/GS_MainMenuLoading.h"
#include "gameswf/character.h"

void GXCharToChar(char *, const char *, bool);
void SetBlackScreen(bool);
extern FlashEventManager *fn_0017c56b();

namespace Menus {

void LanguageSelectMenu::GotFocus()
{
    MenuState::GotFocus();
    FlashManager::GetInstance()->SetVisible("btn_back", true, false);

    FlashManager *flashManager = FlashManager::GetInstance();
    CStrings *strings = Application::GetInstance()->m_unk_44;
    char buffer[1024];
    GXCharToChar(buffer, strings->m_unk_0 + strings->m_unk_4[0x1040 / 4], false);
    flashManager->SetText("txt_title_language", buffer, false);
    flashManager->SetVisible("txt_title_language", true, false);
    flashManager->SetVisible("btn_moregames", false, false);
    flashManager->SetVisible("btn_gllive", false, false);

    if (Application::GetInstance()->m_unk_88 != -1) {
        m_unk_C2 = true;
    } else {
        fn_0017c56b()->GetObject(0x104)->SetVisible(false);
        m_unk_C2 = false;
    }

    static_cast<FlashButton *>(fn_0017c56b()->GetObject(0x124))->SetVisible(false);
    m_unk_C1 = false;
    m_unk_C3 = true;
    fn_0017c56b()->SetHandler(this);
}

void LanguageSelectMenu::Update()
{
    MenuState::Update();
    FlashManager::GetInstance()->SetVisible("txt_title_language", true, false);

    if (m_unk_C1) {
        gameswf::character *highlight = FlashManager::GetInstance()->FindElement("language_highlight");
        if (!highlight || highlight->get_play_state() == 1) {
            FlashManager::GetInstance()->PopMenu(false);
            if (!CGameSettings::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
            }
            if (CGameSettings::Singleton->m_unk_8 != 2) {
                Application::GetInstance()->m_gxStateStack.ClearStateStack();
                GS_FlashMainMenu::s_showSplash = true;
                GS_MainMenuLoading *loading = new GS_MainMenuLoading(false);
                Application::GetInstance()->m_gxStateStack.PushState(loading);
                SetBlackScreen(false);
                if (!CGameSettings::Singleton) {
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
                }
                CGameSettings::Singleton->m_unk_8 = 0;
            }
        }
    }

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
    }
    if (CGameSettings::Singleton->m_unk_8 == 2) {
        Application::GetInstance()->m_gxStateStack.ClearStateStack();
        GS_MainMenuLoading *loading = new GS_MainMenuLoading(false);
        Application::GetInstance()->m_gxStateStack.PushState(loading);
        SetBlackScreen(false);
    }
}

}
