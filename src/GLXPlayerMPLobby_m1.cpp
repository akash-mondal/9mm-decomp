#include "game/GLXPlayerMPLobby.h"
#include "game/GLXPlayerMPBaseObserver.h"
#include "game/ConnectionLobby.h"
#include "game/CLobbyParameterAndQuery.h"
#include "game/DataPacket.h"
#include "game/GLXPlayerPing.h"
#include "game/Thread.h"

#include <cstring>

extern "C" {
void XP_DEBUG_OUT(const char *, ...);
int XP_API_GET_TIME();
}

namespace {

bool IsDigit(char c)
{
    return c >= '0' && c <= '9';
}

bool IsAlpha(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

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
        char *value = const_cast<char *>(it->second.c_str());
        query->AddQueryCondition(it->first, static_cast<compareOptT>(2), value);
        parameterValues->SetParameterValue(it->first, value);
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

void GLXPlayerMPLobby::Update()
{
    if (!m_connectionLobby->isConnected()) {
        if (m_connectionLobby->m_ciPhoneSocket && m_unk_6C == 1) {
            if (m_connectionLobby->connect()) {
                m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
                m_unk_80 = true;
                m_unk_6C = 2;
                m_connectionLobby->m_unk_4 = 0;
                return;
            }
            if (m_connectionLobby->m_unk_4 == 1)
                return;
            m_unk_6C = 3;
            m_connectionLobby->m_unk_4 = 0;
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

bool GLXPlayerMPLobby::VerNumber2Int(int &result, std::string version)
{
    const char *text = version.c_str();
    unsigned int length = static_cast<unsigned int>(strlen(text));
    if (length < 5 || length > 9)
        return false;

    int value = 0;
    unsigned int pos = 0;
    int segments = 0;

    while (pos < length && segments <= 1) {
        char first = text[pos];
        if (first < '0' || first > '9')
            return false;

        if (text[pos + 1] == '.') {
            value = value * 100 + (first - '0');
            pos += 2;
        } else {
            char second = text[pos + 1];
            if (second < '0' || second > '9')
                return false;
            if (text[pos + 2] != '.')
                return false;
            value = value * 100 + (first - '0') * 10 + (second - '0');
            pos += 3;
        }
        ++segments;
    }

    if (pos == length)
        return false;

    char first = text[pos];
    if (first < '0' || first > '9')
        return false;

    int parsedValue;
    if (text[pos + 1] == '\0') {
        parsedValue = (value * 100 + (first - '0')) * 100;
    } else {
        char second = text[pos + 1];
        if (second >= '0' && second <= '9') {
            int twoDigitValue = value * 100 + (first - '0') * 10 + (second - '0');
            if (text[pos + 2] == '\0') {
                parsedValue = twoDigitValue * 100;
            } else {
                char suffix = text[pos + 2];
                if (!((suffix >= 'a' && suffix <= 'z') ||
                      (suffix >= 'A' && suffix <= 'Z')))
                    return false;
                if (text[pos + 3] != '\0')
                    return false;
                parsedValue = twoDigitValue * 100 + (suffix - 0x60);
            }
        } else {
            if (!((second >= 'a' && second <= 'z') ||
                  (second >= 'A' && second <= 'Z')))
                return false;
            if (text[pos + 2] != '\0')
                return false;
            parsedValue = (value * 100 + (first - '0')) * 100 + (second - 0x60);
        }
    }

    result = parsedValue;
    return true;
}

void GLXPlayerMPLobby::mpSendLobbyLoginWithGameCenter(
    long a1, char *a2, int a3, unsigned char a4, unsigned char a5,
    char *a6, char *a7, std::string versionString)
{
    XP_DEBUG_OUT("GLXPlayerMPLobby::mpSendLobbyLoginWithGameCenter\n");
    m_unk_50 = -1;

    int version = 0;
    if (!VerNumber2Int(version, versionString)) {
        setErrMsg();
        m_unk_50 = 0x4081;
        m_glxPlayerMPBaseObserver->OnMPFunctionError(m_unk_4C, 0x4081);
        return;
    }

    XP_DEBUG_OUT("Game client version:%s, %d\n", versionString.c_str(), version);
    m_connectionLobby->sendLobbyLoginPackageWithGameCenter(
        a1, a2, static_cast<short>(a3), a4, a5, a6, a7, version);
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = true;
    m_unk_84 = 1;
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
    std::list<std::string> names(friendNames);
    m_connectionLobby->sendCreateLobbyPackageWithGameCenter(
        m_unk_48, a1, a2, a3, a4, a5, a6, a7, a8, a9, names, version);
    m_connectionLobby->m_unk_2050 = XP_API_GET_TIME();
    m_unk_80 = true;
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
