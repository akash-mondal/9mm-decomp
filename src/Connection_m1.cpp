#include "game/Connection.h"
#include "game/CIPhoneSocket.h"
#include "game/DefaultDataPacket.h"

extern "C" {
void XP_API_MEMSET(void *, int, unsigned int);
void XP_DEBUG_OUT(const char *, ...);
}

int Connection::receiveDataLen()
{
    if (m_unk_204C == 0) {
        m_unk_2048 = 1;

        char *recvBuffer = reinterpret_cast<char *>(&m_unk_F);
        if (m_unk_2044 == 0) {
            XP_API_MEMSET(&m_unk_F, 0, 0x1001);
        }

        int selectResult = m_ciPhoneSocket->Select(
            GLXPlayerSocket::XSOCKET_SELECT_FLAG_0);
        if (selectResult < 0) {
            XP_DEBUG_OUT("Connection::receiveDataLen-- error, select error\n");
            return -1;
        }
        if (!m_ciPhoneSocket->IsReadyForRW()) {
            return selectResult;
        }

        int recvResult = m_ciPhoneSocket->Recv(
            recvBuffer + m_unk_2044, m_unk_2048 - m_unk_2044);
        if (recvResult < 0) {
            XP_DEBUG_OUT("Connection::receiveDataLen-- error, receive error\n");
            return -2;
        }
        if (recvResult == 0) {
            disconnect();
            XP_DEBUG_OUT("Connection::receiveDataLen-- error, receive empty\n");
            return 0;
        }

        int received = m_unk_2044;
        if (received < m_unk_2048) {
            received += recvResult;
            m_unk_2044 = received;
        }
        if (received == m_unk_2048) {
            m_unk_2048 = m_unk_F;
            m_unk_2044 = 0;
            m_unk_204C = 1;
            return recvResult;
        }
        if (received <= m_unk_2048) {
            return recvResult;
        }

        disconnect();
        XP_DEBUG_OUT("Connection::receiveDataLen-- error,more data\n");
        return -4;
    } else if (m_unk_204C == 1) {
        char *recvBuffer = reinterpret_cast<char *>(&m_unk_F);
        if (m_unk_2044 == 0) {
            XP_API_MEMSET(&m_unk_F, 0, 0x1001);
        }

        int selectResult = m_ciPhoneSocket->Select(
            GLXPlayerSocket::XSOCKET_SELECT_FLAG_0);
        if (selectResult < 0) {
            XP_DEBUG_OUT("Connection::receiveDataLen-- error, select error\n");
            return -1;
        }
        if (!m_ciPhoneSocket->IsReadyForRW()) {
            return selectResult;
        }

        int recvResult = m_ciPhoneSocket->Recv(
            recvBuffer + m_unk_2044, m_unk_2048 - m_unk_2044);
        if (recvResult < 0) {
            XP_DEBUG_OUT("Connection::receiveDataLen-- error, receive error\n");
            return -2;
        }
        if (recvResult == 0) {
            disconnect();
            XP_DEBUG_OUT("Connection::receiveDataLen-- error, receive empty\n");
            return 0;
        }

        if (m_unk_2044 < m_unk_2048) {
            m_unk_2044 += recvResult;
        }
        if (m_unk_2044 == m_unk_2048) {
            DefaultDataPacket *packet = new DefaultDataPacket();
            packet->setMessageBody(
                reinterpret_cast<unsigned char *>(&m_unk_F), m_unk_2044);
            addIncomingPacket(packet);
            XP_API_MEMSET(&m_unk_F, 0, 0x80);
            m_unk_2044 = 0;
            m_unk_204C = 0;
            m_unk_2048 = 0;
            return recvResult;
        }
        if (m_unk_2044 <= m_unk_2048) {
            return recvResult;
        }

        disconnect();
        XP_DEBUG_OUT(
            "Connection::receiveDataLen-- more data, step1: m_iNeedRecvDataLen = %d, m_iRecvDataBufLen = %d\n",
            m_unk_2048, m_unk_2044);
        return -4;
    }

    XP_DEBUG_OUT(
        "Connection::receiveDataLen-- error m_iRecvStep = %d\n",
        m_unk_204C);
    return -5;
}
