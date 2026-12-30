#include "game/DefaultDataPacket.h"

extern "C" {
void XP_API_MEMCPY(void *, const void *, unsigned int);
char *XP_API_STRNEW(const char *);
}

struct PacketBody {
    unsigned char bytes[0x1000];
};

bool DefaultDataPacket::IsSendByUdp()
{
    return m_dataType == 2;
}

int DefaultDataPacket::getDataType()
{
    return m_dataType;
}

void DefaultDataPacket::setDataType(int dataType)
{
    m_dataType = dataType;
}

int DefaultDataPacket::getPort()
{
    return m_port;
}

void DefaultDataPacket::setPort(int port)
{
    m_port = port;
}

int DefaultDataPacket::getIP()
{
    return m_ip;
}

int DefaultDataPacket::String2Packet(char *packet, int length)
{
    short bodyLength = static_cast<short>(
        (static_cast<unsigned char>(packet[0]) << 8) |
        static_cast<unsigned char>(packet[1]));
    int totalLength = static_cast<int>(bodyLength) + 2;

    if (totalLength <= length) {
        setMessageBody(reinterpret_cast<unsigned char *>(packet + 2), bodyLength);
        return totalLength;
    }

    return -1;
}

void DefaultDataPacket::Packet2String(char *packet, int &packetLength)
{
    unsigned char *message =
        reinterpret_cast<unsigned char *>(&m_messageBody);

    packet[0] = static_cast<char>(static_cast<unsigned int>(m_messageLen) >> 8);
    packet[1] = static_cast<char>(m_messageLen);
    packetLength = 2;
    XP_API_MEMCPY(packet + 2, message, m_messageLen);
    packetLength += m_messageLen;
}

void DefaultDataPacket::addPacket(DataPacket *packet)
{
    int length = packet->getMessageLen();
    int offset = m_messageLen;
    unsigned char *message =
        reinterpret_cast<unsigned char *>(this) + 4;

    message[offset] = static_cast<unsigned char>(length >> 8);
    message[offset + 1] = static_cast<unsigned char>(length);
    m_messageLen = offset + 2;

    glitch::core::stringw *body = packet->getMessageBody();
    message = reinterpret_cast<unsigned char *>(this) + 4;
    XP_API_MEMCPY(message + m_messageLen, body,
                  static_cast<unsigned int>(length));
    m_messageLen = m_messageLen + length;
    if (*reinterpret_cast<unsigned int *>(message) == 0x61020000u)
        *reinterpret_cast<unsigned int *>(message) =
            static_cast<unsigned int>(length & 0xff) |
            (static_cast<unsigned int>(offset & 0xff) << 8) |
            (static_cast<unsigned int>(m_messageLen & 0xff) << 16) |
            (static_cast<unsigned int>(
                reinterpret_cast<unsigned char *>(body) -
                reinterpret_cast<unsigned char *>(this)) << 24);
}

void DefaultDataPacket::setMessageBody(unsigned char *messageBody, int length)
{
    unsigned char *message =
        reinterpret_cast<unsigned char *>(&m_messageBody);

    XP_API_MEMCPY(message, messageBody, length);
    m_messageLen = length;
    m_unk_1004 = 0;
}

bool DefaultDataPacket::addByteLenWideString(const wchar_t *string,
                                               unsigned char length)
{
    unsigned char *message =
        reinterpret_cast<unsigned char *>(&m_messageBody);
    int byteLength = static_cast<int>(length) * 4;

    if (static_cast<unsigned int>(m_messageLen) >
        static_cast<unsigned int>(0x1000 - byteLength))
        return false;

    int offset = m_messageLen;
    message[offset] = length;
    m_messageLen = offset + 1;
    if (string && length)
        XP_API_MEMCPY(message + m_messageLen, string, byteLength);
    m_messageLen += byteLength;
    return true;
}

bool DefaultDataPacket::addByteLenString(const char *string,
                                          unsigned char length)
{
    unsigned char *message =
        reinterpret_cast<unsigned char *>(&m_messageBody);
    int byteLength = static_cast<int>(length);

    if (m_messageLen > 0x1000 - byteLength)
        return false;

    int offset = m_messageLen;
    message[offset] = length;
    m_messageLen = offset + 1;
    if (string && length)
        XP_API_MEMCPY(message + m_messageLen, string, byteLength);
    m_messageLen += byteLength;
    return true;
}

void DefaultDataPacket::setIP(char *ip)
{
    if (m_ip) {
        operator delete(reinterpret_cast<void *>(static_cast<unsigned long>(m_ip)));
        m_ip = 0;
    }
    m_ip = static_cast<int>(reinterpret_cast<unsigned long>(XP_API_STRNEW(ip)));
}

bool DefaultDataPacket::getByteLenWideString(wchar_t *&string,
                                              unsigned char &length)
{
    unsigned char *message =
        reinterpret_cast<unsigned char *>(&m_messageBody);
    int offset = m_unk_1004;

    length = message[offset];
    m_unk_1004 = offset + 1;

    unsigned int count = length;
    unsigned int byteLength = count * 4;
    if (static_cast<unsigned int>(m_unk_1004) >
        static_cast<unsigned int>(m_messageLen) - byteLength)
        return false;

    wchar_t *result = new wchar_t[count + 1];
    string = result;
    if (length)
        XP_API_MEMCPY(result, message + m_unk_1004,
                      static_cast<unsigned int>(length) * 4);
    result[length] = 0;
    m_unk_1004 += length * 4;
    return true;
}
