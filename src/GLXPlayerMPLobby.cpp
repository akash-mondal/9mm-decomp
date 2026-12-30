// Lobby client of the online library: every request writes a line to the log, checks that the player is logged in and sends its package.
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "game/GLXPlayerMPLobby.h"
#include "game/CLobbyParameterAndQuery.h"
#include "game/ConnectionLobby.h"
#include "game/DataPacket.h"
#include "game/GLXPlayerMPBaseObserver.h"
#include "game/GLXPlayerPing.h"
#include "game/GLXPlayerSereverConfig.h"
#include "game/Thread.h"

#include <cctype>
#include <cstring>

extern "C" {
int XP_API_FILE_CLOSE(void *);
int XP_API_FILE_GET_LENGTH(void *);
void *XP_API_FILE_OPEN(const char *, const char *);
void XP_API_FILE_READ(void *, unsigned int, unsigned int, void *);
int XP_API_STRLEN(const char *);
char *XP_API_STRCPY(char *, const char *);
int XP_API_ATOI(const char *);
int XP_API_STRCMP(const char *, const char *);
void XP_API_MEMCPY(void *, const void *, unsigned int);
void XP_API_MEMSET(void *, int, unsigned int);
void XP_API_STRTRIM(char *);
int XP_API_PARSE_DATA(char *, char *, int, char);
void XP_DEBUG_OUT(const char *, ...);
int XP_API_GET_TIME();
}

namespace {

// values of m_unk_50, the result of the last request
enum { PENDING = -1, NOT_LOGGED_IN = 0x32, INVALID_MODE = 0x36, NO_TEAM = 0x62 };

}

HEADER_INLINE bool GLXPlayerMPLobby::mpIsInSession()
{
    return m_unk_60 >= 3;
}

HEADER_INLINE bool GLXPlayerMPLobby::mpIsInRoom()
{
    return m_unk_60 >= 3;
}

HEADER_INLINE bool GLXPlayerMPLobby::mpIsInGame()
{
    return m_unk_60 >= 5;
}

HEADER_INLINE bool GLXPlayerMPLobby::mpIsMaster()
{
    return m_unk_81;
}

void GLXPlayerMPLobby::mpSendCreateLobby(
    char *a1, unsigned char a2, unsigned char a3, int a4,
    char *a5, int a6, char *a7, int a8,
    CLobbyParameterAndQuery *a9, std::string versionString)
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendCreateLobby(){\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = 50;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(50);
        return;
    }

    m_unk_50 = -1;

    int version;
    if (versionString.empty()) {
        version = 1;
    } else if (!VerNumber2Int(version, versionString)) {
        m_unk_50 = 0x4081;
        m_glxPlayerMPBaseObserver->OnMPFunctionError(m_unk_4C, 0x4081);
        return;
    }

    XP_DEBUG_OUT("Game client version:%s, %d\n", versionString.c_str(), version);
    m_connectionLobby->sendCreateLobbyPackage(
        m_unk_48, a1, a2, a3, a4, a5, a6, a7, a8, a9, version);
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = 1;
    m_unk_84 = 5;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpSendCreateTeam(
    short a1, std::string versionString, char *a3, int a4, char *a5, int a6)
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendCreateTeam {\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = 0x32;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(0x32);
        return;
    }

    m_unk_50 = -1;

    int version = 0;
    if (versionString.empty()) {
        version = 1;
    } else if (!VerNumber2Int(version, versionString)) {
        m_unk_50 = 0x4081;
        m_glxPlayerMPBaseObserver->OnMPFunctionError(m_unk_4C, 0x4081);
        return;
    }

    XP_DEBUG_OUT("Game client version:%s, %d\n", versionString.c_str(), version);
    m_connectionLobby->sendCreateTeamPackage(a1, a3, a4, a5, a6, version);
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = false;
    m_unk_84 = 2;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpSendCreateLobbyWithGameCenter(
    char *a1, unsigned char a2, unsigned char a3, int a4, char *a5, int a6,
    char *a7, int a8, CLobbyParameterAndQuery *a9,
    std::list<std::string> &friendNames, std::string versionString)
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendCreateLobbyWithGameCenter(){\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = 0x32;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(0x32);
        return;
    }

    m_unk_50 = -1;

    int version = 0;
    if (versionString.empty()) {
        version = 1;
    } else if (!VerNumber2Int(version, versionString)) {
        m_unk_50 = 0x4081;
        m_glxPlayerMPBaseObserver->OnMPFunctionError(m_unk_4C, 0x4081);
        return;
    }

    XP_DEBUG_OUT("Game client version:%s, %d\n", versionString.c_str(), version);
    m_connectionLobby->sendCreateLobbyPackageWithGameCenter(
        m_unk_48, a1, a2, a3, a4, a5, a6, a7, a8, a9, friendNames, version);
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = true;
    m_unk_84 = 5;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpSendLobbyLogin(
    long a1, char *a2, int a3, unsigned char a4, std::string versionString)
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendLobbyLogin\n");
    m_unk_50 = -1;

    int version = 0;
    if (VerNumber2Int(version, versionString)) {
        XP_DEBUG_OUT("Game client version:%s, %d\n", versionString.c_str(), version);
        m_connectionLobby->sendLobbyLoginPackage(a1, a2, static_cast<short>(a3), a4, version);
        m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
        m_unk_80 = true;
        m_unk_84 = 1;
        XP_DEBUG_OUT("}\n");
    } else {
        m_unk_50 = 0x4081;
        m_glxPlayerMPBaseObserver->OnMPFunctionError(m_unk_4C, 0x4081);
    }
}

