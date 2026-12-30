#pragma once
#include "std.h"
#include "fwd.h"
#include "game/SourceRoot.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MpPlayer.h"

// size 0x1A
struct MpPlayerInfo {
    unsigned char m_unk_0; // +0x0
    unsigned char m_name[20]; // +0x1
    unsigned char m_unk_15; // +0x15
    unsigned char m_unk_16; // +0x16
    unsigned char m_unk_17; // +0x17
    char m_unk_18; // +0x18
    unsigned char m_unk_19; // +0x19
};

// size 0x4544
struct MpManager {
    MpManager(); // 0x2fa24
    bool IsServer(); // 0x2e4ea
    Comms *GetComms(); // 0x2e4fc
    bool IsMultiplayerGame() const; // 0x2e50a
    bool IsTeamGame() const; // 0x2e520
    bool IsBluetooth() const; // 0x2e532
    bool IsWiFi() const; // 0x2e544
    bool IsOnline() const; // 0x2e556
    int MP_GetPlayerLevel(int) const; // 0x2e568
    bool MP_MatchStarted(); // 0x2e586
    const char *MP_GetOutroMusic() const; // 0x2e5a4
    void MP_ResumeMusic(); // 0x2e5ba
    void MP_AddStartMatchMessage(bool); // 0x2e5ca
    void MP_AddChangeWeaponMessage(int); // 0x2e60e
    void MP_AddReloadWeaponMessage(int); // 0x2e652
    void MP_AddEnablePlayer(int); // 0x2e696
    void InitPostEffect(); // 0x2e6da
    void MP_UpdatePlayerVisibility(); // 0x2e70c
    unsigned char *MP_GetPlayerDetailsForPlayerId(int); // 0x2e752
    bool MP_IsPlayerAssigned(int); // 0x2e7d8
    int *MP_GetPlayerNameForDevice(int); // 0x2e7fc
    unsigned char MP_GetPlayerIndexForDevice(int); // 0x2e85a
    void MP_ClientSendHelpTauntMessage(int, int, int); // 0x2e8bc
    void MP_AddActivateArmorMessage(int, int); // 0x2e9e2
    void MP_AddActivatePerkMessage(int, int); // 0x2eb04
    void MP_SendReqClock(int, int); // 0x2ec26
    int MP_QuitMultiplayerGame(); // 0x2ed32
    void MP_AddSwapWeaponMessage(int, int); // 0x2edfc
    void MP_ServerSyncReplicatedObjects(int); // 0x2ee6e
    void MP_AddStartJumpMessage(const glitch::core::vector2df &, int); // 0x2f0e6
    void MP_ServerAddBulletEffectMessage(int, const glitch::core::vector3df &); // 0x2f15c
    void MP_AddCreateObjectMessage(int, int, int, glitch::core::vector3df); // 0x2f1e6
    MpPlayer *GetMpPlayer(CGameObject *); // 0x2f35c
    bool MP_AddPickUpItemMessage(int, int); // 0x2f3b0
    void MP_AddToPositionsMessage(int); // 0x2f45e
    void MP_SendClock(int, int); // 0x2f624
    void MP_ServerSendNewPlayerMessage(int); // 0x2f746
    void MP_InitPositionsMessage(); // 0x2f8fc
    void MP_InitCommandsMessage(); // 0x2f990
    void AddNewConnectionMsg(const char *, int); // 0x2fb66
    void MP_ServerSendGameState(int); // 0x2fbbe
    bool IsLocal(); // 0x2fdf6
    void MP_EndCommunication(); // 0x2fe12
    void MP_UpdateHealthRegeneration(); // 0x2fe56
    void MP_ClientAddRequestRespawnMessage(); // 0x2ff6a
    int *MP_GetPlayerNameForIndex(int); // 0x30092
    void MP_AddPlayerDetails(char *, int, int, int, int); // 0x300f0
    void MP_SendCommandsMessage(); // 0x301e2
    void MP_GetLevelCap(int, int &, int &); // 0x30344
    bool MP_CheckLevelUp(int, int) const; // 0x30396
    void MP_ClientSendPositionsMessage(); // 0x303d8
    static bool insertSorted(std::vector<PlayerPosition> &, PlayerPosition, int); // 0x3065a
    void MP_ServerSendPings(int); // 0x3071a
    void MP_ResetGameDetails(); // 0x3089e
    glitch::core::vector3df MP_GetVelocity(int, unsigned int); // 0x30b06
    void MP_GetClosestEnemyAndFriendDistTo(int, const glitch::core::vector3df &, float &, float &); // 0x30c5a
    void MP_GetNumberOfPlayersPerTeam(int &, int &); // 0x30dc8
    bool MP_CheckEndGame(); // 0x30e2e
    int MP_GetPlayerDefaultTeam(int); // 0x30f54
    void MP_ModifyPlayerDetailsWithDevice(char *, int); // 0x30fe0
    void ComputeConnectivityState(); // 0x3120c
    void MP_ServerSendPositionsMessage(); // 0x31364
    void MP_Update321GoTimer(int); // 0x314a2
    void MP_StopMusic(); // 0x3182e
    void MP_PlayMusic(int); // 0x318b0
    void MP_UpdateMusic(int); // 0x31a2a
    void PlayStartMatchSound(); // 0x31bec
    void MP_UpdateAloneStatus(); // 0x31d0c
    void MP_ServerAddDestroyArmorMessage(int); // 0x31e44
    void MP_StartServerBT(); // 0x31ed8
    void MP_StartClientBT(); // 0x31f28
    void MP_SetRenderDelay(int, unsigned int); // 0x31f78
    void MP_ServerSendStartGame(int); // 0x32044
    void MP_ServerSendPlayerInfo(int, bool); // 0x321c4
    void MP_ServerSendGameInfo(int); // 0x323b2
    void MP_SendPlayerState(int); // 0x32582
    bool SyncProgress(); // 0x3274e
    void MP_BeginCommunication(); // 0x3316e
    void MP_StartClient(bool); // 0x33248
    void MP_StartServer(bool); // 0x332a6
    void MP_UpdatePlayerStatistics(); // 0x33304
    void MP_UpdatePlayerActiveSkill(); // 0x33f3a
    void MP_ServerAddChangeTeam(int, int); // 0x341fa
    void MP_ServerAddRespawnMessage(CGameObject *, int); // 0x3439c
    void MP_ServerAddDeadMessage(CGameObject *, CGameObject *, int, int, int); // 0x344c4
    void MP_ChangePlayerTeam(int); // 0x346d4
    void MP_AddLaunchBulletMessage(const glitch::core::vector3df &, const glitch::core::vector3df &, bool, int, void *); // 0x34862
    void MP_ServerAddDamageMessage(CGameObject *, CDamage); // 0x349ec
    glitch::core::vector3df GetNextRenderPosition(int); // 0x34b68
    void MP_ServerSendPlayerQuit(int); // 0x3507c
    void MP_RemoveGamePlayer(int); // 0x35134
    void MP_RemovePlayer(int); // 0x3532a
    void HandleConnectivityState(); // 0x354f2
    void UpdateConnectivity(); // 0x35960
    void MP_ServerSyncPlayers(); // 0x35980
    void MP_HandleIncomingMessages(); // 0x35c1c
    bool MP_ClientSync(); // 0x384a8

