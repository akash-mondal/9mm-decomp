#include "game/GLXPlayerMPBase.h"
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
