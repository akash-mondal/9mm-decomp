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
    unsigned int smallMask = -static_cast<unsigned int>(static_cast<int>(magnitudeBits) <= 0x387fffff);
    unsigned int converted = static_cast<unsigned int>(static_cast<int>(magnitude.value * 137438953472.0f));
    unsigned int encoded = (smallMask & (converted ^ magnitudeBits)) ^ magnitudeBits;

    unsigned int firstRangeMask = -static_cast<unsigned int>(
        encoded >= 0x477fe001U && encoded <= 0x7f7fffffU);
    encoded = (firstRangeMask & (encoded ^ 0x7f800000U)) ^ encoded;

    unsigned int secondRangeMask = -static_cast<unsigned int>(
        encoded >= 0x7f800001U && encoded <= 0x7f801fffU);
    encoded = (secondRangeMask & (encoded ^ 0x7f802000U)) ^ encoded;

    encoded >>= 13;
    unsigned int firstShiftMask = -static_cast<unsigned int>(static_cast<int>(encoded) > 0x23bff);
    encoded = (firstShiftMask & ((encoded - 0x1c000U) ^ encoded)) ^ encoded;
    unsigned int secondShiftMask = -static_cast<unsigned int>(static_cast<int>(encoded) > 0x3ff);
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

static inline int selectHalf(bool cond, int a, int b)
{
    return b ^ (-static_cast<int>(cond) & (a ^ b));
}

float GenericDataPacket::getFloat16()
{
    unsigned short encoded = getShort();
    unsigned int signBit = encoded & 0x8000U;
    int half = (encoded ^ signBit) & 0x7fffU;

    half = selectHalf(half > 0x3ff, half + 0x1c000, half);
    half = selectHalf(half > 0x23bff, half + 0x1c000, half);

    FloatBits subnormal;
    subnormal.bits = 0x33800000;
    subnormal.value = static_cast<float>(half) * subnormal.value;
    int shifted = half << 13;
    unsigned int resultBits = shifted ^ (-(half <= 0x3ff) & (subnormal.bits ^ shifted));

    FloatBits result;
    result.bits = resultBits | (signBit << 16);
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
    m_unk_8 = offset + 1;
    value |= m_messageBody[offset + 1];
    m_unk_8 = offset + 2;
    return value;
}

bool GenericDataPacket::addBytes(unsigned char *bytes, unsigned char count)
{
    if (bytes == 0 || count == 0 || m_unk_8 + count > m_messageLen)
        m_isPacketError = true;

    memcpy(m_messageBody + m_unk_8, bytes, count);
    m_unk_8 += count;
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
    if (m_unk_8 > m_messageLen - 4)
        m_isPacketError = true;

    unsigned int value = static_cast<unsigned int>(m_messageBody[m_unk_8++]) << 24;
    value |= static_cast<unsigned int>(m_messageBody[m_unk_8++]) << 16;
    value |= static_cast<unsigned int>(m_messageBody[m_unk_8++]) << 8;
    value |= static_cast<unsigned int>(m_messageBody[m_unk_8++]);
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
    m_messageBody[offset + 2] = static_cast<unsigned char>((unsignedValue & 0xff00) >> 8);
    m_messageBody[offset + 3] = static_cast<unsigned char>(unsignedValue);
    m_unk_8 += 4;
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