void GLXPlayerMPLobby::mpSendLobbyLoginWithGameCenter(
    long a1, char *a2, int a3, unsigned char a4, unsigned char a5,
    char *a6, char *a7, std::string versionString)
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendLobbyLoginWithGameCenter\n");
    m_unk_50 = -1;

    int version = 0;
    if (VerNumber2Int(version, versionString)) {
        XP_DEBUG_OUT("Game client version:%s, %d\n", versionString.c_str(), version);
        m_connectionLobby->sendLobbyLoginPackageWithGameCenter(a1, a2, static_cast<short>(a3), a4, a5, a6, a7, version);
        m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
        m_unk_80 = true;
        m_unk_84 = 1;
        XP_DEBUG_OUT("}\n");
    } else {
        setErrMsg();
        m_unk_50 = 0x4081;
        m_glxPlayerMPBaseObserver->OnMPFunctionError(m_unk_4C, 0x4081);
    }
}

// Makes 10203 of "1.2.3" and adds the letter of "1.2.3b" to it.
bool GLXPlayerMPLobby::VerNumber2Int(int &result, std::string version)
{
    const char *text = version.c_str();
    const int length = strlen(text);
    if (length < 5 || length > 9)
        return false;

    int pos = 0;
    int value = 0;
    for (int part = 0; pos < length && part < 2; ++part) {
        if (!isdigit(text[pos]))
            return false;

        if (text[pos + 1] == '.') {
            value = value * 100 + text[pos] - '0';
            pos += 2;
        } else {
            if (!isdigit(text[pos + 1]) || text[pos + 2] != '.')
                return false;
            value = value * 100 + (text[pos] - '0') * 10 + text[pos + 1] - '0';
            pos += 3;
        }
    }

    if (length == pos || !isdigit(text[pos]))
        return false;

    if (text[pos + 1] == '\0') {
        value = value * 100 + text[pos] - '0';
        value *= 100;
    } else if (isdigit(text[pos + 1])) {
        value = value * 100 + (text[pos] - '0') * 10 + text[pos + 1] - '0';
        if (text[pos + 2] == '\0') {
            value *= 100;
        } else {
            if (!isalpha(text[pos + 2]) || text[pos + 3] != '\0')
                return false;
            value = value * 100 + text[pos + 2] - 'a' + 1;
        }
    } else {
        if (!isalpha(text[pos + 1]) || text[pos + 2] != '\0')
            return false;
        value = value * 100 + text[pos] - '0';
        value = value * 100 + text[pos + 1] - 'a' + 1;
    }

    result = value;
    return true;
}

// the ends that all answers of the server share
#define NETWORK_ERROR(message) \
    { \
        XP_DEBUG_OUT(message); \
        if (m_dataPacket) { \
            delete m_dataPacket; \
            m_dataPacket = 0; \
        } \
        m_dataPacket = 0; \
        m_unk_50 = 0x28; \
        m_glxPlayerMPBaseObserver->OnMPNetworkError(0x28); \
        return false; \
    }
#define FUNCTION_ERROR() \
    { \
        setErrMsg(); \
        m_unk_50 = error; \
        m_glxPlayerMPBaseObserver->OnMPFunctionError(m_unk_4C, error); \
    }

