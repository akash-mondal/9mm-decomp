#include "game/GLXPlayerHttp.h"
#include "game/CIPhoneSocket.h"

bool GLXPlayerHttp::IsSendByPost()
{
    return m_isSendByPost;
}

void GLXPlayerHttp::Start()
{
    m_ciPhoneSocket->Start();
}

int GLXPlayerHttp::GetServerAddress()
{
    return m_serverAddress;
}

unsigned int GLXPlayerHttp::GetSendPercentage()
{
    if (!m_ciPhoneSocket)
        return 0;

    return m_ciPhoneSocket->GetSendPercentage();
}
