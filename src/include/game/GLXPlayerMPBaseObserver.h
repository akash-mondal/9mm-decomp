#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/_FRIEND_LIST.h"

// size about 0x14C (never allocated alone)
struct GLXPlayerMPBaseObserver {
    virtual void OnMPNetworkError(int) = 0; // slot +0x00
    virtual void OnMPFunctionError(char *, int) = 0; // slot +0x04
    virtual void OnMPEstablishConnectionSuccess() = 0; // slot +0x08
    virtual void OnMPDisconnectSuccess() = 0; // slot +0x0C
    virtual void OnMPLoginSuccess(DataPacket *) = 0; // slot +0x10
    virtual void OnMPCreateSessionSuccess(DataPacket *) = 0; // slot +0x14
    virtual void OnMPListSessionSuccess(DataPacket *, LobbyVersion) = 0; // slot +0x18
    virtual void OnMPJoinSessionSuccess(DataPacket *) = 0; // slot +0x1C
    virtual void OnMPLeaveSessionSuccess() = 0; // slot +0x20
    virtual void OnMPKickOutPlayerSuccess() = 0; // slot +0x24
    virtual void OnMPStartGameSuccess(DataPacket *) = 0; // slot +0x28
    HEADER_INLINE virtual void OnMPFinishGameSuccess(); // slot +0x2C 0x131956
    HEADER_INLINE virtual void OnMPuPnPTestSuccess(); // slot +0x30 0x13195c
    HEADER_INLINE virtual void OnMPLeaveGameSuccess(); // slot +0x34 0x131962
    virtual void OnMPSetParamSuccess(int) = 0; // slot +0x38
    virtual void OnMPProcessPushMessages(DataPacket *, int) = 0; // slot +0x3C
    virtual void OnMPRejoinLobbySuccess(DataPacket *, bool) = 0; // slot +0x40
    virtual void OnMPGetLobbyInfo(DataPacket *) = 0; // slot +0x44
    HEADER_INLINE virtual void OnMPStartGameFailed(int); // slot +0x48 0x131968
    HEADER_INLINE virtual void OnMPGetLobbyForName(DataPacket *); // slot +0x4C 0x13196e
    HEADER_INLINE virtual void OnMPGetLobbyForFriend(DataPacket *); // slot +0x50 0x131974
    virtual void OnMPAutoMatchRequeset(int) = 0; // slot +0x54
    virtual void OnMPAutoMatchRequesetCancel() = 0; // slot +0x58
    virtual void OnMPGetPlayerCounterSuccess(DataPacket *) = 0; // slot +0x5C
    virtual void OnMPJoinPreDefinedRoomSessionSuccess(DataPacket *) = 0; // slot +0x60
    virtual void OnMPJoinRandedGameSessionSuccess(DataPacket *) = 0; // slot +0x64
    virtual void OnMPCreateTeamSessionSuccess(DataPacket *) = 0; // slot +0x68
    virtual void OnMPJoinTeamSessionSuccess(DataPacket *) = 0; // slot +0x6C
    virtual void OnMPLeaveTeamSessionSuccess(DataPacket *) = 0; // slot +0x70
    virtual void OnMPStartGameAsTeamSessionSuccess() = 0; // slot +0x74
    virtual void OnMPStartGameAsSingleSessionSuccess() = 0; // slot +0x78
    virtual void OnMPPushUserJoinSessionSuccess(DataPacket *) = 0; // slot +0x7C
    virtual void OnMPPushLeaveTeamSessionSuccess(DataPacket *) = 0; // slot +0x80
    virtual void OnMPPushDropTeamSessionSuccess(DataPacket *) = 0; // slot +0x84
    virtual void OnMPPushTeamGameRoomSessionSuccess(DataPacket *) = 0; // slot +0x88

    bool m_unk_4; // +0x4
    int m_unk_8; // +0x8
    LobbyState m_onlineState; // +0xC
    LobbyState m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    GLXPlayerMPLobby *m_glxPlayerMPLobby; // +0x28
    _FRIEND_LIST m__FRIEND_LIST; // +0x2C
    int m_unk_44; // +0x44
    char m_unk_48; // +0x48
    char pad_49[99]; // +0x49
    char m_unk_AC; // +0xAC
    char pad_AD[15]; // +0xAD
    char m_unk_BC; // +0xBC
    char pad_BD[31]; // +0xBD
    char m_unk_DC; // +0xDC
    char pad_DD[99]; // +0xDD
    long m_unk_140; // +0x140
    int m_unk_144; // +0x144
    int m_unk_148; // +0x148
};
SIZE_IS(GLXPlayerMPBaseObserver, 0x14C); // estimated
AT(GLXPlayerMPBaseObserver, m_unk_4, 0x4);
AT(GLXPlayerMPBaseObserver, m_glxPlayerMPLobby, 0x28);
AT(GLXPlayerMPBaseObserver, m_unk_148, 0x148);
