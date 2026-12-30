#include "game/GLXPlayerMPLobby.h"
#include "game/GLXPlayerMPBaseObserver.h"
#include "game/ConnectionLobby.h"

extern "C" {
void XP_DEBUG_OUT(const char *, ...);
int XP_API_GET_TIME();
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
