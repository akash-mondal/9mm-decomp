#include "Menus/JoinGameMenuBT.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"

void GXCharToChar(char *, const char *, bool);

extern "C" FlashEventManager *fn_001a9afb();
extern int g_005146dc;

namespace Menus {

bool JoinGameMenuBT::Notify(const MenuWidget *, int)
{
    return true;
}

int JoinGameMenuBT::HandleEvent(const SEventInfo &)
{
    return 0;
}

void JoinGameMenuBT::LostFocus()
{
    MenuState::LostFocus();
    fn_001a9afb()->RemoveAllObjects();
    fn_001a9afb()->SetHandler(0);
    m_unk_C4 = 0;
}

JoinGameMenuBT::~JoinGameMenuBT()
{
}

__attribute__((optnone)) JoinGameMenuBT::JoinGameMenuBT()
    : MenuState("JoinGameMenuBT")
{
    m_unk_C4 = 0;
    m_unk_C8 = false;
    m_unk_C9 = false;
    m_unk_90.push_back(28);
}

__attribute__((optnone)) int JoinGameMenuBT::GotFocus()
{
    MenuState::GotFocus();
    FlashManager *flash = FlashManager::GetInstance();
    CStrings *strings = Application::GetInstance()->m_unk_44;
    char text[1024];
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[1043], false);
    flash->SetText("txt_loggingin", text, false);
    flash->SetVisible("txt_loggingin", true, false);
    fn_001a9afb()->SetHandler(this);
    m_unk_C4 = 1;
    if (!CGameSettings::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    CGameSettings::Singleton->m_unk_68 = 6;
    if (!CGameSettings::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    CGameSettings::Singleton->m_unk_4 = false;
    return g_005146dc;
}

int JoinGameMenuBT::Update()
{
    MenuState::Update();
    return UpdateInternalState();
}

}
