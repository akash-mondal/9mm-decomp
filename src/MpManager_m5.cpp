#include "game/Application.h"
#include "game/CGameObject.h"
#include "game/CWeaponComponent.h"
#include "game/Comms.h"
#include "game/FlashManager.h"
#include "game/GS_InGameConnectionLost.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"
#include "game/MyMenuFX.h"
#include "game/RemotePlayerComponent.h"
#include "Menus/ConfrimForActionMenuState.h"
#include "Menus/HudState.h"

extern int S_GetTime();
extern "C" bool MP_IsWLanEnabled();

namespace {

struct MpPlayerSlot
{
    unsigned char m_unk_0;
    unsigned char m_unk_1[20];
    unsigned char m_unk_15;
    unsigned char m_unk_16;
    unsigned char m_unk_17;
    char m_unk_18;
    unsigned char m_unk_19;
};

}

void MpManager::MP_RemoveGamePlayer(int playerIndex)
{
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
    }

    unsigned int playerCount = static_cast<unsigned int>(
        MpManager::Singleton->m_unk_4510.size());
    if (static_cast<unsigned int>(playerIndex) >= playerCount)
        return;
    if (playerIndex < 0)
        return;

    MpPlayerSlot *slots = reinterpret_cast<MpPlayerSlot *>(&this->m_unk_398);
    for (int i = 0; i < 12; ++i) {
        if (playerIndex == static_cast<signed char>(slots[i].m_unk_17)) {
            slots[i].m_unk_0 = 1;
            slots[i].m_unk_15 = 0xff;
            slots[i].m_unk_16 = 0xff;
            slots[i].m_unk_19 = 0xff;
            for (int byte = 0; byte < 20; ++byte)
                slots[i].m_unk_1[byte] = 0;
        }
    }

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
    }
    MpManager::Singleton->m_unk_4510[playerIndex]->Reset();

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
    }
    MpManager::Singleton->m_unk_4510[playerIndex]->m_gameObject->Enable(false);

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
    }
    RemotePlayerComponent *remote = static_cast<RemotePlayerComponent *>(
        MpManager::Singleton->m_unk_4510[playerIndex]->GetRemotePlayerComponent());
    if (remote != NULL && remote->GetWeaponComponent() != NULL) {
        remote->GetWeaponComponent()->StopPlayingShootSound(false);
    }

    if (this->m_comms->m_unk_3C)
        MP_UpdateAloneStatus();

    FlashManager::GetInstance()->UpdateScoreBoard();
}

void MpManager::MP_RemovePlayer(int deviceId)
{
    this->m_unk_4E0[deviceId] = 0;
    this->m_unk_3408[deviceId] = -1;
    this->m_unk_4FE[deviceId] = 0;
    this->m_unk_3480[deviceId] = 0;

    Comms *comms = this->m_comms;
    MpPlayerSlot *slots = reinterpret_cast<MpPlayerSlot *>(&this->m_unk_398);

    if (comms->m_unk_3C) {
        int quitPlayerIndex = -1;
        for (int i = 0; i < 12; ++i) {
            if (deviceId == static_cast<signed char>(slots[i].m_unk_15)) {
                quitPlayerIndex = slots[i].m_unk_17;
                break;
            }
        }
        if (quitPlayerIndex < 0) {
            comms->CommsLog(3,
                "MpManager: MP_GetPlayerIndexForDevice no playerId for device %d!\n",
                deviceId);
            quitPlayerIndex = 0xff;
        }

        MP_ServerSendPlayerQuit(quitPlayerIndex);
        this->m_comms->RemoveDevice(deviceId);

        int playerIndex = -1;
        for (int i = 0; i < 12; ++i) {
            if (deviceId == static_cast<signed char>(slots[i].m_unk_15)) {
                playerIndex = slots[i].m_unk_17;
                break;
            }
        }
        if (playerIndex < 0) {
            this->m_comms->CommsLog(3,
                "MpManager: MP_GetPlayerIndexForDevice no playerId for device %d!\n",
                deviceId);
            playerIndex = 0xff;
        }

        MP_RemoveGamePlayer(playerIndex);
        return;
    }

    if (deviceId != 0) {
        int playerIndex = -1;
        for (int i = 0; i < 12; ++i) {
            if (deviceId == static_cast<signed char>(slots[i].m_unk_15)) {
                playerIndex = slots[i].m_unk_17;
                break;
            }
        }
        if (playerIndex < 0) {
            comms->CommsLog(3,
                "MpManager: MP_GetPlayerIndexForDevice no playerId for device %d!\n",
                deviceId);
            playerIndex = 0xff;
        }

        MP_RemoveGamePlayer(playerIndex);
        return;
    }

    comms->RemoveDevice(0);
    if (!this->m_comms->IsLocal())
        return;

    this->m_unk_3500 = true;
    if (this->m_unk_4510.empty())
        return;

    int playerIndex = -1;
    for (int i = 0; i < 12; ++i) {
        if (slots[i].m_unk_15 == 0) {
            playerIndex = slots[i].m_unk_17;
            break;
        }
    }
    if (playerIndex < 0) {
        this->m_comms->CommsLog(3,
            "MpManager: MP_GetPlayerIndexForDevice no playerId for device %d!\n", 0);
        playerIndex = 0xff;
    }

    MP_RemoveGamePlayer(playerIndex);
}