bool GLXPlayerMPLobby::mpProcessIncomingMessages()
{
    if (m_unk_60 >= 2 && m_connectionLobby->keepConnectionAlive())
        m_unk_8C = XP_API_GET_TIME();

    if (m_dataPacket) {
        delete m_dataPacket;
        m_dataPacket = 0;
    }

    m_dataPacket = m_connectionLobby->getNextIncomingPacket();
    if (!m_dataPacket)
        return false;

    unsigned char headerByte;
    unsigned char headerByte2;
    m_dataPacket->getByte(headerByte);
    m_dataPacket->getByte(headerByte2);

    unsigned int type = m_dataPacket->GetMessageType();
    XP_DEBUG_OUT("get respone Msg type: %d\n", type);

    switch (type) {
    case 2:
        m_unk_60 = 1;
        m_unk_50 = 0;
        m_unk_80 = 0;
        m_glxPlayerMPBaseObserver->OnMPEstablishConnectionSuccess();
        if (m_thread)
            return true;
        {
            char parsedName[50];
            char name[50];
            std::memset(parsedName, 0, sizeof(parsedName));
            std::memset(name, 0, sizeof(name));
            XP_API_PARSE_DATA(m_unk_7C, parsedName, 2, 0x2f);
            XP_API_PARSE_DATA(parsedName, name, 0, 0x3a);
            m_thread = new GLXPlayerPing(name, 0);
            m_thread->Start();
        }
        return true;

    case 4:
        if (m_unk_84 != 0x10)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        mpDisconnect();
        if (m_dataPacket) {
            delete m_dataPacket;
            m_dataPacket = 0;
        }
        m_dataPacket = 0;
        m_unk_50 = 0;
        m_glxPlayerMPBaseObserver->OnMPDisconnectSuccess();
        break;

    case 10: {
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("Msg error 2\n");
        break;
    }

    case 6: {
        if (m_unk_84 != 1)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        m_unk_60 = 2;
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("Msg error 2\n");
        if (error == 0) {
            m_unk_50 = 0;
            m_glxPlayerMPBaseObserver->OnMPLoginSuccess(m_dataPacket);
        } else {
            FUNCTION_ERROR();
        }
        break;
    }

    case 0xc: {
        if (m_unk_84 != 5)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        m_unk_60 = 3;
        m_unk_81 = 1;
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("Msg error 2\n");
        if (error == 0) {
            m_unk_50 = 0;
            m_glxPlayerMPBaseObserver->OnMPCreateSessionSuccess(m_dataPacket);
        } else {
            FUNCTION_ERROR();
        }
        break;
    }

    case 0x14: {
        if (m_unk_84 != 3)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("Msg error 2\n");
        if (error == 0) {
            m_unk_60 = 2;
            m_unk_50 = 0;
            m_glxPlayerMPBaseObserver->OnMPLeaveSessionSuccess();
        } else {
            FUNCTION_ERROR();
        }
        return true;
    }

    case 0x15:
        m_glxPlayerMPBaseObserver->OnMPProcessPushMessages(m_dataPacket, 0x15);
        break;

    case 0xe:
    case 0x61:
    case 0x81: {
        if (m_unk_84 != 0xb && m_unk_84 != 0x13)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("Msg error 2\n");
        if (error == 0) {
            m_unk_50 = 0;
            if (type == 0x81)
                m_glxPlayerMPBaseObserver->OnMPListSessionSuccess(m_dataPacket, static_cast<LobbyVersion>(2));
            else if (type == 0x61)
                m_glxPlayerMPBaseObserver->OnMPListSessionSuccess(m_dataPacket, static_cast<LobbyVersion>(1));
            else
                m_glxPlayerMPBaseObserver->OnMPListSessionSuccess(m_dataPacket, static_cast<LobbyVersion>(0));
        } else {
            FUNCTION_ERROR();
        }
        break;
    }

    case 0x35:
    case 0x62:
    case 0x83: {
        if (m_unk_84 != 10 && m_unk_84 != 0x12)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("Msg error 2\n");
        if (error == 0) {
            m_unk_50 = 0;
            if (type == 0x83)
                m_glxPlayerMPBaseObserver->OnMPListSessionSuccess(m_dataPacket, static_cast<LobbyVersion>(2));
            else if (type == 0x62)
                m_glxPlayerMPBaseObserver->OnMPListSessionSuccess(m_dataPacket, static_cast<LobbyVersion>(1));
            else
                m_glxPlayerMPBaseObserver->OnMPListSessionSuccess(m_dataPacket, static_cast<LobbyVersion>(0));
        } else {
            FUNCTION_ERROR();
        }
        break;
    }

    case 0x37:
    case 100:
    case 0x85: {
        if (m_unk_84 != 0xc && m_unk_84 != 0x14)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("Msg error 2\n");
        if (error == 0) {
            m_unk_50 = 0;
            if (type == 0x85)
                m_glxPlayerMPBaseObserver->OnMPListSessionSuccess(m_dataPacket, static_cast<LobbyVersion>(2));
            else if (type == 100)
                m_glxPlayerMPBaseObserver->OnMPListSessionSuccess(m_dataPacket, static_cast<LobbyVersion>(1));
            else
                m_glxPlayerMPBaseObserver->OnMPListSessionSuccess(m_dataPacket, static_cast<LobbyVersion>(0));
        } else {
            FUNCTION_ERROR();
        }
        break;
    }

    case 0x10: {
        if (m_unk_84 != 0xe)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("Msg error 2\n");
        if (error == 0) {
            m_unk_50 = 0;
            m_unk_60 = 3;
            m_unk_81 = 0;
            m_glxPlayerMPBaseObserver->OnMPJoinSessionSuccess(m_dataPacket);
        } else {
            FUNCTION_ERROR();
        }
        break;
    }

    case 0x11:
        m_glxPlayerMPBaseObserver->OnMPProcessPushMessages(m_dataPacket, 0x11);
        break;

    case 0x12:
        m_glxPlayerMPBaseObserver->OnMPProcessPushMessages(m_dataPacket, 0x12);
        break;

    case 0x2b: {
        if (m_unk_84 != 9)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("Msg error\n");
        if (error == 0) {
            m_unk_50 = 0;
            m_unk_60 = 5;
            m_glxPlayerMPBaseObserver->OnMPStartGameSuccess(m_dataPacket);
        } else {
            FUNCTION_ERROR();
        }
        break;
    }

    case 0x2c:
        m_unk_60 = 5;
        m_glxPlayerMPBaseObserver->OnMPProcessPushMessages(m_dataPacket, 0x2c);
        break;

    case 0x32:
        m_unk_50 = 0;
        m_glxPlayerMPBaseObserver->OnMPProcessPushMessages(m_dataPacket, 0x32);
        break;

    case 0x2e: {
        if (m_unk_84 != 0xf)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("Msg error\n");
        if (error == 0) {
            m_unk_50 = 0;
            m_glxPlayerMPBaseObserver->OnMPRejoinLobbySuccess(m_dataPacket, false);
        } else {
            FUNCTION_ERROR();
        }
        break;
    }

    case 0x2f:
        m_glxPlayerMPBaseObserver->OnMPProcessPushMessages(m_dataPacket, 0x2f);
        break;

    case 0x28: {
        if (m_unk_84 != 4)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("Msg error 2\n");
        if (error == 0) {
            m_unk_50 = 0;
            m_glxPlayerMPBaseObserver->OnMPSetParamSuccess(0x28);
        } else {
            FUNCTION_ERROR();
        }
        break;
    }

    case 0x29:
        m_glxPlayerMPBaseObserver->OnMPProcessPushMessages(m_dataPacket, 0x29);
        break;

    case 0x22: {
        if (m_unk_84 != 8)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("Msg error 2\n");
        if (error == 0) {
            m_unk_50 = 0;
            m_glxPlayerMPBaseObserver->OnMPSetParamSuccess(0x22);
        } else {
            FUNCTION_ERROR();
        }
        break;
    }

    case 0x23:
        m_glxPlayerMPBaseObserver->OnMPProcessPushMessages(m_dataPacket, 0x23);
        break;

    case 0x25: {
        if (m_unk_84 != 7)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("Msg error 2\n");
        if (error == 0) {
            m_unk_50 = 0;
            m_glxPlayerMPBaseObserver->OnMPSetParamSuccess(0x25);
        } else {
            FUNCTION_ERROR();
        }
        break;
    }

    case 0x26:
        m_glxPlayerMPBaseObserver->OnMPProcessPushMessages(m_dataPacket, 0x26);
        break;

    case 0x17: {
        if (m_unk_84 != 0xd)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("Msg error 2\n");
        if (error == 0) {
            m_unk_50 = 0;
            m_glxPlayerMPBaseObserver->OnMPGetLobbyInfo(m_dataPacket);
        } else {
            FUNCTION_ERROR();
        }
        break;
    }

    case 0x39: {
        if (!m_unk_78)
            break;
        int error = 0;
        m_dataPacket->getInt(error);
        if (error == 0 || error == 0x4031) {
            m_unk_60 = 3;
            m_glxPlayerMPBaseObserver->OnMPAutoMatchRequeset(error);
        } else {
            FUNCTION_ERROR();
        }
        break;
    }

    case 0x4c:
        if (!m_unk_78)
            break;
        m_unk_50 = 0;
        m_glxPlayerMPBaseObserver->OnMPProcessPushMessages(m_dataPacket, 0x4c);
        break;

    case 0x4b: {
        if (m_unk_84 != 0x11)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("Msg error 2\n");
        if (error == 0) {
            m_unk_50 = 0;
            m_glxPlayerMPBaseObserver->OnMPAutoMatchRequesetCancel();
        } else {
            FUNCTION_ERROR();
        }
        break;
    }

    case 0x19: {
        if (m_unk_84 != 6)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("Msg error 2\n");
        if (error == 0) {
            m_unk_50 = 0;
            m_glxPlayerMPBaseObserver->OnMPKickOutPlayerSuccess();
        } else {
            FUNCTION_ERROR();
        }
        break;
    }

    case 0x20:
        m_glxPlayerMPBaseObserver->OnMPProcessPushMessages(m_dataPacket, 0x20);
        break;

    case 0x50:
        m_glxPlayerMPBaseObserver->OnMPProcessPushMessages(m_dataPacket, 0x50);
        break;

    case 0x66: {
        if (m_unk_84 != 2)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("Msg error 2\n");
        if (error == 0) {
            m_unk_50 = 0;
            m_glxPlayerMPBaseObserver->OnMPGetPlayerCounterSuccess(m_dataPacket);
        } else {
            FUNCTION_ERROR();
        }
        break;
    }

    case 0x68: {
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("Join Predefined Room Error 2\n");
        if (error == 0) {
            m_unk_50 = 0;
            m_glxPlayerMPBaseObserver->OnMPJoinPreDefinedRoomSessionSuccess(m_dataPacket);
        } else {
            FUNCTION_ERROR();
        }
        break;
    }

    case 0x6a: {
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("Join ranked game get error return\n");
        if (error == 0) {
            m_unk_50 = 0;
            m_glxPlayerMPBaseObserver->OnMPJoinRandedGameSessionSuccess(m_dataPacket);
        } else {
            FUNCTION_ERROR();
        }
        break;
    }

    case 0x6c:
        m_unk_84 = 0x15;
        m_glxPlayerMPBaseObserver->OnMPCreateTeamSessionSuccess(m_dataPacket);
        break;

    case 0x6e:
        m_unk_84 = 0x15;
        m_glxPlayerMPBaseObserver->OnMPJoinTeamSessionSuccess(m_dataPacket);
        break;

    case 0x73:
        m_glxPlayerMPBaseObserver->OnMPLeaveTeamSessionSuccess(m_dataPacket);
        break;

    case 0x6f:
        m_glxPlayerMPBaseObserver->OnMPPushUserJoinSessionSuccess(m_dataPacket);
        break;

    case 0x74:
        m_glxPlayerMPBaseObserver->OnMPPushLeaveTeamSessionSuccess(m_dataPacket);
        break;

    case 0x75:
        m_glxPlayerMPBaseObserver->OnMPPushDropTeamSessionSuccess(m_dataPacket);
        break;

    case 0x77: {
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("start game as team get error return\n");
        if (error == 0) {
            m_unk_84 = 0xe;
            m_unk_50 = 0;
            m_glxPlayerMPBaseObserver->OnMPStartGameAsTeamSessionSuccess();
        } else {
            FUNCTION_ERROR();
        }
        break;
    }

    case 0x79: {
        int error = 0;
        if (!m_dataPacket->getInt(error))
            NETWORK_ERROR("start game as single get error return\n");
        if (error == 0) {
            m_unk_50 = 0;
            m_glxPlayerMPBaseObserver->OnMPStartGameAsSingleSessionSuccess();
        } else {
            FUNCTION_ERROR();
        }
        break;
    }

    case 0x7a:
        m_unk_84 = 0xe;
        m_glxPlayerMPBaseObserver->OnMPPushTeamGameRoomSessionSuccess(m_dataPacket);
        break;

    default:
        XP_DEBUG_OUT("Received unknow message type.%d", type);
        break;
    }

    if (m_dataPacket) {
        delete m_dataPacket;
        m_dataPacket = 0;
    }
    m_dataPacket = 0;
    return false;
}

