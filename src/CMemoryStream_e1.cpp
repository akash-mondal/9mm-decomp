#include "game/CMemoryStream.h"
#include "glitch/core/vector3d.h"
#include "functions.h"
#include "globals.h"

namespace {

union FloatBits {
    float value;
    unsigned int bits;
};

const char kMemoryStreamSource[] =
    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Memory/MemoryStream.cpp";

void ReportAssertFailure(const char *condition, int line, const char *source)
{
    printf("assert %s failed(%d) %s\n", condition, line, source);
}

}

void CMemoryStream::ReadData(void *output, int length)
{
    if (m_unk_C + length > m_unk_8)
        ReportAssertFailure("m_pos + length <= m_length", 647, kMemoryStreamSource);

    memcpy(output, &m_unk_0[m_unk_C], length);
    m_unk_C += length;
}

bool CMemoryStream::ReadBool()
{
    if (m_unk_8 == m_unk_C)
        ReportAssertFailure("m_length - m_pos >= sizeof(bool)", 93, kMemoryStreamSource);

    return m_unk_0[m_unk_C++] != '\0';
}

char CMemoryStream::ReadChar()
{
    if (m_unk_8 == m_unk_C)
        ReportAssertFailure("m_length - m_pos >= sizeof(char)", 130, kMemoryStreamSource);

    char result = m_unk_0[m_unk_C];
    m_unk_C++;
    return result;
}

void CMemoryStream::Read(unsigned char &value)
{
    if (m_unk_8 == m_unk_C) {
        printf("assert %s failed(%d) %s\n", "m_length - m_pos >= sizeof(unsigned char)", 0xb4, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Memory/MemoryStream.cpp");
    }
    int number = m_unk_C;
    value = m_unk_0[number];
    m_unk_C = number + 1;
}

int CMemoryStream::ReadShort()
{
    if (static_cast<unsigned int>(m_unk_8 - m_unk_C) < sizeof(short)) {
        ReportAssertFailure("m_length - m_pos >= sizeof(short)", 205, kMemoryStreamSource);
    }

    int pos = m_unk_C;
    char *data = m_unk_0;
    unsigned short value = static_cast<unsigned short>(static_cast<unsigned char>(data[pos]) << 8);
    m_unk_C = pos + 1;
    value |= static_cast<unsigned char>(data[pos + 1]);
    m_unk_C = pos + 2;
    return static_cast<short>(value);
}

int CMemoryStream::ReadBlockStart()
{
    short value;
    Read(value);
    return static_cast<unsigned short>(value);
}

void CMemoryStream::Read(int &value)
{
    if (static_cast<unsigned int>(m_unk_8 - m_unk_C) < sizeof(int)) {
        ReportAssertFailure("m_length - m_pos >= sizeof(int)", 323, kMemoryStreamSource);
    }

    int b0 = static_cast<unsigned char>(m_unk_0[m_unk_C++]) << 24;
    int b1 = static_cast<unsigned char>(m_unk_0[m_unk_C++]) << 16;
    int b2 = static_cast<unsigned char>(m_unk_0[m_unk_C++]) << 8;
    int b3 = static_cast<unsigned char>(m_unk_0[m_unk_C++]);
    value = b0 | b1 | b2 | b3;
}

void CMemoryStream::Read(unsigned short &value)
{
    if (static_cast<unsigned int>(m_unk_8 - m_unk_C) < sizeof(unsigned short)) {
        ReportAssertFailure("m_length - m_pos >= sizeof(unsigned short)", 261, kMemoryStreamSource);
    }

    unsigned int b0 = static_cast<unsigned char>(m_unk_0[m_unk_C++]) << 8;
    unsigned int b1 = static_cast<unsigned char>(m_unk_0[m_unk_C++]);
    value = static_cast<unsigned short>(b0 | b1);
}

int CMemoryStream::ReadInt()
{
    if (static_cast<unsigned int>(m_unk_8 - m_unk_C) < sizeof(int)) {
        ReportAssertFailure("m_length - m_pos >= sizeof(int)", 289, kMemoryStreamSource);
    }

    int b0 = static_cast<unsigned char>(m_unk_0[m_unk_C++]) << 24;
    int b1 = static_cast<unsigned char>(m_unk_0[m_unk_C++]) << 16;
    int b2 = static_cast<unsigned char>(m_unk_0[m_unk_C++]) << 8;
    int b3 = static_cast<unsigned char>(m_unk_0[m_unk_C++]);
    return b0 | b1 | b2 | b3;
}

void CMemoryStream::Read(glitch::core::vector3df &value)
{
    value.X = ReadFloat();
    value.Y = ReadFloat();
    value.Z = ReadFloat();
}

void CMemoryStream::Read(short &value)
{
    if (static_cast<unsigned int>(m_unk_8 - m_unk_C) < sizeof(short)) {
        ReportAssertFailure("m_length - m_pos >= sizeof(short)", 235, kMemoryStreamSource);
    }

    unsigned int b0 = static_cast<unsigned char>(m_unk_0[m_unk_C++]) << 8;
    unsigned int b1 = static_cast<unsigned char>(m_unk_0[m_unk_C++]);
    value = static_cast<short>(b0 | b1);
}

float CMemoryStream::ReadFloat()
{
    if (static_cast<unsigned int>(m_unk_8 - m_unk_C) < sizeof(float)) {
        ReportAssertFailure("m_length - m_pos >= sizeof(float)", 355, kMemoryStreamSource);
    }

    int b0 = static_cast<unsigned char>(m_unk_0[m_unk_C++]) << 24;
    int b1 = static_cast<unsigned char>(m_unk_0[m_unk_C++]) << 16;
    int b2 = static_cast<unsigned char>(m_unk_0[m_unk_C++]) << 8;
    int b3 = static_cast<unsigned char>(m_unk_0[m_unk_C++]);
    FloatBits result;
    result.bits = b0 | b1 | b2 | b3;
    return result.value;
}

void CMemoryStream::Read(float &value)
{
    if (static_cast<unsigned int>(m_unk_8 - m_unk_C) < sizeof(float)) {
        ReportAssertFailure("m_length - m_pos >= sizeof(float)", 392, kMemoryStreamSource);
    }

    int b0 = static_cast<unsigned char>(m_unk_0[m_unk_C++]) << 24;
    int b1 = static_cast<unsigned char>(m_unk_0[m_unk_C++]) << 16;
    int b2 = static_cast<unsigned char>(m_unk_0[m_unk_C++]) << 8;
    int b3 = static_cast<unsigned char>(m_unk_0[m_unk_C++]);
    *reinterpret_cast<int *>(&value) = b0 | b1 | b2 | b3;
}

char *CMemoryStream::GetData(int size)
{
    if (m_unk_8 < 0)
        ReportAssertFailure("pos <= m_length", 25, "../../src/IO/Memory/MemoryStream.h");

    m_unk_C = 0;
    AssureAddSize(size);
    m_unk_8 = size;
    return m_unk_0;
}
