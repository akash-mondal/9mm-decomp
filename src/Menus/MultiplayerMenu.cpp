#include "Menus/MultiplayerMenu.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"

void GXCharToChar(char *, const char *, bool);
extern FlashEventManager *fn_00142b25();

namespace Menus {

bool MultiplayerMenu::Notify(const MenuWidget *, int)
{
    return true;
}

int MultiplayerMenu::ShowTexts(bool visible)
{
    FlashManager::GetInstance();
    FlashManager *flash = FlashManager::GetInstance();
    Application *application = Application::GetInstance();
    CStrings *strings = application->m_unk_44;
    char text[1024];
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[797], false);
    flash->SetText("txt_multiplayer_main_title", text, false,
                   application->m_unk_88 == 5 || application->m_unk_88 == 9);
    flash->SetVisible("btn_lok_multiplayer_title", visible, false);
    for (unsigned int index = 0; index < m_unk_5C.size(); ++index)
        static_cast<FlashButton *>(m_unk_5C[index])->SetVisible(visible);
    return 0;
}

void MultiplayerMenu::LostFocus()
{
    MenuState::LostFocus();
    FlashManager::GetInstance();
    ShowTexts(false);
    m_unk_C2 = true;
    fn_00142b25()->RemoveAllObjects();
    fn_00142b25()->SetHandler(0);
}

MultiplayerMenu::~MultiplayerMenu()
{
}

void MultiplayerMenu::Update()
{
    MenuState::Update();
    if (m_unk_C1 && !WidgetAnimationPlaying())
        FlashManager::GetInstance()->PopMenu(false);
    if (m_unk_C0 && m_unk_C2 && !WidgetAnimationPlaying()) {
        ShowTexts(true);
        m_unk_C2 = false;
    }
}

void MultiplayerMenu::GotFocus()
{
    MenuState::GotFocus();
    ShowTexts(false);
    m_unk_C1 = false;
    FlashManager::GetInstance()->SetVisible("mc_logo", false, false);
    for (unsigned int index = 0; index < m_unk_5C.size(); ++index)
        fn_00142b25()->Add(m_unk_5C[index]);
    fn_00142b25()->SetHandler(this);
    if (!CGameSettings::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    CGameSettings::Singleton->m_unk_4 = 1;
}

}
