#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/GLXPlayerMPBaseObserver.h"
#include "game/_SPECTATOR_LIST.h"

struct CLobbyRoomEntry;

// size 0x238
struct CLobbySkin : GLXPlayerMPBaseObserver {
    virtual void OnMPNetworkError(int); // slot +0x00 0x12e950
    virtual void OnMPFunctionError(char *, int); // slot +0x04 0x12df30
    virtual void OnMPEstablishConnectionSuccess(); // slot +0x08 0x12e394
    virtual void OnMPDisconnectSuccess(); // slot +0x0C 0x12e908
    virtual void OnMPLoginSuccess(DataPacket *); // slot +0x10 0x12e1c2
    virtual void OnMPCreateSessionSuccess(DataPacket *); // slot +0x14 0x12e52c
    virtual void OnMPListSessionSuccess(DataPacket *, LobbyVersion); // slot +0x18 0x12f0ca
    virtual void OnMPJoinSessionSuccess(DataPacket *); // slot +0x1C 0x12fc9e
    virtual void OnMPLeaveSessionSuccess(); // slot +0x20 0x12e00c
    virtual void OnMPKickOutPlayerSuccess(); // slot +0x24 0x12f2c8
    virtual void OnMPStartGameSuccess(DataPacket *); // slot +0x28 0x12e19a
    virtual void OnMPSetParamSuccess(int); // slot +0x38 0x12df48
    virtual void OnMPProcessPushMessages(DataPacket *, int); // slot +0x3C 0x12fda2
    virtual void OnMPRejoinLobbySuccess(DataPacket *, bool); // slot +0x40 0x12f97e
    virtual void OnMPGetLobbyInfo(DataPacket *); // slot +0x44 0x12f828
    virtual void OnMPAutoMatchRequeset(int); // slot +0x54 0x12e15e
    virtual void OnMPAutoMatchRequesetCancel(); // slot +0x58 0x12e148
    virtual void OnMPGetPlayerCounterSuccess(DataPacket *); // slot +0x5C 0x12e048
    virtual void OnMPJoinPreDefinedRoomSessionSuccess(DataPacket *); // slot +0x60 0x12eaca
    virtual void OnMPJoinRandedGameSessionSuccess(DataPacket *); // slot +0x64 0x12fd1e
    virtual void OnMPCreateTeamSessionSuccess(DataPacket *); // slot +0x68 0x1311fa
    virtual void OnMPJoinTeamSessionSuccess(DataPacket *); // slot +0x6C 0x12e6c2
    virtual void OnMPLeaveTeamSessionSuccess(DataPacket *); // slot +0x70 0x12e6a4
    virtual void OnMPStartGameAsTeamSessionSuccess(); // slot +0x74 0x12d9d6
    virtual void OnMPStartGameAsSingleSessionSuccess(); // slot +0x78 0x12d9c6
    virtual void OnMPPushUserJoinSessionSuccess(DataPacket *); // slot +0x7C 0x12e120
    virtual void OnMPPushLeaveTeamSessionSuccess(DataPacket *); // slot +0x80 0x12eed2
    virtual void OnMPPushDropTeamSessionSuccess(DataPacket *); // slot +0x84 0x12f052
    virtual void OnMPPushTeamGameRoomSessionSuccess(DataPacket *); // slot +0x88 0x12e670
    virtual ~CLobbySkin(); // slot +0x8C 0x13098c
    virtual void IsHandleEventLgoinWithGameCenter(unsigned char); // slot +0x94 0x1314c0
    virtual void IsHandleEventCreatRoomWithGameCenter(CLobbyParameterAndQuery *, char *, char *, _GAME_CENTER_USER_INFO **, int); // slot +0x98 0x1315ae
    virtual void IsHandleEventFilterRoom_NameWithGameCenter(char *); // slot +0x9C 0x12d562
    virtual void IsHandleEventJoinRoomWithGameCenter(int, unsigned char, char *); // slot +0xA0 0x12d54a
    virtual void Update(); // slot +0xA4 0x12e0b8
    virtual void Disconnect(); // slot +0xA8 0x12d574
    virtual int IsLobbyError(); // slot +0xAC 0x12d5ba
    virtual void IsHandleEventConnect(); // slot +0xB0 0x12dea6
    virtual void IsHandleEventLgoin(unsigned char); // slot +0xB4 0x130efe
    virtual void IsHandleEventGetPlayerCounter(); // slot +0xB8 0x12de8c
    virtual void ClearAllRoomAndPlayer(bool); // slot +0xBC 0x12f3fa
    virtual void IsHandleEventCreatRoom(CLobbyParameterAndQuery *, char *, char *); // slot +0xC0 0x1317d8
    virtual void IsHandleEventJoinPredefineRoom(char *, char *, int, std::map<int, std::string>); // slot +0xC4 0x12dd86
    virtual void IsHandleEventSetPlayerParam(char *); // slot +0xC8 0x12dc38
    virtual void IsHandleEventSetGameParam(char *, CLobbyParameterAndQuery *); // slot +0xCC 0x12dbcc
    virtual void IsHandleEventSetReady(); // slot +0xD0 0x12db9a
    virtual void IsHandleEventLeaveRoom(); // slot +0xD4 0x12dd52
    virtual void IsHandleEventFilterRoom_Name(char *); // slot +0xD8 0x12db56
    virtual void IsHandleEventFilterRoom_Condition(); // slot +0xDC 0x12dae4
    virtual void IsHandleEventFilterRoom_Friend(unsigned char); // slot +0xE0 0x12da64
    virtual void IsHandleEventRoomInfo(int); // slot +0xE4 0x12ee94
    virtual void IsHandleEventJoinRoom(int, unsigned char, char *); // slot +0xE8 0x12dcde
    virtual void IsHandleEventRejoinRoom(int); // slot +0xEC 0x12e4dc
    virtual void IsHandleEventKickOut(char *); // slot +0xF0 0x12dc9e
    virtual void IshandleEventLaunch(); // slot +0xF4 0x12da2e
    virtual void IsHandleEventJoinRankedGame(char *, char *, RankedGameMode); // slot +0xF8 0x12ed1c
    virtual void IsHandleEventJoinRankedGameCancel(); // slot +0xFC 0x12e8be
    virtual void IsHandleEventAutoMatch(char *, char *, int, int, unsigned short); // slot +0x100 0x12ebec
    virtual void IsHandleEventAutoMatchCancel(); // slot +0x104 0x12da0a
    virtual void IsHandleDisconnect(); // slot +0x108 0x12da48
    virtual void IsHandleEventBack(bool); // slot +0x10C 0x12e418
    virtual const char *ShowErrorMSG(); // slot +0x110 0x12d368
    virtual void IsHandleEventCreateTeam(short, char *, int, char *, int); // slot +0x114 0x1313ba
    virtual void IsHandleEventJoinTeam(char *, char *, int); // slot +0x118 0x12d9e6
    virtual void IsHandleEventLeaveTeam(); // slot +0x11C 0x12e7da
    virtual void OnMPGameOver(); // slot +0x120 0x12e802
    HEADER_INLINE virtual void JoinUserOnGameLanuched(_PLAYER_INFO *); // slot +0x124 0x13197a

