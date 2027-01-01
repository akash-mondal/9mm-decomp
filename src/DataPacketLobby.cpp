#include "game/DataPacketLobby.h"

extern "C" {
void XP_API_MEMCPY(void *, const void *, unsigned int);
void XP_API_MEMSET(void *, int, unsigned int);
char *XP_API_STRNEW(const char *);
void XP_DEBUG_OUT(const char *, ...);
}

void DataPacketLobby::InitMessage(int type)
{
    addByte(1);
    addByte(2);
    addInt(type);
}

void DataPacketLobby::InitMMOMessage(short type)
{
    addShort(type);
}

unsigned int DataPacketLobby::GetMessageType()
{
    int type = 0;
    getInt(type);
    return type;
}

int DataPacketLobby::GetMMOMessageType()
{
    short type = 0;
    getShort(type);
    return type;
}

bool DataPacketLobby::getByte(unsigned char &value)
{
    if (m_offset >= m_messageLen) {
        value = 0;
        return false;
    }
    value = m_messageBody[m_offset++];
    return true;
}

bool DataPacketLobby::getShort(short &value)
{
    value = 0;
    if (m_offset > m_messageLen - 2)
        return false;
    value = m_messageBody[m_offset++] << 8;
    value |= m_messageBody[m_offset++];
    return true;
}

bool DataPacketLobby::getInt(int &value)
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

bool DataPacketLobby::getFloat(float &value)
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

int DataPacketLobby::getMessageLen()
{
    return m_messageLen;
}

unsigned char *DataPacketLobby::getMessageBody()
{
    return m_messageBody;
}

void DataPacketLobby::packMessage()
{
    m_messageLen = m_offset;
    m_messageBody[0] = ((m_messageLen - 2) & 0xff00) >> 8;
    m_messageBody[1] = m_messageLen - 2;
}

DataPacket *DataPacketLobby::getNextPacket()
{
    return m_nextPacket;
}

void DataPacketLobby::setNextPacket(DataPacket *packet)
{
    m_nextPacket = packet;
}

bool DataPacketLobby::IsSendByTcp()
{
    return m_dataType == 1 || m_dataType == 3;
}

bool DataPacketLobby::IsSendByUdp()
{
    return m_dataType == 2;
}

int DataPacketLobby::getDataType()
{
    return m_dataType;
}

void DataPacketLobby::setDataType(int dataType)
{
    m_dataType = dataType;
}

int DataPacketLobby::getPort()
{
    return m_port;
}

void DataPacketLobby::setPort(int port)
{
    m_port = port;
}

char *DataPacketLobby::getIP()
{
    return m_ip;
}

int DataPacketLobby::String2Packet(char *packet, int length)
{
    short bodyLength = static_cast<unsigned char>(packet[m_offset++]) << 8;
    bodyLength |= static_cast<unsigned char>(packet[m_offset++]);
    if (bodyLength + 2 > length)
        return -1;
    setMessageBody(reinterpret_cast<unsigned char *>(packet + 2), bodyLength);
    return bodyLength + 2;
}

void DataPacketLobby::Packet2String(char *packet, int &packetLength)
{
    packet[0] = (m_messageLen & 0xff00) >> 8;
    packet[1] = m_messageLen;
    packetLength = 2;
    XP_API_MEMCPY(packet + 2, m_messageBody, m_messageLen);
    packetLength += m_messageLen;
}

void DataPacketLobby::setMessageBody(unsigned char *messageBody, int length)
{
    XP_API_MEMCPY(m_messageBody, messageBody, length);
    m_messageLen = length;
    m_offset = 0;
}

void DataPacketLobby::setIP(char *ip)
{
    if (m_ip) {
        delete m_ip;
        m_ip = 0;
    }
    m_ip = XP_API_STRNEW(ip);
}

bool DataPacketLobby::getShortLenString(char *&string, short &length)
{
    length = 0;
    length = m_messageBody[m_offset++] << 8;
    length |= m_messageBody[m_offset++];
    if (m_offset > m_messageLen - length)
        return false;
    if (length == 0) {
        string = 0;
        return false;
    }
    string = new char[length + 1];
    XP_API_MEMCPY(string, m_messageBody + m_offset, length);
    string[length] = 0;
    m_offset += length;
    return true;
}

bool DataPacketLobby::getBlob(char *&blob, short &length)
{
    if (!getShort(length) || length < 0) {
        blob = 0;
        length = 0;
        return false;
    }
    if (m_offset > m_capacity - length) {
        blob = 0;
        length = 0;
        return false;
    }
    blob = new char[length + 1];
    blob[length] = 0;
    if (length > 0) {
        XP_API_MEMCPY(blob, m_messageBody + m_offset, length);
        m_offset += length;
    }
    return true;
}

bool DataPacketLobby::AllocateMoreMomery()
{
    int newCapacity = m_capacity * 2;
    unsigned char *newMessageBody = new unsigned char[newCapacity];
    if (!newMessageBody)
        return false;

    XP_API_MEMSET(newMessageBody, 0, newCapacity);
    XP_API_MEMCPY(newMessageBody, m_messageBody, m_offset);
    if (m_messageBody) {
        delete m_messageBody;
        m_messageBody = 0;
    }
    m_messageBody = newMessageBody;
    m_capacity = newCapacity;
    return true;
}

