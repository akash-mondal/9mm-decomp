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

    bool result = m_unk_0[m_unk_C] != '\0';
    m_unk_C++;
    return result;
}

char CMemoryStream::ReadChar()
{
    if (m_unk_8 == m_unk_C)
        ReportAssertFailure("m_length - m_pos >= sizeof(char)", 130, kMemoryStreamSource);

    char result = m_unk_0[m_unk_C];
    m_unk_C++;
    return result;
}

int CMemoryStream::ReadShort()
{
    int position = m_unk_C;
    if (static_cast<unsigned int>(m_unk_8 - position) < sizeof(short)) {
        ReportAssertFailure("m_length - m_pos >= sizeof(short)", 205, kMemoryStreamSource);
        position = m_unk_C;
    }

    char *data = m_unk_0;
    unsigned short value = static_cast<unsigned short>(
        static_cast<unsigned int>(static_cast<unsigned char>(data[position])) << 8);
    m_unk_C = position + 1;
    value |= static_cast<unsigned short>(static_cast<unsigned char>(data[position + 1]));
    m_unk_C = position + 2;
    return static_cast<short>(value);
}

int CMemoryStream::ReadBlockStart()
{
    short value;
    Read(value);
    return static_cast<unsigned short>(value);
}

int CMemoryStream::ReadInt()
{
    int position = m_unk_C;
    if (static_cast<unsigned int>(m_unk_8 - position) < sizeof(int)) {
        ReportAssertFailure("m_length - m_pos >= sizeof(int)", 289, kMemoryStreamSource);
        position = m_unk_C;
    }

    char *data = m_unk_0;
    int result = static_cast<int>(static_cast<unsigned int>(static_cast<unsigned char>(data[position])) << 24);
    m_unk_C = position + 1;
    result |= static_cast<unsigned int>(static_cast<unsigned char>(data[position + 1])) << 16;
    m_unk_C = position + 2;
    result |= static_cast<unsigned int>(static_cast<unsigned char>(data[position + 2])) << 8;
    m_unk_C = position + 3;
    result |= static_cast<unsigned int>(static_cast<unsigned char>(data[position + 3]));
    m_unk_C = position + 4;
    return result;
}

float CMemoryStream::ReadFloat()
{
    int position = m_unk_C;
    if (static_cast<unsigned int>(m_unk_8 - position) < sizeof(float)) {
        ReportAssertFailure("m_length - m_pos >= sizeof(float)", 355, kMemoryStreamSource);
        position = m_unk_C;
    }

    char *data = m_unk_0;
    FloatBits result;
    result.bits = static_cast<unsigned int>(static_cast<unsigned char>(data[position])) << 24;
    m_unk_C = position + 1;
    result.bits |= static_cast<unsigned int>(static_cast<unsigned char>(data[position + 1])) << 16;
    m_unk_C = position + 2;
    result.bits |= static_cast<unsigned int>(static_cast<unsigned char>(data[position + 2])) << 8;
    m_unk_C = position + 3;
    result.bits |= static_cast<unsigned int>(static_cast<unsigned char>(data[position + 3]));
    m_unk_C = position + 4;
    return result.value;
}

void CMemoryStream::Read(float &value)
{
    int position = m_unk_C;
    if (static_cast<unsigned int>(m_unk_8 - position) < sizeof(float)) {
        ReportAssertFailure("m_length - m_pos >= sizeof(float)", 392, kMemoryStreamSource);
        position = m_unk_C;
    }

    unsigned int &bits = *reinterpret_cast<unsigned int *>(&value);
    bits = static_cast<unsigned int>(static_cast<unsigned char>(m_unk_0[position])) << 24;
    m_unk_C = position + 1;
    bits |= static_cast<unsigned int>(static_cast<unsigned char>(m_unk_0[position + 1])) << 16;
    m_unk_C = position + 2;
    bits |= static_cast<unsigned int>(static_cast<unsigned char>(m_unk_0[position + 2])) << 8;
    m_unk_C = position + 3;
    bits |= static_cast<unsigned int>(static_cast<unsigned char>(m_unk_0[position + 3]));
    m_unk_C = position + 4;
}

void CMemoryStream::Read(glitch::core::vector3df &value)
{
    value.X = ReadFloat();
    value.Y = ReadFloat();
    value.Z = ReadFloat();
}

void CMemoryStream::Read(int &value)
{
    int position = m_unk_C;
    if (static_cast<unsigned int>(m_unk_8 - position) < sizeof(int)) {
        ReportAssertFailure("m_length - m_pos >= sizeof(int)", 323, kMemoryStreamSource);
        position = m_unk_C;
    }

    value = static_cast<int>(static_cast<unsigned int>(static_cast<unsigned char>(m_unk_0[position])) << 24);
    m_unk_C = position + 1;
    value |= static_cast<unsigned int>(static_cast<unsigned char>(m_unk_0[position + 1])) << 16;
    m_unk_C = position + 2;
    value |= static_cast<unsigned int>(static_cast<unsigned char>(m_unk_0[position + 2])) << 8;
    m_unk_C = position + 3;
    value |= static_cast<unsigned int>(static_cast<unsigned char>(m_unk_0[position + 3]));
    m_unk_C = position + 4;
}

void CMemoryStream::Read(unsigned short &value)
{
    int position = m_unk_C;
    if (static_cast<unsigned int>(m_unk_8 - position) < sizeof(unsigned short)) {
        ReportAssertFailure("m_length - m_pos >= sizeof(unsigned short)", 261, kMemoryStreamSource);
        position = m_unk_C;
    }

    value = static_cast<unsigned short>(
        static_cast<unsigned int>(static_cast<unsigned char>(m_unk_0[position])) << 8);
    m_unk_C = position + 1;
    value |= static_cast<unsigned short>(static_cast<unsigned char>(m_unk_0[position + 1]));
    m_unk_C = position + 2;
}

void CMemoryStream::Read(short &value)
{
    int position = m_unk_C;
    if (static_cast<unsigned int>(m_unk_8 - position) < sizeof(short)) {
        ReportAssertFailure("m_length - m_pos >= sizeof(short)", 235, kMemoryStreamSource);
        position = m_unk_C;
    }

    value = static_cast<short>(
        static_cast<unsigned int>(static_cast<unsigned char>(m_unk_0[position])) << 8);
    m_unk_C = position + 1;
    value = static_cast<short>(
        static_cast<unsigned short>(value) | static_cast<unsigned char>(m_unk_0[position + 1]));
    m_unk_C = position + 2;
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

char *CMemoryStream::GetData(int size)
{
    if (m_unk_8 < 0)
        ReportAssertFailure("pos <= m_length", 25, "../../src/IO/Memory/MemoryStream.h");

    m_unk_C = 0;
    AssureAddSize(size);
    m_unk_8 = size;
    return m_unk_0;
}
