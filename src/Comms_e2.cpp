#include "game/Comms.h"
#include "game/GenericDataPacket.h"
#include "game/PacketData.h"
#include "game/PacketInfo.h"
#include "game/UDPPacket.h"
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "functions.h"
#include "globals.h"

int S_GetTime();

template <>
std::vector<PacketInfo>::iterator std::vector<PacketInfo>::insert(
    std::vector<PacketInfo>::iterator position, const PacketInfo &info)
{
    const size_type index = position - begin();
    if (this->_M_impl._M_finish != this->_M_impl._M_end_of_storage && position == end()) {
        this->_M_impl.construct(this->_M_impl._M_finish, info);
        ++this->_M_impl._M_finish;
    } else {
        _M_insert_aux(position, info);
    }
    return iterator(this->_M_impl._M_start + index);
}

template <>
void std::vector<PacketInfo>::push_back(const PacketInfo &info);

namespace {

const int kMaxClients = 30;
const int kMaxQueuedAge = 30;
const int kRetransmitDelay = 0x84;
const int kRetransmitTimeout = 0x3de;

}

void Comms::ReadUDPHeader(unsigned char *data, int offset, int &flags,
                          unsigned int &value1, unsigned int &value2, unsigned int &value3)
{
    flags = data[offset];
    value1 = *reinterpret_cast<unsigned int *>(data + offset + 1);
    value2 = *reinterpret_cast<unsigned int *>(data + offset + 5);
    value3 = *reinterpret_cast<unsigned int *>(data + offset + 9);
}

void Comms::AddUDPHeader(unsigned char *data, bool a2, int client)
{
    data[0] = a2;
    *reinterpret_cast<unsigned int *>(data + 1) = m_unk_43BB8[client];
    *reinterpret_cast<unsigned int *>(data + 5) = m_unk_43C30[client];
    *reinterpret_cast<unsigned int *>(data + 9) = getAck(m_unk_43E8C[client]);
}

int Comms::insertSorted(std::vector<PacketInfo> &packets, PacketInfo info)
{
    int result = -1;
    if (exist(packets, info.m_unk_0) == -1) {
        const unsigned int value = static_cast<unsigned int>(info.m_unk_0);
        result = static_cast<int>(packets.size());
        if (true) {
            packets.push_back(info);
        } else if (value < static_cast<unsigned int>(packets.front().m_unk_0)) {
            packets.insert(packets.begin(), info);
            result = 0;
        } else {
            for (std::vector<PacketInfo>::size_type i = 1; i <= packets.size(); ++i) {
                if (static_cast<unsigned int>(packets[i - 1].m_unk_0) < value
                    && value < static_cast<unsigned int>(packets[i].m_unk_0)) {
                    packets.insert(packets.begin() + i, info);
                    return static_cast<int>(i);
                }
            }
            result = -1;
        }
    }
    return result;
}

int Comms::CommsLog(int logLevel, const char *format, ...)
{
    char buffer[1024];
    if (m_unk_1C <= logLevel) {
        va_list args;
        va_start(args, format);
        vsprintf(buffer, format, args);
        va_end(args);
    }
    return 0;
}

void Comms::StartDiscoveryBT(bool)
{
    CommsLog(1, "Comms: StartDiscoveryBT...\n");
}

bool Comms::SendMessageFromQueue(std::vector<PacketData> &queue, int client)
{
    for (std::vector<PacketData>::size_type i = 0; i < queue.size(); ++i) {
        PacketData &packet = queue[i];
        bool shouldSend = false;

        if (packet.m_unk_810 != 0) {
            const unsigned int elapsed = S_GetTime() - packet.m_unk_4;
            if (elapsed > static_cast<unsigned int>(m_unk_240[client + 0x21e] + kRetransmitDelay))
                shouldSend = true;
        } else if (static_cast<unsigned int>(packet.m_unk_0 - queue[0].m_unk_0) <= kMaxQueuedAge) {
            CommsLog(1, "Comms: send queued message to %d\n", client);
            packet.m_unk_810 = 1;
            shouldSend = true;
        }

        if (shouldSend) {
            packet.m_unk_4 = S_GetTime();
            if (SendData(packet.m_unk_10, packet.m_unk_8, packet.m_unk_C, false) < 0) {
                CommsLog(2, "Comms: SendData from queue failed for %d\n", client);
                return false;
            }
        }
    }
    return true;
}