void GLXPlayerMPLobby::Update()
{
    if (!m_connectionLobby->isConnected()) {
        if (m_connectionLobby->m_ciPhoneSocket && m_unk_6C == 1) {
            if (!m_connectionLobby->connect()) {
                if (m_connectionLobby->m_unk_4 == 1)
                    return;
                m_unk_6C = 3;
                m_connectionLobby->m_unk_4 = 0;
            } else {
                m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
                m_unk_80 = true;
                m_unk_6C = 2;
                m_connectionLobby->m_unk_4 = 0;
                return;
            }
        }
    } else if (m_connectionLobby->receiveDataLen() >= 0) {
        if (m_thread)
            m_unk_88 = m_thread->m_unk_1C;
        else
            m_unk_88 = -1;

        if (m_unk_80 &&
            static_cast<unsigned int>(XP_API_GET_TIME() - m_connectionLobby->m_unk_2050) > 0x4650) {
            m_unk_80 = false;
            XP_DEBUG_OUT("Timeout expired! m_LobbyStatus = %d\n", m_unk_84);
            m_unk_50 = (m_unk_60 < 2) ? 0x29 : 0x4032;
            mpDisconnect();
            m_glxPlayerMPBaseObserver->OnMPFunctionError(
                const_cast<char *>("Timeout"), m_unk_50);
            m_unk_84 = 0x15;
            return;
        }

        if (mpProcessIncomingMessages()) {
            if (m_dataPacket) {
                delete m_dataPacket;
                m_dataPacket = 0;
            }
            m_dataPacket = 0;
        }
        return;
    }

    mpDisconnect();
    m_unk_50 = -2;
    m_glxPlayerMPBaseObserver->OnMPNetworkError(-2);
}