void MpManager::HandleConnectivityState()
{
    Comms *comms = this->m_comms;

    if (comms != NULL) {
        int connectionMode = comms->m_unk_8;
        if (connectionMode == 1 || connectionMode == 3) {
            if (!MP_IsWLanEnabled()) {
                GS_InGameConnectionLost *connectionLost = new GS_InGameConnectionLost();
                connectionLost->SetModalType(0x16);
                Application::GetInstance()->m_gxStateStack.PushState(connectionLost);
                return;
            }
            comms = this->m_comms;
        }

        if (comms->m_unk_8 == 2) {
            if (!MpManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
            }
            Comms *singletonComms = MpManager::Singleton->m_comms;
            if (!singletonComms->IsConnected()) {
                MenuFX::State *state = FlashManager::GetInstance()->m_myMenuFX->GetCurrentState();
                if (state == NULL)
                    return;
                if (strstr(state->pad_8, "ConfrimForActionMenuState") != NULL)
                    return;

                FlashManager::GetInstance()->PushMenu("ConfrimForActionMenuState", false);
                FlashManager::GetInstance()->ConfrimForActionMenu()->SetConfirmActionType(0x18);
                FlashManager::GetInstance()->ConfrimForActionMenu()->ShowConfirmText();
                return;
            }
            comms = this->m_comms;
        }
    }

    MpPlayerSlot *slots = reinterpret_cast<MpPlayerSlot *>(&this->m_unk_398);

    if (comms->m_unk_3C) {
        for (int i = 0; i < 12; ++i) {
            if (this->MP_GetPlayerDetailsForPlayerId(i)[0x15] == 0xff ||
                this->m_unk_4 == i)
                continue;

            if (this->m_unk_4510[i]->m_unk_88 != 0 &&
                static_cast<unsigned int>(S_GetTime() - this->m_unk_4510[i]->m_unk_88) >
                    0x1f40) {
                this->AddNewConnectionMsg(
                    reinterpret_cast<const char *>(slots[i].m_unk_1), 2);
                this->MP_RemovePlayer(static_cast<signed char>(slots[i].m_unk_15));
                this->m_comms->CommsLog(1, "Server KICK player: %d\n", i);
            }
        }
    } else {
        for (int i = 0; i < 12; ++i) {
            if (this->MP_GetPlayerDetailsForPlayerId(i)[0x15] == 0xff ||
                this->m_unk_4 == i)
                continue;

            int connectivityState = this->m_unk_4510[i]->m_unk_84;
            if (connectivityState == 1) {
                this->m_comms->CommsLog(1,
                    "Low connectivity detected!! with: %d\n", i);
                this->m_unk_4528 = 1;
            } else if (connectivityState == 2) {
                this->m_unk_4529 = 1;
                if (this->m_unk_4524 == -1) {
                    this->m_comms->CommsLog(1,
                        "Bad connectivity detected!! with: %d\n", i);
                    this->m_unk_4524 = 8;
                    this->m_unk_4520 = S_GetTime();
                    Menus::HudState *hud = static_cast<Menus::HudState *>(
                        FlashManager::GetInstance()->GetHud());
                    hud->ShowConnectivityProblem(true);
                }
            } else {
                this->m_unk_4528 = 0;
                this->m_unk_4529 = 0;
                this->m_unk_4524 = -1;
                Menus::HudState *hud = static_cast<Menus::HudState *>(
                    FlashManager::GetInstance()->GetHud());
                hud->ShowConnectivityProblem(false);
            }
            break;
        }

        if (this->m_unk_4524 == 0) {
            this->m_unk_4529 = 0;
            this->m_unk_4524 = -1;
            this->m_comms->CommsLog(1,
                "Client: quit game because of bad connectivity\n");
            GS_InGameConnectionLost *connectionLost = new GS_InGameConnectionLost();
            connectionLost->SetModalType(0x16);
            Application::GetInstance()->m_gxStateStack.PushState(connectionLost);
            return;
        }
    }

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
    }
    Comms *singletonComms = MpManager::Singleton->m_comms;
    if (singletonComms != NULL) {
        if (singletonComms->m_unk_3C)
            return;
        if (singletonComms->IsConnected())
            return;
    }

    this->m_comms->CommsLog(1,
        "Client: quit game because i am not longer connected!\n");
    GS_InGameConnectionLost *connectionLost = new GS_InGameConnectionLost();
    if (this->m_unk_3500) {
        connectionLost->SetModalType(0x19);
        this->m_unk_3500 = false;
        Application::GetInstance()->m_gxStateStack.PushState(connectionLost);
        return;
    }

    connectionLost->SetModalType(0x16);
    Application::GetInstance()->m_gxStateStack.PushState(connectionLost);
}

