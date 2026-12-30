#include "Menus/OnlineServerList.h"
#include "game/Application.h"
#include "game/CLobbySkin.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashJoinGameTable.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/XPlayerManager.h"

extern void GXCharToChar(char *, const char *, bool);
extern FlashEventManager *fn_001a4dcd();
#define GetFlashEventManager fn_001a4dcd

static __attribute__((noinline, optnone)) void PushInt(std::vector<int> &vec, const int &val)
{
    vec.push_back(val);
}

static __attribute__((noinline, optnone)) void PushWidget(
    std::vector<FlashEventableObject *> &vec, FlashEventableObject *const &val)
{
    vec.push_back(val);
}

namespace Menus {

int OnlineServerList::LocalizePage()
{
    char text[1024];

    CStrings *s1 = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, s1->m_unk_0 + s1->m_unk_4[0xb7c / 4], false);
    FlashManager::GetInstance()->SetText("txt_title_host_online", text, false);
    FlashManager::GetInstance()->SetVisible("txt_title_host_online", true, false);

    CStrings *s2 = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, s2->m_unk_0 + s2->m_unk_4[0xcbc / 4], false);
    FlashManager::GetInstance()->SetText("txt_title_map_online", text, false);
    FlashManager::GetInstance()->SetVisible("txt_title_map_online", true, false);

    CStrings *s3 = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, s3->m_unk_0 + s3->m_unk_4[0xb90 / 4], false);
    FlashManager::GetInstance()->SetText("txt_title_players_online", text, false);
    FlashManager::GetInstance()->SetVisible("txt_title_players_online", true, false);

    CStrings *s4 = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, s4->m_unk_0 + s4->m_unk_4[0xcc0 / 4], false);
    FlashManager::GetInstance()->SetText("txt_title_type_online", text, false);
    FlashManager::GetInstance()->SetVisible("txt_title_type_online", true, false);

    CStrings *s5 = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, s5->m_unk_0 + s5->m_unk_4[0x280 / 4], false);
    FlashManager::GetInstance()->SetText("txt_jointitle", text, false);
    FlashManager::GetInstance()->SetVisible("title_localjoin", true, false);

    return 0;
}

OnlineServerList::OnlineServerList()
    : MenuState("OnlineServerList"),
      m_unk_C8(0),
      m_unk_CC(0),
      m_unk_D0(-1),
      m_unk_D8(false),
      m_unk_DC(0)
{
    PushInt(m_unk_90, 0x18);

    PushWidget(m_unk_5C, new FlashButton("btn_back", 0x104, "txt_back", 0x54, false, false));
    PushWidget(m_unk_5C, new FlashButton("btn_online_refresh", 0x1fd, "txt_refresh2", 0x10c, false, false));
    PushWidget(m_unk_5C, new FlashButton("btn_online_join1", 0x1fc, "txt_join2", 0x10e, false, false));
    m_unk_D4 = static_cast<int>(m_unk_5C.size()) - 1;

    PushWidget(m_unk_5C, new FlashButton("btn_arrow_online_left", 0x1fe, NULL, -1, false, false));
    PushWidget(m_unk_5C, new FlashButton("btn_arrow_online_right", 0x1ff, NULL, -1, false, false));

    m_flashJoinGameTable = new FlashJoinGameTable("tonline", "mc_tonline", 0x1dd, 6);
    PushWidget(m_unk_5C, m_flashJoinGameTable);
}

void OnlineServerList::GotFocus()
{
    MenuState::GotFocus();
    LocalizePage();
    m_unk_DC = 1;

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i) {
        if (m_unk_5C[i]->m_unk_8 == 0x1fe || m_unk_5C[i]->m_unk_8 == 0x1ff) {
            m_unk_5C[i]->SetState(4);
        }
    }

    m_unk_5C[m_unk_D4]->SetState(1);
    FlashManager::GetInstance()->SetVisible("txt_pages_online", false, false);
    GetFlashEventManager()->SetHandler(this);

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    }

    if (MpManager::Singleton->m_unk_28 > 0) {
        if (!XPlayerManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                   "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        }
        XPlayerManager::Singleton->m_unk_4->SetOnlineState(
            static_cast<LobbyState>(7), static_cast<LobbyState>(3));

        if (!XPlayerManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                   "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        }
        XPlayerManager::Singleton->m_unk_4->IsHandleEventFilterRoom_Friend(1);
    } else {
        if (!XPlayerManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                   "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        }
        XPlayerManager::Singleton->m_unk_4->SetOnlineState(
            static_cast<LobbyState>(6), static_cast<LobbyState>(3));

        if (!XPlayerManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                   "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        }
        XPlayerManager::Singleton->m_unk_4->IsHandleEventFilterRoom_Condition();
    }

    m_unk_D8 = false;
    m_unk_CC = 0;
    ShowTablePage();

    if (m_flashJoinGameTable) {
        DeterminePageCount();
        m_flashJoinGameTable->SetVisible(false);
        ShowTablePage();
    }
}

}
