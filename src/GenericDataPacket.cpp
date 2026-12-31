#include "game/GamePacket.h"
#include "functions.h"
#include "globals.h"
#include "game/UDPPacket.h"
#include "game/GenericDataPacket.h"

enum { MAX_PACKET_SIZE = 2036 };

namespace {

union FloatBits {
    float value;
    unsigned int bits;
};

}

DEFINED_IN_HEADER(GamePacket::~GamePacket() {})

DEFINED_IN_HEADER(UDPPacket::~UDPPacket() {})

UDPPacket::UDPPacket(unsigned char *message, int length)
{
    m_messageBody = message;
    m_messageLen = length;
    m_unk_8 = 13;
    m_unk_10 = false;
    m_isPacketError = false;
    if (length > 2048)
        m_isPacketError = true;
}

UDPPacket::UDPPacket(int length)
{
    m_messageBody = new unsigned char[length];
    memset(m_messageBody, 0, length);
    m_unk_8 = 0xd;
    m_messageLen = length;
    m_unk_10 = true;
    m_isPacketError = false;
    if (length > 0x800)
        m_isPacketError = true;
}

GenericDataPacket::~GenericDataPacket()
{
    *reinterpret_cast<void **>(this) = reinterpret_cast<void *>(0x51e948);

    if (m_unk_10) {
        if (m_messageBody) {
            delete[] m_messageBody;
            m_messageBody = nullptr;
        }
    } else {
        m_messageBody = nullptr;
    }

    m_unk_8 = 0;
    m_messageLen = 0;
    m_unk_10 = false;
    m_isPacketError = false;
}

bool GenericDataPacket::addFloat16(float value)
{
    FloatBits input;
    input.value = value;

    unsigned int sign = input.bits & 0x80000000U;
    unsigned int magnitudeBits = input.bits ^ sign;
    FloatBits magnitude;
    magnitude.bits = magnitudeBits;
    unsigned int smallMask = -static_cast<unsigned int>(magnitudeBits <= 0x387fffffU);
    unsigned int converted = static_cast<unsigned int>(magnitude.value * 137438953472.0f);
    unsigned int encoded = (smallMask & (converted ^ magnitudeBits)) ^ magnitudeBits;

    unsigned int firstRangeMask = -static_cast<unsigned int>(
        encoded >= 0x477fe001U && encoded <= 0x7f7fffffU);
    encoded = (firstRangeMask & (encoded ^ 0x7f800000U)) ^ encoded;

    unsigned int secondRangeMask = -static_cast<unsigned int>(
        encoded >= 0x7f800001U && encoded <= 0x7f801fffU);
    encoded = (secondRangeMask & (encoded ^ 0x7f802000U)) ^ encoded;

    encoded >>= 13;
    unsigned int firstShiftMask = -static_cast<unsigned int>(encoded > 0x23bffU);
    encoded = (firstShiftMask & ((encoded - 0x1c000U) ^ encoded)) ^ encoded;
    unsigned int secondShiftMask = -static_cast<unsigned int>(encoded > 0x3ffU);
    encoded = (secondShiftMask & ((encoded - 0x1c000U) ^ encoded)) ^ encoded;

    unsigned short half = static_cast<unsigned short>((sign >> 16) | encoded);
    return addShort(half);
}

