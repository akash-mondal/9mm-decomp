#include "game/XPlayerManager.h"
#include "game/CGLLive.h"
#include "game/CIPhoneSocket.h"
#include "game/CLobbySkin.h"
#include "game/COnline.h"
#include "game/CServerConfig.h"
#include <cstdio>

extern "C" bool ReadUserInfoLive(char *userName, int userLen, char *password, int passLen);
extern "C" bool SaveUserInfoLive(bool flag, char *userName, char *password);

int XPlayerManager::SaveProfile()
{
    return SaveUserInfoLive(m_unk_11, m_userName, m_password);
}

int XPlayerManager::LoadProfile()
{
    m_unk_11 = ReadUserInfoLive(m_userName, 16, m_password, 16);
    return m_unk_11;
}

bool XPlayerManager::IsAvailable()
{
    if (m_serverConfig) {
        if (m_serverConfig->m_unk_4 != 0) {
            if (m_serverConfig->m_unk_4 == 2)
                return true;
        } else if (m_serverConfig->m_unk_C == -1 || m_serverConfig->m_unk_C == 0)
            return m_serverConfig->Configure();
    }
    return m_unk_10;
}

XPlayerManager::XPlayerManager()
{
    if (Singleton) {
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 0x2a1,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Network/XPlayerManager/XPlayerManager.cpp");
    }
    Singleton = this;
    CIPhoneSocket::Startup();
    m_unk_10 = false;
    CServerConfig *cfg = (CServerConfig *)operator new(0x10);
    cfg->m_unk_4 = 0;
    cfg->m_unk_8 = 0;
    cfg->m_unk_C = 0;
    m_serverConfig = cfg;
    cfg->Configure();
}

void XPlayerManager::Init()
{
    m_cglLive = new CGLLive();
    CGLLive *cgl = m_cglLive;
    cgl->m_unk_128 = static_cast<LiveState>(0xb);
    cgl->m_unk_124 = static_cast<LiveState>(1);
    cgl->m_unk_12C = 0;
    m_unk_11 = ReadUserInfoLive(m_userName, 16, m_password, 16);
}

void XPlayerManager::Update()
{
    if (m_serverConfig) {
        m_serverConfig->Update();
        if (m_serverConfig->m_unk_4 == 2) {
            Init();
            m_unk_10 = true;
            if (m_serverConfig) {
                delete m_serverConfig;
                m_serverConfig = NULL;
            }
        }
    }
    if (m_cglLive) {
        m_cglLive->Update();
    }
    if (m_online) {
        m_online->Update();
    }
    if (m_unk_4) {
        m_unk_4->Update();
    }
}
