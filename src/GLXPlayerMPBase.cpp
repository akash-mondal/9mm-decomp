#include "game/GLXPlayerMPBase.h"
#include "game/GLXPlayerMPBaseObserver.h"
#include "game/Connection.h"
#include "functions.h"
#include "globals.h"
#include "game/DataPacket.h"

DEFINED_IN_HEADER(
void GLXPlayerMPBase::mpSendUPnPPortMapping()
{
}

void GLXPlayerMPBase::mpSendFinishGame()
{
}

void GLXPlayerMPBase::mpSendLeaveGame()
{
}

void GLXPlayerMPBase::mpSendStartGame()
{
}

void GLXPlayerMPBase::mpProcessPushMessages()
{
}

void GLXPlayerMPBase::mpSendKickOutPlayer(unsigned short *values)
{
}

void GLXPlayerMPBase::mpSendKickOutPlayer(char *text)
{
}

bool GLXPlayerMPBase::mpPrepareGameData()
{
    return false;
}
)

extern "C" int XP_API_MEMCPY(...);
extern "C" int XP_API_MEMSET(...);

void GLXPlayerMPBase::setErrMsg()
{
    if (m_unk_4C) {
        delete[] m_unk_4C;
        m_unk_4C = 0;
    }
    DataPacket *dataPacket = m_dataPacket;
    if (dataPacket) {
        int number = dataPacket->getMessageLen();
        int number2 = reinterpret_cast<int>(m_dataPacket->getMessageBody());
        char *text = new char[number + 1U];
        m_unk_4C = text;
        XP_API_MEMSET(text, 0, number + 1U);
        XP_API_MEMCPY(m_unk_4C, number2, number);
    }
}

GLXPlayerMPBase::GLXPlayerMPBase(GLXPlayerMPBaseObserver *observer)
{
    m_glxPlayerMPBaseObserver = observer;
    m_unk_71 = false;
    m_dataPacket = 0;
    m_unk_6C = 0;
    m_unk_70 = false;
    m_unk_58 = 0;
}

GLXPlayerMPBase::~GLXPlayerMPBase()
{
    if (m_dataPacket) {
        delete m_dataPacket;
        m_dataPacket = 0;
    }
    if (m_unk_4C) {
        operator delete(m_unk_4C);
        m_unk_4C = 0;
    }
}

void GLXPlayerMPBase::mpSendDisconnect()
{
    if (!m_connection)
        return;

    if (!m_connection->isConnected()) {
        mpDisconnect();
        m_unk_50 = 0;
        m_glxPlayerMPBaseObserver->OnMPDisconnectSuccess();
        return;
    }

    m_unk_50 = -1;
    m_connection->sendFinishConnectionPackage();
    m_unk_71 = true;
    m_connection->m_unk_8 = XP_API_GET_TIME();
}

void GLXPlayerMPBase::mpSendEstablishConnection()
{
    if (m_unk_60) {
        m_unk_50 = 0;
        m_glxPlayerMPBaseObserver->OnMPEstablishConnectionSuccess();
        return;
    }

    if (m_connection) {
        mpDisconnect();
        delete m_connection;
        m_connection = 0;
    }

    m_unk_50 = -1;
    m_connection = new Connection(m_unk_58, m_unk_5C);
    m_connection->setName(&m_unk_8);
    m_unk_6C = 1;
    m_unk_70 = true;
}