    static unsigned char POSITION_SYNC_INTERVAL[80]; // 0x4753b0
    static MpManager *Singleton; // 0x51669c
    static MpManager *GetInstance()
    {
        if (!Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 110, SOURCE_ROOT "../../src/MultiplayerManager/MpManager.h");
        return Singleton;
    }

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
    int m_unk_30; // +0x30
    bool m_unk_34; // +0x34
    bool m_unk_35; // +0x35
    bool m_unk_36; // +0x36
    int m_unk_38; // +0x38
    int m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    int m_unk_54; // +0x54
    int m_unk_58; // +0x58
    int m_unk_5C; // +0x5C
    int m_unk_60; // +0x60
    int m_unk_64; // +0x64
    int m_unk_68; // +0x68
    char pad_6C[812]; // +0x6C
    union {
        struct {
            unsigned char m_unk_398; // +0x398
            unsigned char m_unk_399[4]; // +0x399
            unsigned char m_unk_39D[4]; // +0x39D
            unsigned char m_unk_3A1[4]; // +0x3A1
            unsigned char m_unk_3A5[4]; // +0x3A5
            unsigned char m_unk_3A9[4]; // +0x3A9
            unsigned char m_unk_3AD; // +0x3AD
            unsigned char m_unk_3AE; // +0x3AE
            unsigned char m_unk_3AF; // +0x3AF
            char m_unk_3B0; // +0x3B0
            unsigned char m_unk_3B1; // +0x3B1
            char pad_3B2[286]; // +0x3B2
        };
        MpPlayerInfo m_playerInfos[12]; // +0x398, the same bytes per player
    };
    Comms *m_comms; // +0x4D0
    int m_unk_4D4; // +0x4D4
    bool m_unk_4D8; // +0x4D8
    bool m_unk_4D9; // +0x4D9
    bool m_unk_4DA; // +0x4DA
    bool m_unk_4DB; // +0x4DB
    int m_unk_4DC; // +0x4DC
    bool m_unk_4E0[30]; // +0x4E0
    bool m_unk_4FE[30]; // +0x4FE
    int m_unk_51C; // +0x51C
    int m_unk_520; // +0x520
    char pad_524[4]; // +0x524
    int m_unk_528[3000]; // +0x528
    int m_unk_3408[30]; // +0x3408
    int m_unk_3480[30]; // +0x3480
    bool m_unk_34F8; // +0x34F8
    int m_unk_34FC; // +0x34FC
    bool m_unk_3500; // +0x3500
    UDPPacket *m_unk_3504; // +0x3504
    unsigned char m_unk_3508; // +0x3508
    char pad_3509[2047]; // +0x3509
    int m_unk_3D08; // +0x3D08
    UDPPacket *m_unk_3D0C; // +0x3D0C
    unsigned char m_unk_3D10; // +0x3D10
    char pad_3D11[2047]; // +0x3D11
    std::vector<MpPlayer *> m_unk_4510; // +0x4510
    bool m_unk_451C; // +0x451C
    int m_unk_4520; // +0x4520
    int m_unk_4524; // +0x4524
    bool m_unk_4528; // +0x4528
    bool m_unk_4529; // +0x4529
    char pad_452A[14]; // +0x452A
    int m_unk_4538; // +0x4538
    int m_unk_453C; // +0x453C
    char pad_4540[4]; // +0x4540
};
SIZE_IS(MpManager, 0x4544);
AT(MpManager, m_unk_0, 0x0);
AT(MpManager, m_unk_3AE, 0x3AE);
AT(MpManager, m_unk_453C, 0x453C);
