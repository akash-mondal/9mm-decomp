#include "game/GLXPlayerMPLobby.h"
#include "game/GLXPlayerMPBaseObserver.h"
#include "game/ConnectionLobby.h"
#include "game/DataPacket.h"
#include "game/GLXPlayerPing.h"
#include "game/Thread.h"

#include <cstring>

extern "C" {
void XP_DEBUG_OUT(const char *, ...);
int XP_API_GET_TIME();
int XP_API_PARSE_DATA(char *, char *, int, char);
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

    GLXPlayerMPBaseObserver *observer = m_glxPlayerMPBaseObserver;
    int error = 0;
    bool networkError = false;
    bool functionError = false;

    switch (type) {
    case 2:
        m_unk_60 = 1;
        m_unk_50 = 0;
        m_unk_80 = 0;
        observer->OnMPEstablishConnectionSuccess();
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
        observer->OnMPDisconnectSuccess();
        break;

    case 6:
        if (m_unk_84 != 1)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        m_unk_60 = 2;
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("Msg error 2\n");
            networkError = true;
            break;
        }
        if (error) {
            functionError = true;
            break;
        }
        m_unk_50 = 0;
        observer->OnMPLoginSuccess(m_dataPacket);
        break;

    case 10:
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("Msg error 2\n");
            networkError = true;
        }
        break;

    case 0xc:
        if (m_unk_84 != 5)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        m_unk_60 = 3;
        m_unk_81 = 1;
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("Msg error 2\n");
            networkError = true;
            break;
        }
        if (error) {
            functionError = true;
            break;
        }
        m_unk_50 = 0;
        observer->OnMPCreateSessionSuccess(m_dataPacket);
        break;

    case 0xe:
    case 0x61:
    case 0x81:
        if (m_unk_84 != 0xb && m_unk_84 != 0x13)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("Msg error 2\n");
            networkError = true;
            break;
        }
        if (error) {
            functionError = true;
            break;
        }
        m_unk_50 = 0;
        if (type == 0x81)
            observer->OnMPListSessionSuccess(m_dataPacket, static_cast<LobbyVersion>(2));
        else if (type == 0x61)
            observer->OnMPListSessionSuccess(m_dataPacket, static_cast<LobbyVersion>(1));
        else
            observer->OnMPListSessionSuccess(m_dataPacket, static_cast<LobbyVersion>(0));
        break;

    case 0x10:
        if (m_unk_84 != 0xe)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("Msg error 2\n");
            networkError = true;
            break;
        }
        if (error) {
            functionError = true;
            break;
        }
        m_unk_50 = 0;
        m_unk_60 = 3;
        m_unk_81 = 0;
        observer->OnMPJoinSessionSuccess(m_dataPacket);
        break;

    case 0x11:
        observer->OnMPProcessPushMessages(m_dataPacket, 0x11);
        break;

    case 0x12:
        observer->OnMPProcessPushMessages(m_dataPacket, 0x12);
        break;

    case 0x14:
        if (m_unk_84 != 3)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("Msg error 2\n");
            networkError = true;
            break;
        }
        if (error) {
            setErrMsg();
            m_unk_50 = error;
            observer->OnMPFunctionError(m_unk_4C, error);
        } else {
            m_unk_60 = 2;
            m_unk_50 = 0;
            observer->OnMPLeaveSessionSuccess();
        }
        return true;

    case 0x15:
        observer->OnMPProcessPushMessages(m_dataPacket, 0x15);
        break;

    case 0x17:
        if (m_unk_84 != 0xd)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("Msg error 2\n");
            networkError = true;
            break;
        }
        if (error) {
            functionError = true;
            break;
        }
        m_unk_50 = 0;
        observer->OnMPGetLobbyInfo(m_dataPacket);
        break;

    case 0x19:
        if (m_unk_84 != 6)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("Msg error 2\n");
            networkError = true;
            break;
        }
        if (error) {
            functionError = true;
            break;
        }
        m_unk_50 = 0;
        observer->OnMPKickOutPlayerSuccess();
        break;

    case 0x20:
        observer->OnMPProcessPushMessages(m_dataPacket, 0x20);
        break;

    case 0x22:
        if (m_unk_84 != 8)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("Msg error 2\n");
            networkError = true;
            break;
        }
        if (error) {
            functionError = true;
            break;
        }
        m_unk_50 = 0;
        observer->OnMPSetParamSuccess(0x22);
        break;

    case 0x23:
        observer->OnMPProcessPushMessages(m_dataPacket, 0x23);
        break;

    case 0x25:
        if (m_unk_84 != 7)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("Msg error 2\n");
            networkError = true;
            break;
        }
        if (error) {
            functionError = true;
            break;
        }
        m_unk_50 = 0;
        observer->OnMPSetParamSuccess(0x25);
        break;

    case 0x26:
        observer->OnMPProcessPushMessages(m_dataPacket, 0x26);
        break;

    case 0x28:
        if (m_unk_84 != 4)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("Msg error 2\n");
            networkError = true;
            break;
        }
        if (error) {
            functionError = true;
            break;
        }
        m_unk_50 = 0;
        observer->OnMPSetParamSuccess(0x28);
        break;

    case 0x29:
        observer->OnMPProcessPushMessages(m_dataPacket, 0x29);
        break;

    case 0x2b:
        if (m_unk_84 != 9)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("Msg error\n");
            networkError = true;
            break;
        }
        if (error) {
            functionError = true;
            break;
        }
        m_unk_50 = 0;
        m_unk_60 = 5;
        observer->OnMPStartGameSuccess(m_dataPacket);
        break;

    case 0x2c:
        m_unk_60 = 5;
        m_unk_50 = 0;
        observer->OnMPProcessPushMessages(m_dataPacket, 0x2c);
        break;

    case 0x2e:
        if (m_unk_84 != 0xf)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("Msg error\n");
            networkError = true;
            break;
        }
        if (error) {
            functionError = true;
            break;
        }
        m_unk_50 = 0;
        observer->OnMPRejoinLobbySuccess(m_dataPacket, false);
        break;

    case 0x2f:
        observer->OnMPProcessPushMessages(m_dataPacket, 0x2f);
        break;

    case 0x32:
        m_unk_50 = 0;
        observer->OnMPProcessPushMessages(m_dataPacket, 0x32);
        break;

    case 0x35:
    case 0x62:
    case 0x83:
        if (m_unk_84 != 10 && m_unk_84 != 0x12)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("Msg error 2\n");
            networkError = true;
            break;
        }
        if (error) {
            functionError = true;
            break;
        }
        m_unk_50 = 0;
        if (type == 0x83)
            observer->OnMPListSessionSuccess(m_dataPacket, static_cast<LobbyVersion>(2));
        else if (type == 0x62)
            observer->OnMPListSessionSuccess(m_dataPacket, static_cast<LobbyVersion>(1));
        else
            observer->OnMPListSessionSuccess(m_dataPacket, static_cast<LobbyVersion>(0));
        break;

    case 0x37:
    case 100:
    case 0x85:
        if (m_unk_84 != 0xc && m_unk_84 != 0x14)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("Msg error 2\n");
            networkError = true;
            break;
        }
        if (error) {
            functionError = true;
            break;
        }
        m_unk_50 = 0;
        if (type == 0x85)
            observer->OnMPListSessionSuccess(m_dataPacket, static_cast<LobbyVersion>(2));
        else if (type == 100)
            observer->OnMPListSessionSuccess(m_dataPacket, static_cast<LobbyVersion>(1));
        else
            observer->OnMPListSessionSuccess(m_dataPacket, static_cast<LobbyVersion>(0));
        break;

    case 0x39:
        if (!m_unk_78)
            break;
        m_dataPacket->getInt(error);
        if (error != 0 && error != 0x4031) {
            functionError = true;
            break;
        }
        m_unk_60 = 3;
        observer->OnMPAutoMatchRequeset(error);
        break;

    case 0x4b:
        if (m_unk_84 != 0x11)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("Msg error 2\n");
            networkError = true;
            break;
        }
        if (error) {
            functionError = true;
            break;
        }
        m_unk_50 = 0;
        observer->OnMPAutoMatchRequesetCancel();
        break;

    case 0x4c:
        if (!m_unk_78)
            break;
        m_unk_50 = 0;
        observer->OnMPProcessPushMessages(m_dataPacket, 0x4c);
        break;

    case 0x50:
        observer->OnMPProcessPushMessages(m_dataPacket, 0x50);
        break;

    case 0x66:
        if (m_unk_84 != 2)
            break;
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("Msg error 2\n");
            networkError = true;
            break;
        }
        if (error) {
            functionError = true;
            break;
        }
        m_unk_50 = 0;
        observer->OnMPGetPlayerCounterSuccess(m_dataPacket);
        break;

    case 0x68:
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("Join Predefined Room Error 2\n");
            networkError = true;
            break;
        }
        if (error) {
            functionError = true;
            break;
        }
        m_unk_50 = 0;
        observer->OnMPJoinPreDefinedRoomSessionSuccess(m_dataPacket);
        break;

    case 0x6a:
        m_unk_84 = 0x15;
        m_unk_80 = 0;
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("Join ranked game get error return\n");
            networkError = true;
            break;
        }
        if (error) {
            functionError = true;
            break;
        }
        m_unk_50 = 0;
        observer->OnMPJoinRandedGameSessionSuccess(m_dataPacket);
        break;

    case 0x6c:
        m_unk_84 = 0x15;
        observer->OnMPCreateTeamSessionSuccess(m_dataPacket);
        break;

    case 0x6e:
        m_unk_84 = 0x15;
        observer->OnMPJoinTeamSessionSuccess(m_dataPacket);
        break;

    case 0x6f:
        observer->OnMPPushUserJoinSessionSuccess(m_dataPacket);
        break;

    case 0x73:
        observer->OnMPLeaveTeamSessionSuccess(m_dataPacket);
        break;

    case 0x74:
        observer->OnMPPushLeaveTeamSessionSuccess(m_dataPacket);
        break;

    case 0x75:
        observer->OnMPPushDropTeamSessionSuccess(m_dataPacket);
        break;

    case 0x77:
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("start game as team get error return\n");
            networkError = true;
            break;
        }
        if (error) {
            functionError = true;
            break;
        }
        m_unk_84 = 0xe;
        m_unk_50 = 0;
        observer->OnMPStartGameAsTeamSessionSuccess();
        break;

    case 0x79:
        if (!m_dataPacket->getInt(error)) {
            XP_DEBUG_OUT("start game as single get error return\n");
            networkError = true;
            break;
        }
        if (error) {
            functionError = true;
            break;
        }
        m_unk_50 = 0;
        observer->OnMPStartGameAsSingleSessionSuccess();
        break;

    case 0x7a:
        m_unk_84 = 0xe;
        observer->OnMPPushTeamGameRoomSessionSuccess(m_dataPacket);
        break;

    default:
        XP_DEBUG_OUT("Received unknow message type.%d", type);
        break;
    }

    if (networkError) {
        if (m_dataPacket) {
            delete m_dataPacket;
            m_dataPacket = 0;
        }
        m_dataPacket = 0;
        m_unk_50 = 0x28;
        observer->OnMPNetworkError(0x28);
    } else if (functionError) {
        setErrMsg();
        m_unk_50 = error;
        observer->OnMPFunctionError(m_unk_4C, error);
    }

    if (m_dataPacket) {
        delete m_dataPacket;
        m_dataPacket = 0;
    }
    m_dataPacket = 0;
    return false;
}
