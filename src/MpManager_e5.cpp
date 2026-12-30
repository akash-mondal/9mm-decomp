#include "game/CArmorManager.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include "game/Comms.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"
#include "game/MpProfile.h"
#include "game/RemotePlayerComponent.h"
#include "game/UDPPacket.h"
#include "Menus/HudState.h"

extern int S_GetTime();
extern MpProfile **g_005146ac;
extern CGameProgress **g_005146a0;

void MpManager::MP_UpdateAloneStatus()
{
    int activePlayers = 0;

    if (this->m_unk_C == 2) {
        int teamPlayers0 = 0;
        int teamPlayers1 = 0;
        MP_GetNumberOfPlayersPerTeam(teamPlayers0, teamPlayers1);
        activePlayers = teamPlayers0 + teamPlayers1;
    } else {
        for (unsigned int index = 0; index < this->m_unk_4510.size(); ++index) {
            if (MP_GetPlayerDetailsForPlayerId(index)[0x15] != 0xff) {
                MpPlayer *player = this->m_unk_4510[index];
                if (player->m_gameObject->m_unk_13C)
                    ++activePlayers;
            }
        }
    }

    bool showWaitingText;
    if (activePlayers >= 2) {
        CLevel::GetLevel()->StopPostEffect(true, -1);
        showWaitingText = false;
    } else {
        InitPostEffect();
        Menus::HudState *hud = static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud());
        hud->ShowWaitingText(true, false);
        showWaitingText = true;
    }

    if (this->m_unk_36) {
        if (!showWaitingText) {
            PlayStartMatchSound();
            this->m_unk_38 = 6000;
            this->m_unk_3C = 5;
            MP_AddStartMatchMessage(true);
        } else {
            this->m_unk_38 = 0;
            this->m_unk_3C = 0;
            MP_AddStartMatchMessage(false);
        }
    } else if (showWaitingText) {
        this->m_unk_38 = 0;
        this->m_unk_3C = 0;
        MP_AddStartMatchMessage(false);
    }

    this->m_unk_36 = showWaitingText;
}

void MpManager::MP_ServerAddDestroyArmorMessage(int playerId)
{
    this->m_unk_3504->addByte(0x28);
    this->m_unk_3504->addByte(static_cast<unsigned char>(playerId));

    if (this->m_unk_4 != playerId)
        return;

    if (!*g_005146a0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b,
            "../../src/GameProgress.h");
    }
    (*g_005146a0)->m_upgradesManager.m_armorManager->DestroyArmor();
}

void MpManager::MP_StartServerBT()
{
    this->m_comms->StartServer_BT();

    Comms *comms = this->m_comms;
    comms->m_unk_24 = this->m_unk_8;
    comms->m_unk_25 = static_cast<unsigned char>(this->m_comms->GetConnectedDevicesNo() + 1);
    comms->m_unk_26 = this->m_unk_18;
    comms->m_unk_2A = this->m_unk_C;
}

void MpManager::MP_StartClientBT()
{
    this->m_comms->StartClient_BT();

    Comms *comms = this->m_comms;
    comms->m_unk_24 = this->m_unk_8;
    comms->m_unk_25 = static_cast<unsigned char>(this->m_comms->GetConnectedDevicesNo() + 1);
    comms->m_unk_26 = this->m_unk_18;
    comms->m_unk_2A = this->m_unk_C;
}

void MpManager::MP_SetRenderDelay(int deviceId, unsigned int roundTripTime)
{
    int playerIndex = this->m_comms->m_unk_3C
        ? MP_GetPlayerIndexForDevice(deviceId)
        : this->m_unk_4;

    MpPlayer *player = this->m_unk_4510[playerIndex];
    int delay = static_cast<int>(((roundTripTime + 100) >> 1) + 75);
    player->m_unk_4C = delay;
    if (player->m_unk_4C > 310)
        player->m_unk_4C = 310;

    this->m_comms->CommsLog(1, "Render delay for player %d is %d\n", playerIndex,
        this->m_unk_4510[playerIndex]->m_unk_4C);
}

void MpManager::MP_BeginCommunication()
{
    if (this->m_comms) {
        delete this->m_comms;
        this->m_comms = NULL;
    }

    this->m_comms = new Comms();
    this->m_comms->ResetQueue();

    if (this->m_unk_0 == 1) {
        this->m_comms->GetLocalDeviceName();
        return;
    }

    if (!*g_005146ac) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
            "../../src/MultiplayerManager/MpProfile.h");
    }
    this->m_comms->SetLocalDeviceName((*g_005146ac)->pad_0);
}

void MpManager::MP_StartClient(bool local)
{
    MP_BeginCommunication();
    this->m_comms->StartClient_WiFi(local);

    Comms *comms = this->m_comms;
    comms->m_unk_24 = this->m_unk_8;
    comms->m_unk_25 = static_cast<unsigned char>(this->m_comms->GetConnectedDevicesNo() + 1);
    comms->m_unk_26 = this->m_unk_18;
    comms->m_unk_2A = this->m_unk_C;
}

void MpManager::MP_StartServer(bool local)
{
    MP_BeginCommunication();
    this->m_comms->StartServer_WiFi(local);

    Comms *comms = this->m_comms;
    comms->m_unk_24 = this->m_unk_8;
    comms->m_unk_25 = static_cast<unsigned char>(this->m_comms->GetConnectedDevicesNo() + 1);
    comms->m_unk_26 = this->m_unk_18;
    comms->m_unk_2A = this->m_unk_C;
}

void MpManager::MP_ServerAddRespawnMessage(CGameObject *gameObject, int value)
{
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
    }

    MpPlayer *mpPlayer = MpManager::Singleton->GetMpPlayer(gameObject);
    if (!mpPlayer) {
        printf("assert %s failed(%d) %s\n", "mpPlayer", 0xdae,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.cpp");
    }

    int respawnTime = S_GetTime() - this->m_unk_4C;
    MpPlayer *player = this->m_unk_4510[mpPlayer->m_unk_C];
    player->pad_74 = respawnTime;
    player->m_gameObject->Enable(true);

    RemotePlayerComponent *remote = static_cast<RemotePlayerComponent *>(mpPlayer->GetRemotePlayerComponent());
    if (remote) {
        remote->m_unk_30 = value;
        remote->Respawn();
    }

    this->m_unk_3504->addByte(0x1c);
    this->m_unk_3504->addInt(respawnTime);
    this->m_unk_3504->addByte(static_cast<unsigned char>(mpPlayer->m_unk_C));
    this->m_unk_3504->addInt(value);
}

void MpManager::MP_ServerSendPlayerQuit(int playerId)
{
    this->m_unk_3504->addByte(0x0a);
    this->m_unk_3504->addByte(static_cast<unsigned char>(playerId));

    if (this->m_unk_4 == playerId)
        return;

    if (!FlashManager::GetInstance()->GetHud())
        return;

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
    }
    if (!MpManager::Singleton->MP_CheckEndGame()) {
        Menus::HudState *hud = static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud());
        hud->AddNotification(playerId, 2);
    }
}

void MpManager::UpdateConnectivity()
{
    ComputeConnectivityState();
    HandleConnectivityState();
}

bool MpManager::MP_ClientSync()
{
    MP_HandleIncomingMessages();
    if (this->m_unk_51C)
        return this->m_unk_51C == 2;

    MP_SendPlayerState(this->m_unk_4);
    this->m_unk_51C = 1;
    return false;
}
