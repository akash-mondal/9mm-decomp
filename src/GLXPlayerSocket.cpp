#include "game/GLXPlayerSocket.h"
#include "functions.h"
#include "globals.h"

bool GLXPlayerSocket::IsInProgress()
{
    unsigned int number = m_unk_4;
    if (number != 0 && number != 7 && number != 8) {
        return number != 6;
    }
    return 0;
}

bool GLXPlayerSocket::IsErrorOccurred()
{
    return m_unk_4 == 7;
}

void GLXPlayerSocket::SetSocketType(int value)
{
    m_socketType = value;
}

void GLXPlayerSocket::SetSocket(int value)
{
    m_socket = value;
}

void GLXPlayerSocket::SetAcceptPort(int value)
{
    m_acceptPort = value;
}

extern "C" int XP_API_STRNEW(...);

void GLXPlayerSocket::SetAcceptIP(char *value)
{
    m_unk_824 = XP_API_STRNEW(value);
}

unsigned int GLXPlayerSocket::GetSendPercentage()
{
    if (m_unk_83C >= 0x65) {
        return 0;
    }
    return m_unk_83C;
}

void GLXPlayerSocket::Cancel()
{
    unsigned int number = m_unk_4;
    if (number != 0 && number != 7 && number != 6) {
        m_unk_4 = 8;
        m_unk_848 = 0;
        CloseSocket();
    }
}
