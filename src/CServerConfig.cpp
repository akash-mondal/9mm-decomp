#include "game/CServerConfig.h"
#include "game/Application.h"
#include "game/GLXPlayerSereverConfig.h"
#include "game/GLXPlayerWebComponent.h"

void CServerConfig::Update()
{
    if (m_unk_8) {
        m_unk_8->Update();
        if (m_unk_4 == 2 && m_unk_8) {
            delete m_unk_8;
            m_unk_8 = 0;
        }
    }
}

void CServerConfig::OnNetworkError()
{
    m_unk_4 = 0;
    m_unk_C = -2;
}

void CServerConfig::OnRequestTimeout(int requestId)
{
    if (requestId == 1) {
        m_unk_4 = 0;
        m_unk_C = 41;
    }
}

void CServerConfig::OnRequestSuccess(int funcId, char *response, int length)
{
    switch (funcId) {
    case 1:
        m_unk_C = 0;
        m_unk_4 = 2;
        break;
    }
}

void CServerConfig::OnRequestFailure(int funcId, int errorCode)
{
    switch (funcId) {
    case 1:
        m_unk_C = errorCode;
        m_unk_4 = 0;
        break;
    }
}

CServerConfig::~CServerConfig()
{
    if (m_unk_8) {
        delete m_unk_8;
        m_unk_8 = 0;
    }
}

bool CServerConfig::Configure()
{
    if (!m_unk_8) {
        char version[32];
        Application::GetInstance()->GetVersion(version);

        GLXPlayerSereverConfig *serverConfig = new GLXPlayerSereverConfig(version, 0);
        m_unk_8 = serverConfig;
        serverConfig->RegisterObserver(this);
    }

    int result;
    static_cast<GLXPlayerSereverConfig *>(m_unk_8)->SendGetServerConfig(result);
    if (result == 1) {
        m_unk_4 = 2;
        return true;
    }

    m_unk_4 = 1;
    return false;
}