void GLXPlayerMPLobby::mpSendAutoMatchRequest(char *name, int nameLength, char *password, int passwordLength, int a5, int a6, unsigned short a7)
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendAutoMatchRequest(){\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = NOT_LOGGED_IN;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(NOT_LOGGED_IN);
        return;
    }

    m_unk_50 = PENDING;
    m_unk_78 = true;
    m_connectionLobby->sendAutoMatchPackage(name, nameLength, password, passwordLength, a5, a6, a7);
    m_unk_80 = false;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpSendCancelAutoMatchRequest()
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendCancelAutoMatchRequest(){\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = NOT_LOGGED_IN;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(NOT_LOGGED_IN);
        return;
    }

    m_unk_50 = PENDING;
    m_unk_78 = false;
    m_unk_60 = 2;
    m_connectionLobby->sendCancelAutoMatchPackage();
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = true;
    m_unk_84 = 17;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpSendJoinPredefinedLobby(
    char *a1, int a2, char *a3, int a4, int a5,
    std::map<int, std::string> &parameters)
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendJoinPredefinedLobby(){\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = 0x32;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(0x32);
        return;
    }

    CLobbyParameterAndQuery *parameterValues = new CLobbyParameterAndQuery();
    CLobbyParameterAndQuery *query = new CLobbyParameterAndQuery();
    for (std::map<int, std::string>::iterator it = parameters.begin();
         it != parameters.end(); ++it) {
        query->AddQueryCondition(it->first, static_cast<compareOptT>(2), const_cast<char *>(it->second.c_str()));
        parameterValues->SetParameterValue(it->first, const_cast<char *>(it->second.c_str()));
    }

    m_connectionLobby->sendJoinPredefinedLobbyPackage(
        a1, a2, a3, a4, a5, query, parameterValues);
    delete parameterValues;
    delete query;

    m_unk_50 = -1;
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = true;
    m_unk_84 = 0xe;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpSendSetUserParameter(char *data, int length)
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendSetUserParameter(){\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = NOT_LOGGED_IN;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(NOT_LOGGED_IN);
        return;
    }

    m_unk_50 = PENDING;
    m_connectionLobby->sendSetUserParameter(data, length);
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = true;
    m_unk_84 = 7;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpSendGetLobbyInfo(int lobby, bool full)
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendGetLobbyInfo(){\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = NOT_LOGGED_IN;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(NOT_LOGGED_IN);
        return;
    }

    m_unk_50 = PENDING;
    m_connectionLobby->sendGetLobbyInfo(lobby, full);
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = true;
    m_unk_84 = 13;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpSendGetLobbyForName(char *name, LobbyVersion version)
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendGetLobbyForName(){\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = NOT_LOGGED_IN;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(NOT_LOGGED_IN);
        return;
    }

    m_unk_50 = PENDING;
    m_connectionLobby->sendGetLobbyForName(name, version);
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = true;
    m_unk_84 = 10;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpSendJoinRankedGameRequest(char *name, int nameLength, char *password, int passwordLength, int mode)
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendJoinRankedGameRequest(){\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = NOT_LOGGED_IN;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(NOT_LOGGED_IN);
        return;
    }
    if (static_cast<unsigned int>(mode) > 3) {
        m_glxPlayerMPBaseObserver->OnMPFunctionError(const_cast<char *>("randed mode param only 0 - 4"), INVALID_MODE);
        return;
    }

    m_unk_50 = PENDING;
    m_unk_78 = false;
    m_connectionLobby->sendRankedGamePackage(name, nameLength, password, passwordLength, mode);
    m_unk_80 = false;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpSendKickOut(char *player)
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendKickOut(){\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = NOT_LOGGED_IN;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(NOT_LOGGED_IN);
        return;
    }

    m_unk_50 = PENDING;
    m_connectionLobby->sendKickOutPackage(player);
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = true;
    m_unk_84 = 6;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpSendGetLobbyForFriend(int first, unsigned char order, int friendCount, char *names, int length, CLobbyParameterAndQuery *query, unsigned char flag, LobbyVersion version)
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendGetLobbyForName(), FriendList{\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = NOT_LOGGED_IN;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(NOT_LOGGED_IN);
        return;
    }

    m_unk_50 = PENDING;
    m_connectionLobby->sendGetLobbyForFriend(first, order, friendCount, names, length, query, flag, version);
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = true;
    m_unk_84 = 12;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpSendGetPlayerCounter()
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendGetPlayerCounter {\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = NOT_LOGGED_IN;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(NOT_LOGGED_IN);
        return;
    }

    m_unk_50 = PENDING;
    m_connectionLobby->sendGetPlayerCounter();
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = true;
    m_unk_84 = 2;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpSendJoinTeam(char *team, char *password, int length)
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendJoinTeam {\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = NOT_LOGGED_IN;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(NOT_LOGGED_IN);
        return;
    }

    if (!team) {
        m_unk_50 = NO_TEAM;
        m_glxPlayerMPBaseObserver->OnMPFunctionError(const_cast<char *>("Join team name can't empty!"), NO_TEAM);
        return;
    }

    m_unk_50 = PENDING;
    m_connectionLobby->sendJoinTeamPackage(team, password, length);
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = false;
    m_unk_84 = 2;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpSendLeaveTeam()
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendLeaveTeam {\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = NOT_LOGGED_IN;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(NOT_LOGGED_IN);
        return;
    }

    m_unk_50 = PENDING;
    m_connectionLobby->sendLeaveTeamPackage();
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = false;
    m_unk_84 = 2;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpSendJoinLobby(int lobby, unsigned char flag, char *password, int length)
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendJoinLobby(){\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = NOT_LOGGED_IN;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(NOT_LOGGED_IN);
        return;
    }

    m_connectionLobby->sendJoinLobbyPackage(lobby, flag, password, length);
    m_unk_50 = PENDING;
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = true;
    m_unk_84 = 14;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpSendGetLobbyList(int first, int count, unsigned char order, CLobbyParameterAndQuery *query, unsigned char flag, LobbyVersion version)
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendGetLobbyList(){\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = NOT_LOGGED_IN;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(NOT_LOGGED_IN);
        return;
    }

    if (!order)
        order = 1;
    m_unk_50 = PENDING;
    m_connectionLobby->sendGetLobbyListPackage(m_unk_48, first, count < 0 ? 0 : count, order, query, flag, version);
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = true;
    m_unk_84 = 11;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpSendLaunchLobbyGame()
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendLaunchLobbyGame(){\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = NOT_LOGGED_IN;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(NOT_LOGGED_IN);
        return;
    }

    m_unk_50 = PENDING;
    m_connectionLobby->sendLunchLobbyGamePackage();
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = true;
    m_unk_84 = 9;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpSendSetPlayerStatus(unsigned char status)
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendSetPlayerStatus(){\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = NOT_LOGGED_IN;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(NOT_LOGGED_IN);
        return;
    }

    m_unk_50 = PENDING;
    m_connectionLobby->sendSetPlayerStatusPackage(status);
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = true;
    m_unk_84 = 4;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpSendRejoinLobby(int lobby)
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendRejoinLobby()\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = NOT_LOGGED_IN;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(NOT_LOGGED_IN);
        return;
    }

    m_unk_50 = PENDING;
    m_connectionLobby->sendRejoinLobbyPackage(lobby);
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = true;
    m_unk_84 = 15;
}