bool Comms::SendMessageAcknowledge(std::vector<PacketInfo> &packets, unsigned char client)
{
    if (packets.empty())
        return true;

    GenericDataPacket *packet = new UDPPacket(0x0e);
    packet->addByte(0x0d);
    packet->packMessage();
    const int length = packet->getMessageLen();
    if (PutMessageInQueue(packet->m_messageBody, length, client, false, false, false) < 0) {
        CommsLog(2, "Comms SendMessageAcknowledge failed for %d\n", static_cast<unsigned int>(client));
        delete packet;
        return false;
    }
    delete packet;
    return true;
}

void Comms::SendTimeSynctoClient(int client, int value)
{
    GenericDataPacket *packet = new UDPPacket(0x16);
    packet->addByte(0x04);
    packet->addInt(m_unk_240[client + 0x21e]);
    packet->addInt(value);
    packet->packMessage();
    if (packet->isPacketError())
        CommsLog(3, "Comms: SendTimeSynctoClient memory overflow\n");

    const int length = packet->getMessageLen();
    if (PutMessageInQueue(packet->m_messageBody, length,
                          static_cast<unsigned char>(client), true, false, false) < 0)
        CommsLog(3, "Comms: SendTimeSynctoClient error: %d\n", errno);

    delete packet;
}

void Comms::InitRtt(int client, int value)
{
    m_unk_240[client + 0x21e] = value;
    m_unk_1C4[30] = 0;
    CommsLog(1, "Comms: InitRtt for client %d, value %d\n", client, value);
}

bool Comms::AnswerPingPachet(int client, int value)
{
    memset(reinterpret_cast<unsigned char *>(&m_unk_240[0x1e]), 0, 0x800);
    GenericDataPacket *packet = new UDPPacket(
        reinterpret_cast<unsigned char *>(&m_unk_240[0x1e]), 0x16);
    packet->addByte(0x0b);
    packet->addInt(value);
    packet->addInt(0);
    packet->packMessage();
    if (packet->isPacketError())
        CommsLog(3, "Comms: AnswerPingPachet memory overflow\n");

    const int length = packet->getMessageLen();
    if (PutMessageInQueue(packet->m_messageBody, length,
                          static_cast<unsigned char>(client), false, false, false) < 0) {
        CommsLog(2, "Comms: SendPingPacket failed for %d\n", client);
        delete packet;
        return false;
    }
    delete packet;
    return true;
}

void Comms::SendServerFull(int client)
{
    CommsLog(1, "Comms: send server full to client: %d\n", client);
    GenericDataPacket *packet = new UDPPacket(0x0e);
    packet->addByte(0x02);
    if (PutMessageInQueue(packet->getMessageBody(), 0x0e,
                          static_cast<unsigned char>(client), false, true, false) < 0)
        CommsLog(2, "Comms: SendServerFull send message failed\n");
}

void Comms::ResetDiscover()
{
    CommsLog(1, "Comms: ResetDiscover counters\n");
    m_unk_44 = 0x0f;
    m_unk_40 = S_GetTime();
}

void Comms::SetLocalDeviceName(char *value)
{
    char *text = m_unk_58;
    *reinterpret_cast<unsigned int *>(text) = 0;
    *reinterpret_cast<unsigned int *>(&text[4]) = 0;
    *reinterpret_cast<unsigned int *>(&text[8]) = 0;
    *reinterpret_cast<unsigned int *>(&text[0xc]) = 0;
    *reinterpret_cast<unsigned int *>(&text[0x10]) = 0;
    text = m_unk_58;
    *reinterpret_cast<unsigned int *>(text) = *reinterpret_cast<unsigned int *>(value);
    *reinterpret_cast<unsigned int *>(&text[4]) = *reinterpret_cast<unsigned int *>(&value[4]);
    *reinterpret_cast<unsigned int *>(&text[8]) = *reinterpret_cast<unsigned int *>(&value[8]);
    *reinterpret_cast<unsigned int *>(&text[0xc]) = *reinterpret_cast<unsigned int *>(&value[0xc]);
    *reinterpret_cast<unsigned int *>(&text[0x10]) = *reinterpret_cast<unsigned int *>(&value[0x10]);
    CommsLog(1, "Comms: SetLocalDeviceName %s\n", m_unk_58);
}

void Comms::UpdateReliableManagement()
{
    int i = 0;
    while (i != 0x1e) {
        if (m_unk_D4[i] == 2 && SendMessageFromQueue(m_unk_43D24[i], i)) {
            int number = S_GetTime();
            int number2 = m_unk_4 == 3 ? 0x84 : 0x3de;
            if (number2 < (number - m_unk_43B40[i]) && SendMessageAcknowledge(m_unk_43E8C[i], i)) {
                m_unk_43B40[i] = S_GetTime();
            }
        }
        i += 1;
    }
}
