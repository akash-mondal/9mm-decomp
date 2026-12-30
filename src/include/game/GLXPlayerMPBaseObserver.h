#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// interface without data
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
};
