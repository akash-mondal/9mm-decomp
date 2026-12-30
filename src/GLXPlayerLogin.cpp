#include "game/GLXPlayerLogin.h"
#include "game/GLXPlayerHttp.h"
#include "game/GLXPlayerObserver.h"

extern "C" {
int XP_API_GET_TIME();
void XP_API_MEMSET(void *, int, unsigned int);
void XP_API_STRCPY(char *, const char *);
void XP_DEBUG_OUT(const char *, ...);
}

bool GLXPlayerLogin::SendGetLobbyServer()
{
    char buffer[4096];
    memset(buffer, 0, sizeof(buffer));
    sprintf(buffer, "f|%d|i|%d|u|%s|", 0x6b, m_ggi, m_uid);
    m_unk_44 = XP_API_GET_TIME();
    XP_DEBUG_OUT("SendGetLobbyServer -> buffer = %s\n", buffer);
    return SendByGet(buffer);
}

bool GLXPlayerLogin::SendKeepAlive()
{
    char buffer[4096];
    XP_API_MEMSET(buffer, 0, sizeof(buffer));
    sprintf(buffer, "f|%d|i|%d|u|%s|", 0x10, m_ggi, m_uid);
    m_unk_44 = XP_API_GET_TIME();
    XP_DEBUG_OUT("SendKeepAlive -> buffer = %s\n", buffer);
    return SendByGet(buffer);
}

bool GLXPlayerLogin::OnUpdateFailure(int errorCode)
{
    int status = GetNextResponseIntToken();
    if (errorCode == 0xb && status == 0x30 && IsNextResponseStringToken("u")) {
        m_unk_84 = new char[16];
        XP_API_MEMSET(m_unk_84, 0, 16);
        char buffer[4096];
        char *token = GetNextResponseToken(buffer);
        XP_API_STRCPY(m_unk_84, token);
    }

    m_glxPlayerObserver->OnRequestFailure(errorCode, status);
    return true;
}

void GLXPlayerLogin::clearProductInfo()
{
    if (m_unk_68) {
        delete m_unk_68;
        m_unk_68 = 0;
    }
    if (m_unk_6C) {
        delete m_unk_6C;
        m_unk_6C = 0;
    }
    if (m_unk_70) {
        for (int index = 0; index < m_unk_64; ++index) {
            if (m_unk_70[index]) {
                delete[] m_unk_70[index];
                m_unk_70[index] = 0;
            }
        }
        delete[] m_unk_70;
        m_unk_70 = 0;
    }
    m_unk_64 = 0;
}

GLXPlayerLogin::GLXPlayerLogin() : GLXPlayerWebComponent()
{
    LoadConfig();
    m_glxPlayerHttp = new GLXPlayerHttp(m_unk_10, m_unk_18, m_unk_14);
    m_unk_40 = false;
    m_unk_3C = 0;
    m_unk_44 = 0;
    m_unk_48 = 0;
    m_unk_4C = 0;
    m_unk_50 = 0;
    m_unk_54 = 0;
    m_unk_58 = 0;
    m_unk_5C = 0;
    m_unk_60 = 0;
    m_unk_68 = 0;
    m_unk_6C = 0;
    m_unk_70 = 0;
    m_unk_64 = 0;
    m_unk_78 = 0;
    m_unk_74 = 0;
    m_unk_7C = 0;
    m_unk_80 = 0;
    m_unk_84 = 0;
    m_unk_88 = 0;
    m_unk_8C = 0;
    XP_API_MEMSET(pad_90, 0, sizeof(pad_90));
}

void GLXPlayerLogin::KeepAlive()
{
    if (m_unk_40 && XP_API_GET_TIME() - m_unk_44 > 90000)
        SendKeepAlive();
}

void GLXPlayerLogin::Update()
{
    KeepAlive();
    GLXPlayerWebComponent::Update();
}
