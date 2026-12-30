#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/Connection.h"

// size 0x2058
struct ConnectionLobby : Connection {
    virtual ~ConnectionLobby(); // slot +0x00 0x2154a6
    virtual void sendData(); // slot +0x08 0x21534e
    virtual int receiveDataLen(); // slot +0x0C 0x214ff8
    virtual void sendEstablishConnectionPackage(); // slot +0x10 0x214f3c
    virtual void sendFinishConnectionPackage(); // slot +0x14 0x214ea8

    ConnectionLobby(char *, int); // 0x2154d0
    bool keepConnectionAlive(); // 0x213a7e
    void saveRetryData(DataPacket *); // 0x213b02
    void sendLeaveTeamPackage(); // 0x213b9c
    void sendJoinTeamPackage(char *, char *, int); // 0x213c10
    void sendCreateTeamPackage(short, char *, int, char *, int, int); // 0x213cd2
    void sendGetPlayerCounter(); // 0x213db4
    void sendKickOutPackage(char *); // 0x213e28
    void sendCancelAutoMatchPackage(); // 0x213ec8
    void sendAutoMatchPackage(char *, int, char *, int, int, int, unsigned short); // 0x213f3c
    void sendRankedGamePackage(char *, int, char *, int, unsigned short); // 0x214052
    void sendGetLobbyForFriend(int, unsigned char, unsigned char, char *, int, CLobbyParameterAndQuery *, unsigned char, LobbyVersion); // 0x21411e
    void sendGetLobbyForName(char *, LobbyVersion); // 0x2142b8
    void sendGetLobbyInfo(int, bool); // 0x2143a2
    void sendSetUserParameter(char *, short); // 0x214448
    void sendSetGameParameter(char *, short, CLobbyParameterAndQuery *); // 0x2144e4
    void sendRejoinLobbyPackage(int); // 0x2145c4
    void sendSetPlayerStatusPackage(unsigned char); // 0x21464c
    void sendLunchLobbyGamePackage(); // 0x2146da
    void sendLeaveLobbyPackage(); // 0x21474e
    void sendGetLobbyListPackage(int, int, int, unsigned char, CLobbyParameterAndQuery *, unsigned char, LobbyVersion); // 0x2147c2
    void sendJoinPredefinedLobbyPackage(char *, int, char *, int, int, CLobbyParameterAndQuery *, CLobbyParameterAndQuery *); // 0x214910
    void sendJoinLobbyPackage(int, unsigned char, char *, int); // 0x214a64
    void sendCreateLobbyPackage(int, char *, unsigned char, unsigned char, int, char *, int, char *, int, CLobbyParameterAndQuery *, int); // 0x214b2c
    void sendLobbyLoginPackageWithGameCenter(long, char *, short, unsigned char, unsigned char, char *, char *, int); // 0x214c92
    void sendLobbyLoginPackage(long, char *, short, unsigned char, int); // 0x214dd2
    void sendCreateLobbyPackageWithGameCenter(int, char *, unsigned char, unsigned char, int, char *, int, char *, int, CLobbyParameterAndQuery *, std::list<std::string>, int); // 0x21550e

    int m_unk_2050; // +0x2050
    char pad_2054[4]; // +0x2054
};
SIZE_IS(ConnectionLobby, 0x2058);
AT(ConnectionLobby, m_unk_2050, 0x2050);
