#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/GLXPlayerMPBase.h"

// size 0x94
struct GLXPlayerMPLobby : GLXPlayerMPBase {
    virtual ~GLXPlayerMPLobby(); // slot +0x00 0x208f28
    virtual void Update(); // slot +0x08 0x209f7e
    virtual void mpSendEstablishConnection(); // slot +0x0C 0x2085f6
    virtual void mpSendDisconnect(); // slot +0x14 0x209072
    virtual void mpDisconnect(); // slot +0x18 0x208588
    HEADER_INLINE virtual bool mpIsInSession(); // slot +0x30 0x20bef0
    HEADER_INLINE virtual bool mpIsInRoom(); // slot +0x34 0x20bf02
    HEADER_INLINE virtual bool mpIsInGame(); // slot +0x38 0x20bf14
    HEADER_INLINE virtual bool mpIsMaster(); // slot +0x3C 0x20bf26
    virtual bool mpProcessIncomingMessages(); // slot +0x44 0x20a12a

    GLXPlayerMPLobby(GLXPlayerMPBaseObserver *, char *); // 0x208fcc
    void mpSendLeaveLobby(); // 0x2084e4
    void mpSendCancelRankedGameRequest(); // 0x20857e
    int LoadConfig(); // 0x2086d6
    void Init(); // 0x208e24
    void mpSendSetGameParameter(char *, int, CLobbyParameterAndQuery *); // 0x209126
    void mpSendRejoinLobby(int); // 0x2091e2
    void mpSendSetPlayerStatus(unsigned char); // 0x209276
    void mpSendLaunchLobbyGame(); // 0x20931c
    void mpSendGetLobbyList(int, int, unsigned char, CLobbyParameterAndQuery *, unsigned char, LobbyVersion); // 0x2093b6
    void mpSendJoinLobby(int, unsigned char, char *, int); // 0x2094ba
    void mpSendLeaveTeam(); // 0x209588
    void mpSendJoinTeam(char *, char *, int); // 0x209622
    void mpSendGetPlayerCounter(); // 0x20970e
    void mpSendGetLobbyForFriend(int, unsigned char, int, char *, int, CLobbyParameterAndQuery *, unsigned char, LobbyVersion); // 0x2097a8
    void mpSendKickOut(char *); // 0x2098ac
    void mpSendJoinRankedGameRequest(char *, int, char *, int, int); // 0x20994c
    void mpSendGetLobbyForName(char *, LobbyVersion); // 0x209a3c
    void mpSendGetLobbyInfo(int, bool); // 0x209aea
    void mpSendSetUserParameter(char *, int); // 0x209b9e
    void mpSendJoinPredefinedLobby(char *, int, char *, int, int, std::map<int, std::string> &); // 0x209c4e
    void mpSendCancelAutoMatchRequest(); // 0x209dfe
    void mpSendAutoMatchRequest(char *, int, char *, int, int, int, unsigned short); // 0x209ea0
    bool VerNumber2Int(int &, std::string); // 0x20b49a
    void mpSendLobbyLoginWithGameCenter(long, char *, int, unsigned char, unsigned char, char *, char *, std::string); // 0x20b6ba
    void mpSendLobbyLogin(long, char *, int, unsigned char, std::string); // 0x20b82c
    void mpSendCreateLobbyWithGameCenter(char *, unsigned char, unsigned char, int, char *, int, char *, int, CLobbyParameterAndQuery *, std::list<std::string> &, std::string); // 0x20b978
    void mpSendCreateTeam(short, std::string, char *, int, char *, int); // 0x20bb76
    void mpSendCreateLobby(char *, unsigned char, unsigned char, int, char *, int, char *, int, CLobbyParameterAndQuery *, std::string); // 0x20bd0c

    ConnectionLobby *m_connectionLobby; // +0x74
    bool m_unk_78; // +0x78
    char *m_unk_7C; // +0x7C
    bool m_unk_80; // +0x80
    bool m_unk_81; // +0x81
    int m_unk_84; // +0x84
    int m_unk_88; // +0x88
    int m_unk_8C; // +0x8C
    GLXPlayerPing *m_thread; // +0x90
};
SIZE_IS(GLXPlayerMPLobby, 0x94);
AT(GLXPlayerMPLobby, m_connectionLobby, 0x74);
AT(GLXPlayerMPLobby, m_unk_81, 0x81);
AT(GLXPlayerMPLobby, m_thread, 0x90);
