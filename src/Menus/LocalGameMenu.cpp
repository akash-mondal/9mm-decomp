#include "Menus/LocalGameMenu.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/MpProfile.h"

extern void GXCharToChar(char *, const char *, bool);
extern FlashEventManager *fn_001421c5();

namespace Menus {

bool LocalGameMenu::Notify(const MenuWidget *, int)
{
    return true;
}

int LocalGameMenu::ShowTexts(bool visible)
{
    Application *application = Application::GetInstance();
    CStrings *strings = Application::GetInstance()->m_unk_44;
    char text[1024];
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[160], false);
    FlashManager::GetInstance();
    bool noLogo = application->m_unk_88 == 9;
    FlashManager::GetInstance()->SetText(
        "txt_local_title", text, false, noLogo);
    FlashManager::GetInstance()->SetVisible(
        "btn_lok_local_title", visible, false);
    for (unsigned int index = 0; index < m_unk_5C.size(); ++index)
        static_cast<FlashButton *>(m_unk_5C[index])->SetVisible(visible);
    return 0;
}

void LocalGameMenu::LostFocus()
{
    MenuState::LostFocus();
    ShowTexts(false);
    m_unk_C1 = true;
    fn_001421c5()->RemoveAllObjects();
    fn_001421c5()->SetHandler(0);
}

LocalGameMenu::~LocalGameMenu()
{
}

LocalGameMenu::LocalGameMenu()
    : MenuState("LocalGameMenu")
{
}

void LocalGameMenu::Update()
{
    MenuState::Update();
    if (m_unk_C2 && !WidgetAnimationPlaying())
        FlashManager::GetInstance()->PopMenu(false);
    if (m_unk_C0 && m_unk_C1 && !WidgetAnimationPlaying()) {
        ShowTexts(true);
        m_unk_C1 = false;
    }
}

void LocalGameMenu::GotFocus()
{
    MenuState::GotFocus();
    ShowTexts(false);
    m_unk_C2 = false;
    FlashManager::GetInstance()->SetVisible("mc_logo", false, false);
    for (unsigned int index = 0; index < m_unk_5C.size(); ++index)
        fn_001421c5()->Add(m_unk_5C[index]);
    fn_001421c5()->SetHandler(this);
    if (!MpProfile::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 17,
               "../../src/MultiplayerManager/MpProfile.h");
    }
    if (MpProfile::Singleton->pad_0[0] == '\0' ||
        MpProfile::Singleton->pad_0[1] == '\0')
        FlashManager::GetInstance()->PushMenu("MpChangeNick", false);
}

}