void GLXPlayerMPLobby::mpSendSetGameParameter(char *name, int length, CLobbyParameterAndQuery *parameters)
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendSetGameParameter(){\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = NOT_LOGGED_IN;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(NOT_LOGGED_IN);
        return;
    }

    m_unk_50 = PENDING;
    m_connectionLobby->sendSetGameParameter(name, length, parameters);
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = true;
    m_unk_84 = 8;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpSendDisconnect()
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendDisconnect(){\n");
    if (!m_connectionLobby)
        return;

    if (!m_connectionLobby->isConnected()) {
        mpDisconnect();
        m_unk_50 = 0;
        m_glxPlayerMPBaseObserver->OnMPDisconnectSuccess();
        return;
    }

    m_unk_50 = PENDING;
    m_connectionLobby->sendFinishConnectionPackage();
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = true;
    m_unk_84 = 0x10;
    XP_DEBUG_OUT("}\n");
}

GLXPlayerMPLobby::GLXPlayerMPLobby(GLXPlayerMPBaseObserver *observer, char *config)
    : GLXPlayerMPBase(observer)
{
    m_thread = 0;
    m_unk_7C = 0;
    if (config) {
        const int length = XP_API_STRLEN(config);
        m_unk_7C = new char[length + 1];
        m_unk_7C[length] = '\0';
        XP_API_STRCPY(m_unk_7C, config);
    }
    Init();
}

