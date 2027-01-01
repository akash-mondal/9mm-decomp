#include "game/DefaultDataPacket.h"

extern "C" {
void XP_API_MEMCPY(void *, const void *, unsigned int);
void XP_API_MEMSET(void *, int, unsigned int);
char *XP_API_STRNEW(const char *);
}

bool DefaultDataPacket::addByte(unsigned char value)
{
    if (m_messageLen > PACKET_SIZE - 1)
        return false;
    m_messageBody[m_messageLen++] = value;
    return true;
}

bool DefaultDataPacket::getByte(unsigned char &value)
{
    if (m_offset >= m_messageLen) {
        value = 0;
        return false;
    }
    value = m_messageBody[m_offset++];
    return true;
}

bool DefaultDataPacket::addShort(short value)
{
    if (m_messageLen > PACKET_SIZE - 2)
        return false;
    m_messageBody[m_messageLen++] = (value & 0xff00) >> 8;
    m_messageBody[m_messageLen++] = value;
    return true;
}

bool DefaultDataPacket::getShort(short &value)
{
    value = 0;
    if (m_offset > m_messageLen - 2)
        return false;
    value = m_messageBody[m_offset++] << 8;
    value |= m_messageBody[m_offset++];
    return true;
}

bool DefaultDataPacket::addInt(int value)
{
    if (m_messageLen > PACKET_SIZE - 4)
        return false;
    m_messageBody[m_messageLen++] = static_cast<unsigned int>(value) >> 24;
    m_messageBody[m_messageLen++] = static_cast<unsigned int>(value) >> 16;
    m_messageBody[m_messageLen++] = (value & 0xff00) >> 8;
    m_messageBody[m_messageLen++] = value;
    return true;
}

bool DefaultDataPacket::getInt(int &value)
{
    value = 0;
    if (m_offset > m_messageLen - 4)
        return false;
    value = m_messageBody[m_offset++] << 24;
    value |= m_messageBody[m_offset++] << 16;
    value |= m_messageBody[m_offset++] << 8;
    value |= m_messageBody[m_offset++];
    return true;
}

bool DefaultDataPacket::addFloat(float value)
{
    if (m_messageLen > PACKET_SIZE - 4)
        return false;
    const unsigned char *bytes = reinterpret_cast<const unsigned char *>(&value);
    m_messageBody[m_messageLen++] = bytes[0];
    m_messageBody[m_messageLen++] = bytes[1];
    m_messageBody[m_messageLen++] = bytes[2];
    m_messageBody[m_messageLen++] = bytes[3];
    return true;
}

bool DefaultDataPacket::getFloat(float &value)
{
    value = 0.0f;
    if (m_offset > m_messageLen - 4)
        return false;
    unsigned char *bytes = reinterpret_cast<unsigned char *>(&value);
    bytes[0] = m_messageBody[m_offset++];
    bytes[1] = m_messageBody[m_offset++];
    bytes[2] = m_messageBody[m_offset++];
    bytes[3] = m_messageBody[m_offset++];
    return true;
}

int DefaultDataPacket::getMessageLen()
{
    return m_messageLen;
}

unsigned char *DefaultDataPacket::getMessageBody()
{
    return m_messageBody;
}

void DefaultDataPacket::packMessage()
{
}

DataPacket *DefaultDataPacket::getNextPacket()
{
    return m_nextPacket;
}

void DefaultDataPacket::setNextPacket(DataPacket *packet)
{
    m_nextPacket = packet;
}

bool DefaultDataPacket::IsSendByTcp()
{
    return m_dataType == 1 || m_dataType == 3;
}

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

char *DefaultDataPacket::getIP()
{
    return m_ip;
}

int DefaultDataPacket::String2Packet(char *packet, int length)
{
    short bodyLength = (static_cast<unsigned char>(packet[0]) << 8) | static_cast<unsigned char>(packet[1]);
    if (bodyLength + 2 > length)
        return -1;
    setMessageBody(reinterpret_cast<unsigned char *>(packet + 2), bodyLength);
    return bodyLength + 2;
}

void DefaultDataPacket::Packet2String(char *packet, int &packetLength)
{
    packet[0] = (m_messageLen & 0xff00) >> 8;
    packet[1] = m_messageLen;
    packetLength = 2;
    XP_API_MEMCPY(packet + 2, m_messageBody, m_messageLen);
    packetLength += m_messageLen;
}

