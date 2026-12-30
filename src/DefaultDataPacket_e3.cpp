#include "game/DefaultDataPacket.h"

extern "C" {
void XP_API_MEMCPY(void *, const void *, unsigned int);
void XP_API_MEMSET(void *, int, unsigned int);
}

bool DefaultDataPacket::getByteLenString(char *&string, unsigned char &length)
{
    unsigned char *message =
        reinterpret_cast<unsigned char *>(&m_messageBody);
    int offset = m_unk_1004;

    length = message[offset];
    int nextPosition = offset + 1;
    m_unk_1004 = nextPosition;

    int remaining = static_cast<int>(
        static_cast<unsigned int>(m_messageLen) - length);
    if (nextPosition > remaining)
        return false;

    char *result = new char[length + 1];
    string = result;
    if (length)
        XP_API_MEMCPY(result, message + m_unk_1004, length);
    string[length] = '\0';
    m_unk_1004 = m_unk_1004 + length;
    return true;
}

DefaultDataPacket::DefaultDataPacket()
{
    m_ip = 0;
    m_port = 0;
    m_messageLen = 0;
    m_unk_1004 = 0;
    m_nextPacket = 0;
    m_dataType = 1;
    XP_API_MEMSET(&m_messageBody, 0, 0x1000);
}

DefaultDataPacket::~DefaultDataPacket()
{
    if (m_ip) {
        operator delete(reinterpret_cast<void *>(static_cast<unsigned long>(m_ip)));
        m_ip = 0;
    }
}

void DefaultDataPacket::getPacket(DataPacket *&packet)
{
    DataPacket *result = new DefaultDataPacket();
    packet = result;

    unsigned char *message =
        reinterpret_cast<unsigned char *>(&m_messageBody);
    int offset = m_unk_1004;
    short length = static_cast<short>(
        (static_cast<unsigned int>(message[offset]) << 8) |
        static_cast<unsigned int>(message[offset + 1]));
    m_unk_1004 = offset + 2;

    result->setMessageBody(message + m_unk_1004, length);
    m_unk_1004 += length;
}

bool DefaultDataPacket::addQueryString(const char *, short)
{
    return false;
}

bool DefaultDataPacket::addShortLenString(const char *, short)
{
    return false;
}

bool DefaultDataPacket::getShortLenString(char *&, short &)
{
    return false;
}

bool DefaultDataPacket::addShortLenWideString(const wchar_t *, unsigned char)
{
    return false;
}

bool DefaultDataPacket::getShortLenWideString(wchar_t *&, unsigned char &)
{
    return false;
}