GLXPlayerMPLobby::~GLXPlayerMPLobby()
{
    if (m_unk_7C) {
        delete m_unk_7C;
        m_unk_7C = 0;
    }
    if (m_unk_58) {
        delete m_unk_58;
        m_unk_58 = 0;
    }
    if (m_connectionLobby) {
        mpDisconnect();
        if (m_connectionLobby) {
            delete m_connectionLobby;
            m_connectionLobby = 0;
        }
    }
}

void GLXPlayerMPLobby::Init()
{
    m_connectionLobby = 0;
    m_unk_63 = 0xff;
    m_unk_64 = 0xff;
    m_unk_60 = 0;
    m_unk_61 = 10;
    m_unk_62 = 0;
    m_unk_4C = 0;
    m_unk_84 = 0x15;
    m_unk_78 = 0;
    m_unk_80 = 0;
    m_unk_48 = GLXPlayerSereverConfig::GetGgi();
    LoadConfig();
    m_unk_88 = -1;
}

int GLXPlayerMPLobby::LoadConfig()
{
    int bufferSize;
    void *file = XP_API_FILE_OPEN("oconf.bar", "r");
    if (!file) {
        XP_DEBUG_OUT("[GLXPlayerMPBase] load config - %s not found \n", "oconf.bar");
        return 0;
    }

    int length = XP_API_FILE_GET_LENGTH(file);
    bufferSize = length + 1;

    char *data = new char[bufferSize];
    XP_API_MEMSET(data, 0, bufferSize);
    XP_API_FILE_READ(data, length, 1, file);

    int lineIndex = 1;
    char *line = new char[bufferSize];
    XP_API_MEMSET(line, 0, bufferSize);
    XP_API_PARSE_DATA(data, line, 0, '\n');
    int lineLength = XP_API_STRLEN(line);
    if (lineLength >= 1 && line[lineLength - 1] == '\r')
        line[lineLength - 1] = '\0';

    bool hasPort = false;
    while (lineLength > 0) {
        char key[32];
        char value[256];
        memset(key, 0, sizeof(key));
        memset(value, 0, sizeof(value));
        XP_API_PARSE_DATA(line, key, 0, ':');
        int valueOffset = XP_API_PARSE_DATA(line, value, 1, ':');
        XP_API_MEMSET(value, 0, sizeof(value));
        XP_API_MEMCPY(value, line + valueOffset, XP_API_STRLEN(line) - valueOffset);
        XP_API_STRTRIM(key);
        XP_API_STRTRIM(value);

        if (!XP_API_STRCMP(key, "GGI") && !m_unk_48)
            m_unk_48 = XP_API_ATOI(value);

        if (!XP_API_STRCMP(key, "XPlayMPURL")) {
            char address[128];
            char host[128];
            memset(address, 0, sizeof(address));
            memset(host, 0, sizeof(host));
            XP_API_MEMSET(address, 0, sizeof(address));
            XP_API_MEMSET(host, 0, sizeof(host));
            XP_API_PARSE_DATA(value, address, 2, '/');
            XP_API_PARSE_DATA(address, host, 0, ':');
            int addressLength = XP_API_STRLEN(address);
            int hostLength = XP_API_STRLEN(host);

            int hostSize = hostLength + 1;
            m_unk_58 = new char[hostSize];
            XP_API_MEMSET(m_unk_58, 0, hostSize);
            XP_API_MEMCPY(m_unk_58, host, hostLength);

            if (addressLength > hostSize) {
                int portSize = addressLength - hostLength;
                char *port = new char[portSize];
                XP_API_MEMSET(port, 0, portSize);
                XP_API_MEMCPY(port, address + hostLength + 1, portSize - 1);
                m_unk_5C = XP_API_ATOI(port);
                hasPort = true;
                if (port)
                    delete port;
            }
        }

        XP_API_MEMSET(line, 0, bufferSize);
        XP_API_PARSE_DATA(data, line, lineIndex, '\n');
        lineLength = XP_API_STRLEN(line);
        if (lineLength >= 1 && line[lineLength - 1] == '\r')
            line[lineLength - 1] = '\0';
        lineIndex++;
    }

    if (line)
        delete line;
    if (data)
        delete data;
    XP_API_FILE_CLOSE(file);

    if (!hasPort) {
        char *url = m_unk_7C;
        if (!url)
            return 1;
        char address[128];
        char host[128];
        memset(address, 0, sizeof(address));
        memset(host, 0, sizeof(host));
        XP_API_MEMSET(address, 0, sizeof(address));
        XP_API_MEMSET(host, 0, sizeof(host));
        XP_API_PARSE_DATA(url, address, 2, '/');
        XP_API_PARSE_DATA(address, host, 0, ':');
        int addressLength = XP_API_STRLEN(address);
        int hostLength = XP_API_STRLEN(host);

        int hostSize = hostLength + 1;
        m_unk_58 = new char[hostSize];
        XP_API_MEMSET(m_unk_58, 0, hostSize);
        XP_API_MEMCPY(m_unk_58, host, hostLength);

        if (addressLength <= hostSize)
            return 0;

        int portSize = addressLength - hostLength;
        char *port = new char[portSize];
        XP_API_MEMSET(port, 0, portSize);
        XP_API_MEMCPY(port, address + hostLength + 1, portSize - 1);
        m_unk_5C = XP_API_ATOI(port);
        if (port)
            delete port;
        return 1;
    }
    return 1;
}

