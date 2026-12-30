#include "game/CMemoryStream.h"
#include "glitch/core/vector3d.h"
#include "functions.h"
#include "globals.h"

#pragma clang optimize off
#pragma clang optimize on

void CMemoryStream::WriteBlockStart()
{
    m_unk_10.push_back(m_unk_C);
    Write(static_cast<short>(-1));
}

void CMemoryStream::WriteInt(int value)
{
    if (!AssureAddSize(4))
        return;

    unsigned int bits = static_cast<unsigned int>(value);
    char *data = m_unk_0 + m_unk_C;
    data[0] = static_cast<char>(bits >> 24);
    data[1] = static_cast<char>(bits >> 16);
    data[2] = static_cast<char>(bits >> 8);
    data[3] = static_cast<char>(bits);
    m_unk_C += 4;
    if (m_unk_C > m_unk_8)
        m_unk_8 = m_unk_C;
}

void CMemoryStream::WriteFloat(float value)
{
    if (!AssureAddSize(4))
        return;

    union FloatBits
    {
        float value;
        unsigned int bits;
    };

    FloatBits converter;
    converter.value = value;
    unsigned int bits = converter.bits;
    char *data = m_unk_0 + m_unk_C;
    data[0] = static_cast<char>(bits >> 24);
    data[1] = static_cast<char>(bits >> 16);
    data[2] = static_cast<char>(bits >> 8);
    data[3] = static_cast<char>(bits);
    m_unk_C += 4;
    if (m_unk_C > m_unk_8)
        m_unk_8 = m_unk_C;
}

void CMemoryStream::Write(float value)
{
    if (!AssureAddSize(4))
        return;

    union FloatBits
    {
        float value;
        unsigned int bits;
    };

    FloatBits converter;
    converter.value = value;
    unsigned int bits = converter.bits;
    char *data = m_unk_0 + m_unk_C;
    data[0] = static_cast<char>(bits >> 24);
    data[1] = static_cast<char>(bits >> 16);
    data[2] = static_cast<char>(bits >> 8);
    data[3] = static_cast<char>(bits);
    m_unk_C += 4;
    if (m_unk_C > m_unk_8)
        m_unk_8 = m_unk_C;
}

void CMemoryStream::Write(const glitch::core::vector3df &value)
{
    WriteFloat(value.X);
    WriteFloat(value.Y);
    WriteFloat(value.Z);
}

void CMemoryStream::Write(int value)
{
    if (!AssureAddSize(4))
        return;

    unsigned int bits = static_cast<unsigned int>(value);
    char *data = m_unk_0 + m_unk_C;
    data[0] = static_cast<char>(bits >> 24);
    data[1] = static_cast<char>(bits >> 16);
    data[2] = static_cast<char>(bits >> 8);
    data[3] = static_cast<char>(bits);
    m_unk_C += 4;
    if (m_unk_C > m_unk_8)
        m_unk_8 = m_unk_C;
}

void CMemoryStream::Write(short value)
{
    if (!AssureAddSize(2))
        return;

    unsigned short bits = static_cast<unsigned short>(value);
    char *data = m_unk_0 + m_unk_C;
    data[0] = static_cast<char>(bits >> 8);
    data[1] = static_cast<char>(bits);
    m_unk_C += 2;
    if (m_unk_C > m_unk_8)
        m_unk_8 = m_unk_C;
}

void CMemoryStream::Write(unsigned short value)
{
    if (!AssureAddSize(2)) {
        return;
    }
    int number = m_unk_C;
    m_unk_0[number] = static_cast<char>(value >> 8);
    m_unk_0[number + 1] = static_cast<char>(value);
    number += 2;
    m_unk_C = number;
    if (number > m_unk_8) {
        m_unk_8 = number;
    }
}

void CMemoryStream::WriteString(const char *string)
{
    int size = static_cast<short>(strlen(string) + 1);
    if (!AssureAddSize(size))
        return;

    memcpy(m_unk_0 + m_unk_C, string, size);
    m_unk_C += size;
    if (m_unk_C > m_unk_8)
        m_unk_8 = m_unk_C;
}

void CMemoryStream::WriteData(const void *data, int size)
{
    if (!AssureAddSize(size))
        return;

    memcpy(m_unk_0 + m_unk_C, data, size);
    m_unk_C += size;
    if (m_unk_C > m_unk_8)
        m_unk_8 = m_unk_C;
}

bool CMemoryStream::AssureAddSize(int size)
{
    if (!m_unk_0)
        printf("assert %s failed(%d) %s\n", "m_stream", 56,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Memory/MemoryStream.cpp");

    if (!m_unk_4)
        return false;

    int requiredSize = m_unk_C + size;
    if (static_cast<int>(m_unk_4) < requiredSize)
    {
        char *oldData = m_unk_0;
        int newCapacity = requiredSize * 2;
        char *newData = new char[newCapacity];
        m_unk_0 = newData;
        memcpy(newData, oldData, m_unk_4);
        m_unk_4 = newCapacity;
        if (oldData)
            delete[] oldData;
    }

    return true;
}

CMemoryStream::CMemoryStream(int size)
{
    m_unk_4 = size;
    m_unk_8 = 0;
    m_unk_C = 0;
    m_unk_0 = new char[size];
}

const char *CMemoryStream::ReadString()
{
    int number = m_unk_C;
    char *text = m_unk_0;
    m_unk_C = number + 1 + strlen(&text[number]);
    return &text[number];
}