    CLobbySkin(_FRIEND_LIST &, char *, char *, int, int, std::string); // 0x130bca
    LobbyState GetOnlineState(); // 0x12d35c
    void SetOnlineState(LobbyState, LobbyState); // 0x12d52e
    void SetTeamList(DataPacket *, int); // 0x12d668
    void ClearCurrentRoom(bool); // 0x12d7c4
    void SetCurrentRoom(DataPacket *); // 0x12d8ba
    void SetPlayerList(DataPacket *, int); // 0x12f662

    std::string m_unk_14C; // +0x14C
    _ROOM_INFO **m_unk_150; // +0x150
    _ROOM_INFO *m__ROOM_INFO; // +0x154
    int m_unk_158; // +0x158
    char *m_unk_15C; // +0x15C
    char *m_unk_160; // +0x160
    CLobbyRoomEntry **m_unk_164; // +0x164
    CLobbyRoomEntry *m_unk_168; // +0x168
    int m_unk_16C; // +0x16C
    _PLAYER_INFO **m_unk_170; // +0x170
    int m_unk_174; // +0x174
    _SPECTATOR_LIST m__SPECTATOR_LIST; // +0x178
    int m_unk_190; // +0x190
    int m_unk_194; // +0x194
    unsigned char m_unk_198; // +0x198
    unsigned char m_unk_199; // +0x199
    CLobbyParameterAndQuery *m_lobbyParameterAndQuery; // +0x19C
    char pad_1A0[128]; // +0x1A0
    unsigned short m_unk_220; // +0x220
    unsigned short m_unk_222; // +0x222
    bool m_unk_224; // +0x224
    int m_unk_228; // +0x228
    int m_unk_22C; // +0x22C
    int m_unk_230; // +0x230
    bool m_unk_234; // +0x234
};
SIZE_IS(CLobbySkin, 0x238);
AT(CLobbySkin, m_unk_14C, 0x14C);
AT(CLobbySkin, m_unk_190, 0x190);
AT(CLobbySkin, m_unk_234, 0x234);
