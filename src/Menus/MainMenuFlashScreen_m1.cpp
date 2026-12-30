#include "Menus/MainMenuFlashScreen.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/FlashEventManager.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "game/GS_FlashMainMenu.h"

void GXCharToChar(char *, const char *, bool);
extern void fn_000483fb();
extern FlashEventManager *fn_0004874f();

namespace Menus {

void MainMenuFlashScreen::GotFocus()
{
    MenuState::GotFocus();
    fn_000483fb();

    if (Application::GetInstance()->m_unk_88 == 6) {
        FlashManager::GetInstance()->SetVisible("grb", true, false);
        FlashManager::GetInstance()->SetVisible("grb_splash1", true, false);
        FlashManager::GetInstance()->SetVisible("grb_splash2", true, false);
        FlashManager::GetInstance()->SetVisible("grb_splash3", true, false);
    } else {
        FlashManager::GetInstance()->SetVisible("grb", false, false);
        FlashManager::GetInstance()->SetVisible("grb_splash1", false, false);
        FlashManager::GetInstance()->SetVisible("grb_splash2", false, false);
        FlashManager::GetInstance()->SetVisible("grb_splash3", false, false);
    }

    static_cast<GS_FlashMainMenu *>(Application::GetInstance()->m_gxStateStack.CurrentState())->StopUpdateAndRender();

    FlashManager *flashManager = FlashManager::GetInstance();
    flashManager->SetVisible("mc_circle", false, false);
    flashManager->SetVisible("mc_lines", false, false);
    flashManager->SetVisible("mc_eagle", false, false);

    char buffer[1024];
    CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(buffer, strings->m_unk_0 + strings->m_unk_4[1], true);
    flashManager->SetText("txt_touch", buffer, false);
    flashManager->SetVisible("txt_touch", true, false);

    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(buffer, strings->m_unk_0 + strings->m_unk_4[0x8d4 / 4], true);
    flashManager->SetText("txt_copyright", buffer, false);
    flashManager->SetVisible("txt_copyright", true, false);

    for (int i = 0; i < static_cast<int>(m_unk_5C.end() - m_unk_5C.begin()); ++i) {
        fn_0004874f()->Add(m_unk_5C[i]);
    }
    fn_0004874f()->SetHandler(this);
}

}
