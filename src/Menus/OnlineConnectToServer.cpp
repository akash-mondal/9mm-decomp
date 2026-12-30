#include "Menus/OnlineConnectToServer.h"
#include "game/CLobbySkin.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/XPlayerManager.h"

int S_GetTime();
extern FlashEventManager *fn_00163a3e();

namespace Menus {

bool OnlineConnectToServer::Notify(const MenuWidget *, int)
{
    return true;
}

void OnlineConnectToServer::LostFocus()
{
    MenuState::LostFocus();
    fn_00163a3e()->RemoveAllObjects();
    fn_00163a3e()->SetHandler(0);
}

void OnlineConnectToServer::GotFocus()
{
    MenuState::GotFocus();
    FlashManager::GetInstance()->SetVisible("txt_ConnectingToServer", false, false);
    fn_00163a3e()->SetHandler(this);

    m_unk_C4 = 1;
    m_unk_CC = false;
    m_unk_CD = false;

    if (XPlayerManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
               "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    }
    XPlayerManager::Singleton->m_unk_4->m_unk_4 = false;

    m_unk_C8 = S_GetTime();
}

OnlineConnectToServer::~OnlineConnectToServer()
{
}

__attribute__((optnone)) OnlineConnectToServer::OnlineConnectToServer()
    : MenuState("OnlineConnectToServer")
{
    m_unk_C4 = 0;
    m_unk_C8 = 0;
    m_unk_CC = false;
    m_unk_CD = false;

    m_unk_90.push_back(0x17);
    m_unk_5C.push_back(new FlashButton("btn_back", 0x104, "txt_back", 0x54, false, false));
}

void OnlineConnectToServer::Update()
{
    if (!MenuState::UpdateLobbyConnectionStatus()) {
        UpdateInternalState();
    }
}

}
