#include "game/GS_EndMultiplayer.h"
#include "game/Application.h"
#include "game/CLobbySkin.h"
#include "game/COnline.h"
#include "game/MpManager.h"
#include "game/XPlayerLeaderBoard.h"
#include "game/XPlayerManager.h"

static inline XPlayerManager* GetXPlayerManager()
{
    if (!XPlayerManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
            "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    }
    return XPlayerManager::Singleton;
}

void GS_EndMultiplayer::Update()
{
    const int timer = m_timer;
    if (timer <= 0)
        return;

    m_timer = timer - Application::GetInstance()->m_unk_74;

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
            "../../src/MultiplayerManager/MpManager.h");
    }
    if (!MpManager::Singleton->IsOnline())
        return;

    if (!m_unk_21) {
        if (!m_unk_20) {
            if (!XPlayerManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
                    "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
            }
            XPlayerLeaderBoard* leaderboard = static_cast<XPlayerLeaderBoard*>(
                GetXPlayerManager()->m_online->m_unk_4);
            if (leaderboard->getLeaderboardState() != 1) {
                if (!XPlayerManager::Singleton) {
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
                        "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
                }
                leaderboard = static_cast<XPlayerLeaderBoard*>(
                    GetXPlayerManager()->m_online->m_unk_4);
                if (leaderboard->getLeaderboardState() == 3)
                    m_unk_20 = true;
            } else {
                m_unk_20 = true;
            }
        }

        if (m_unk_20) {
            CLobbySkin* lobbySkin = GetXPlayerManager()->m_unk_4;
            if (lobbySkin->GetOnlineState() == LOBBY_STATE_13) {
                if (!GetXPlayerManager()->m_unk_4->m_unk_14)
                    m_unk_21 = true;
            }
        }
    }

    if (m_timer > 0)
        return;

    GetXPlayerManager()->m_unk_4->SetOnlineState(LOBBY_STATE_18, LOBBY_STATE_3);
    GetXPlayerManager()->m_unk_4->IsHandleEventLeaveRoom();
}