DataPacketLobby::DataPacketLobby()
{
    m_ip = 0;
    m_port = 0;
    m_messageLen = 0;
    m_offset = 2; // room for the length
    m_nextPacket = 0;
    m_dataType = 1;
    m_capacity = 0x1000;
    m_messageBody = new unsigned char[0x1000];
    XP_API_MEMSET(m_messageBody, 0, m_capacity);
}

bool DataPacketLobby::addByte(unsigned char value)
{
    if (m_offset + 1 > m_capacity && !AllocateMoreMomery())
        return false;
    m_messageBody[m_offset++] = value;
    return true;
}

void DataPacketLobby::addPacket(DataPacket *packet)
{
    int length = packet->getMessageLen();
    if (length + m_offset > m_capacity && !AllocateMoreMomery())
        return XP_DEBUG_OUT("addPacket failed : memory leak\n");
    m_messageBody[m_offset++] = (length & 0xff00) >> 8;
    m_messageBody[m_offset++] = length;
    XP_API_MEMCPY(m_messageBody + m_offset, packet->getMessageBody(), length);
    m_offset += length;
}

bool DataPacketLobby::addShortLenString(const char *string, short length)
{
    if (string && length != 0) {
        if (length + m_offset <= m_capacity || AllocateMoreMomery()) {
            m_messageBody[m_offset++] = (length & 0xff00) >> 8;
            m_messageBody[m_offset++] = length;
            XP_API_MEMCPY(m_messageBody + m_offset, string, length);
            m_offset += length;
            return true;
        }
    }
    return false;
}

bool DataPacketLobby::addQueryString(const char *string, short length)
{
    if (string && length != 0) {
        if (length + m_offset <= m_capacity || AllocateMoreMomery()) {
            XP_API_MEMCPY(m_messageBody + m_offset, string, length);
            m_offset += length;
            return true;
        }
    }
    return false;
}

bool DataPacketLobby::addBlob(char *blob, short length)
{
    if (!blob || length < 0)
        length = 0;
    if (static_cast<int>(length + sizeof(length)) + m_offset <= m_capacity || AllocateMoreMomery()) {
        addShort(length);
        if (length > 0) {
            XP_API_MEMCPY(m_messageBody + m_offset, blob, length);
            m_offset += length;
        }
        return true;
    }
    return false;
}

bool DataPacketLobby::addFloat(float value)
{
    if (m_offset + 4 > m_capacity && !AllocateMoreMomery())
        return false;
    const unsigned char *bytes = reinterpret_cast<const unsigned char *>(&value);
    m_messageBody[m_offset++] = bytes[0];
    m_messageBody[m_offset++] = bytes[1];
    m_messageBody[m_offset++] = bytes[2];
    m_messageBody[m_offset++] = bytes[3];
    return true;
}

bool DataPacketLobby::addInt(int value)
{
    if (m_offset + 4 > m_capacity && !AllocateMoreMomery())
        return false;
    m_messageBody[m_offset++] = static_cast<unsigned int>(value) >> 24;
    m_messageBody[m_offset++] = static_cast<unsigned int>(value) >> 16;
    m_messageBody[m_offset++] = (value & 0xff00) >> 8;
    m_messageBody[m_offset++] = value;
    return true;
}

bool DataPacketLobby::addShort(short value)
{
    if (m_offset + 2 > m_capacity && !AllocateMoreMomery())
        return false;
    m_messageBody[m_offset++] = (value & 0xff00) >> 8;
    m_messageBody[m_offset++] = value;
    return true;
}

DataPacketLobby::~DataPacketLobby()
{
    if (m_ip) {
        delete m_ip;
        m_ip = 0;
    }
    if (m_messageBody) {
        delete m_messageBody;
        m_messageBody = 0;
    }
}

void DataPacketLobby::getPacket(DataPacket *&packet)
{
    packet = new DataPacketLobby();
    short length = m_messageBody[m_offset++] << 8;
    length |= m_messageBody[m_offset++];
    packet->setMessageBody(m_messageBody + m_offset, length);
    m_offset += length;
}

DEFINED_IN_HEADER(bool DataPacketLobby::addByteLenString(const char *, unsigned char) { return false; })
DEFINED_IN_HEADER(bool DataPacketLobby::getByteLenString(char *&, unsigned char &) { return false; })
DEFINED_IN_HEADER(bool DataPacketLobby::addByteLenWideString(const wchar_t *, unsigned char) { return false; })
DEFINED_IN_HEADER(bool DataPacketLobby::getByteLenWideString(wchar_t *&, unsigned char &) { return false; })
DEFINED_IN_HEADER(bool DataPacketLobby::addShortLenWideString(const wchar_t *, unsigned char) { return false; })
DEFINED_IN_HEADER(bool DataPacketLobby::getShortLenWideString(wchar_t *&, unsigned char &) { return false; })