void MpManager::MP_ServerSyncPlayers()
{
    if (this->m_unk_4C == 0)
        this->m_unk_4C = S_GetTime();

    MpPlayerSlot *slots = reinterpret_cast<MpPlayerSlot *>(&this->m_unk_398);

    for (int deviceId = 0; deviceId < 30; ++deviceId) {
        int stage = this->m_unk_3408[deviceId];
        if (stage < 0)
            continue;

        if (stage <= 0x31) {
            if (S_GetTime() - this->m_unk_3480[deviceId] <= 0x42)
                continue;

            this->m_unk_528[deviceId * 0x32 + stage] =
                -(S_GetTime() - this->m_unk_4C);
            MP_SendReqClock(stage, deviceId);
            this->m_unk_3408[deviceId] = this->m_unk_3408[deviceId] + 1;
            this->m_unk_3480[deviceId] = S_GetTime();
        } else if (stage <= 0x45) {
            this->m_unk_3408[deviceId] = stage + 1;
        } else {
            int bestRtt = 0x7fffffff;
            int bestIndex = -1;
            int *samples = &this->m_unk_528[deviceId * 0x32];
            for (int i = 0; i < 0x32; ++i) {
                int rtt = samples[i];
                if (rtt > 0 && rtt < bestRtt) {
                    bestRtt = rtt;
                    bestIndex = i;
                }
            }

            if (bestIndex < 0) {
                MP_RemovePlayer(deviceId);
                continue;
            }

            this->m_comms->InitRtt(deviceId, bestRtt);
            this->m_comms->SendTimeSynctoClient(deviceId,
                this->m_unk_528[deviceId * 0x32 + bestIndex + 0x5dc]);
            MP_SetRenderDelay(deviceId, bestRtt);
            this->m_unk_3408[deviceId] = -1;
            this->m_unk_4E0[deviceId] = 1;

            Comms *logComms = this->m_comms;
            logComms->CommsLog(1,
                "MpManager: Client %d ready to start. Rtt %d\n", deviceId,
                logComms->m_unk_240[deviceId + 0x21e]);

            this->m_comms->IsDeviceConnected(0);
            for (int i = 1; i < 0x1e; ++i)
                this->m_comms->IsDeviceConnected(i);

            if (this->m_unk_4D4 == 0)
                this->m_unk_4D4 = S_GetTime() - this->m_unk_4C;

            MP_ServerSendStartGame(deviceId);

            int playerIndex = -1;
            for (int i = 0; i < 12; ++i) {
                if (deviceId == static_cast<signed char>(slots[i].m_unk_15)) {
                    playerIndex = slots[i].m_unk_17;
                    break;
                }
            }
            if (playerIndex < 0) {
                this->m_comms->CommsLog(3,
                    "MpManager: MP_GetPlayerIndexForDevice no playerId for device %d!\n",
                    deviceId);
                playerIndex = 0xff;
            }

            MP_ServerSendNewPlayerMessage(playerIndex);
            MP_ServerSendGameState(deviceId);
            MP_ServerSendPlayerInfo(deviceId, true);
            this->m_unk_4FE[deviceId] = 1;
            this->m_unk_520 = S_GetTime();
        }
    }
}