void DefaultDataPacket::addPacket(DataPacket *packet)
{
    int length = packet->getMessageLen();
    m_messageBody[m_messageLen++] = (length & 0xff00) >> 8;
    m_messageBody[m_messageLen++] = length;
    XP_API_MEMCPY(m_messageBody + m_messageLen, packet->getMessageBody(), length);
    m_messageLen += length;
}

void DefaultDataPacket::setMessageBody(unsigned char *messageBody, int length)
{
    XP_API_MEMCPY(m_messageBody, messageBody, length);
    m_messageLen = length;
    m_offset = 0;
}

bool DefaultDataPacket::addByteLenWideString(const wchar_t *string, unsigned char length)
{
    if (m_messageLen > PACKET_SIZE - length * sizeof(wchar_t))
        return false;
    m_messageBody[m_messageLen++] = length;
    if (string && length)
        XP_API_MEMCPY(m_messageBody + m_messageLen, string, length * sizeof(wchar_t));
    m_messageLen += length * sizeof(wchar_t);
    return true;
}

bool DefaultDataPacket::addByteLenString(const char *string, unsigned char length)
{
    if (m_messageLen > PACKET_SIZE - length)
        return false;
    m_messageBody[m_messageLen++] = length;
    if (string && length)
        XP_API_MEMCPY(m_messageBody + m_messageLen, string, length);
    m_messageLen += length;
    return true;
}

void DefaultDataPacket::setIP(char *ip)
{
    if (m_ip) {
        delete m_ip;
        m_ip = 0;
    }
    m_ip = XP_API_STRNEW(ip);
}

bool DefaultDataPacket::getByteLenWideString(wchar_t *&string, unsigned char &length)
{
    length = m_messageBody[m_offset++];
    if (m_offset > m_messageLen - length * sizeof(wchar_t))
        return false;
    string = new wchar_t[length + 1];
    if (length)
        XP_API_MEMCPY(string, m_messageBody + m_offset, length * sizeof(wchar_t));
    string[length] = 0;
    m_offset += length * sizeof(wchar_t);
    return true;
}

bool DefaultDataPacket::getByteLenString(char *&string, unsigned char &length)
{
    length = m_messageBody[m_offset++];
    if (m_offset > m_messageLen - length)
        return false;
    string = new char[length + 1];
    if (length)
        XP_API_MEMCPY(string, m_messageBody + m_offset, length);
    string[length] = 0;
    m_offset += length;
    return true;
}

DefaultDataPacket::DefaultDataPacket()
{
    m_ip = 0;
    m_port = 0;
    m_messageLen = 0;
    m_offset = 0;
    m_nextPacket = 0;
    m_dataType = 1;
    XP_API_MEMSET(m_messageBody, 0, PACKET_SIZE);
}

DefaultDataPacket::~DefaultDataPacket()
{
    if (m_ip) {
        delete m_ip;
        m_ip = 0;
    }
}

void DefaultDataPacket::getPacket(DataPacket *&packet)
{
    packet = new DefaultDataPacket();
    short length = m_messageBody[m_offset++] << 8;
    length |= m_messageBody[m_offset++];
    packet->setMessageBody(m_messageBody + m_offset, length);
    m_offset += length;
}

DEFINED_IN_HEADER(DataPacket::~DataPacket() {})
DEFINED_IN_HEADER(bool DataPacket::addBlob(char *, short) { return false; })
DEFINED_IN_HEADER(bool DataPacket::getBlob(char *&, short &) { return false; })
DEFINED_IN_HEADER(void DataPacket::InitMessage(int) {})
DEFINED_IN_HEADER(unsigned int DataPacket::GetMessageType() { return 0xffffffff; })
DEFINED_IN_HEADER(void DataPacket::InitMMOMessage(short) {})
DEFINED_IN_HEADER(int DataPacket::GetMMOMessageType() { return -1; })
DEFINED_IN_HEADER(bool DefaultDataPacket::addQueryString(const char *, short) { return false; })
DEFINED_IN_HEADER(bool DefaultDataPacket::addShortLenString(const char *, short) { return false; })
DEFINED_IN_HEADER(bool DefaultDataPacket::getShortLenString(char *&, short &) { return false; })
DEFINED_IN_HEADER(bool DefaultDataPacket::addShortLenWideString(const wchar_t *, unsigned char) { return false; })
DEFINED_IN_HEADER(bool DefaultDataPacket::getShortLenWideString(wchar_t *&, unsigned char &) { return false; })
