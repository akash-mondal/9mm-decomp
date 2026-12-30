#include "game/Connection.h"
#include "game/CIPhoneSocket.h"
#include "game/DataPacket.h"

Connection::~Connection()
{
    disconnect();
    delete m_unk_201C;
    delete m_ciPhoneSocket;
    delete m_unk_2018;
    m_unk_2018 = nullptr;
    delete m_unk_2040;
    m_unk_2040 = nullptr;
}