void GLXPlayerMPLobby::mpSendEstablishConnection()
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendEstablishConnection(){\n");
    if (m_unk_60) {
        m_unk_50 = 0;
        m_glxPlayerMPBaseObserver->OnMPEstablishConnectionSuccess();
        return;
    }

    if (m_connectionLobby) {
        mpDisconnect();
        if (m_connectionLobby)
            delete m_connectionLobby;
        m_connectionLobby = 0;
    }

    m_unk_50 = PENDING;
    m_connectionLobby = new ConnectionLobby(m_unk_58, m_unk_5C);
    m_connectionLobby->setName(&m_unk_8);
    m_unk_6C = 1;
    XP_DEBUG_OUT("}\n");
}

void GLXPlayerMPLobby::mpDisconnect()
{
    m_unk_88 = -1;
    if (m_thread) {
        m_thread->Stop();
        if (m_thread) {
            delete m_thread;
            m_thread = 0;
        }
    }

    m_connectionLobby->disconnect();
    if (m_dataPacket) {
        delete m_dataPacket;
        m_dataPacket = 0;
    }
    m_unk_60 = 0;
}

void GLXPlayerMPLobby::mpSendCancelRankedGameRequest()
{
    mpSendLeaveLobby();
}

void GLXPlayerMPLobby::mpSendLeaveLobby()
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendLeaveLobby(){\n");
    if (m_unk_60 <= 1) {
        m_unk_50 = NOT_LOGGED_IN;
        m_glxPlayerMPBaseObserver->OnMPNetworkError(NOT_LOGGED_IN);
        return;
    }

    m_unk_50 = PENDING;
    m_connectionLobby->sendLeaveLobbyPackage();
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = true;
    m_unk_84 = 3;
    XP_DEBUG_OUT("}\n");
}