bool GenericDataPacket::addShort(unsigned short value)
{
    int offset = m_unk_8;
    if (offset >= m_messageLen || m_messageLen < offset + 2) {
        m_isPacketError = true;
        printf("assert %s failed(%d) %s\n", "false", 0x8e,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Network/CDataPacket.cpp");
        return false;
    }

    m_messageBody[offset] = static_cast<unsigned char>((value & 0xff00) >> 8);
    m_messageBody[offset + 1] = static_cast<unsigned char>(value);
    m_unk_8 = offset + 2;
    return m_isPacketError;
}

float GenericDataPacket::getFloat16()
{
    unsigned short encoded = getShort();
    unsigned int sign = (encoded & 0x8000U) << 16;
    unsigned int half = encoded & 0x7fffU;

    if (half > 0x3ffU)
        half += 0x1c000U;
    if (half > 0x23bffU)
        half += 0x1c000U;

    unsigned int resultBits;
    if (half <= 0x3ffU) {
        FloatBits subnormal;
        subnormal.value = static_cast<float>(half) * 5.9604644775390625e-08f;
        resultBits = subnormal.bits;
    } else {
        resultBits = half << 13;
    }

    FloatBits result;
    result.bits = resultBits | sign;
    return result.value;
}

unsigned short GenericDataPacket::getShort()
{
    int offset = m_unk_8;
    if (offset > m_messageLen - 2) {
        m_isPacketError = true;
        printf("assert %s failed(%d) %s\n", "false", 0x9f,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Network/CDataPacket.cpp");
        return 0;
    }

    unsigned short value = static_cast<unsigned short>(m_messageBody[offset]) << 8;
    value |= m_messageBody[offset + 1];
    m_unk_8 = offset + 2;
    return value;
}

bool GenericDataPacket::addBytes(unsigned char *bytes, unsigned char count)
{
    int byteCount = count;
    if (bytes == 0 || byteCount == 0 || m_messageLen < m_unk_8 + byteCount)
        m_isPacketError = true;

    memcpy(m_messageBody + m_unk_8, bytes, byteCount);
    m_unk_8 += byteCount;
    return m_isPacketError;
}

bool GenericDataPacket::getBytes(unsigned char *bytes, unsigned char count)
{
    int byteCount = count;
    if (m_unk_8 > m_messageLen - byteCount)
        m_isPacketError = true;

    memcpy(bytes, m_messageBody + m_unk_8, byteCount);
    m_unk_8 += byteCount;
    return m_isPacketError;
}

bool GenericDataPacket::isPacketError()
{
    return m_isPacketError;
}

unsigned char *GenericDataPacket::getMessageBody()
{
    return m_messageBody;
}

int GenericDataPacket::getMessageLen()
{
    return m_messageLen;
}

void GenericDataPacket::packMessage()
{
    m_messageLen = m_unk_8;
}

int GenericDataPacket::getInt()
{
    int offset = m_unk_8;
    if (offset > m_messageLen - 4)
        m_isPacketError = true;

    unsigned int value = static_cast<unsigned int>(m_messageBody[offset]) << 24;
    value |= static_cast<unsigned int>(m_messageBody[offset + 1]) << 16;
    value |= static_cast<unsigned int>(m_messageBody[offset + 2]) << 8;
    value |= static_cast<unsigned int>(m_messageBody[offset + 3]);
    m_unk_8 = offset + 4;
    return static_cast<int>(value);
}

bool GenericDataPacket::addInt(int value)
{
    int offset = m_unk_8;
    if (offset >= m_messageLen || m_messageLen < offset + 4)
        m_isPacketError = true;

    unsigned int unsignedValue = static_cast<unsigned int>(value);
    m_messageBody[offset] = static_cast<unsigned char>(unsignedValue >> 24);
    m_messageBody[offset + 1] = static_cast<unsigned char>(unsignedValue >> 16);
    m_messageBody[offset + 2] = static_cast<unsigned char>(unsignedValue >> 8);
    m_messageBody[offset + 3] = static_cast<unsigned char>(unsignedValue);
    m_unk_8 = offset + 4;
    return m_isPacketError;
}

unsigned char GenericDataPacket::getByte()
{
    if (m_unk_8 >= m_messageLen)
        m_isPacketError = true;
    return m_messageBody[m_unk_8++];
}

void GenericDataPacket::addByte(unsigned char value)
{
    int offset = m_unk_8;
    if (offset >= m_messageLen)
        m_isPacketError = true;

    m_messageBody[offset] = value;
    m_unk_8 = offset + 1;
}

GamePacket::GamePacket(unsigned char *messageBody, int messageLen)
{
    m_messageBody = messageBody;
    m_messageLen = messageLen;
    m_unk_8 = 0;
    m_unk_10 = false;
    m_isPacketError = false;
    if (messageLen >= MAX_PACKET_SIZE)
        m_isPacketError = true;
}
