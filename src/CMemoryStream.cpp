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
    int start = pos;
    char *data = m_unk_0;
    unsigned int value = static_cast<unsigned char>(data[pos]) << 8;
    m_unk_C = ++pos;
    value |= static_cast<unsigned char>(data[pos]);
    m_unk_C = start + 2;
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
        printf("assert %s failed(%d) %s\n", "m_length - m_pos >= sizeof(int)", 0x143, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Memory/MemoryStream.cpp");
    }
    const int pos = m_unk_C;
    value = static_cast<unsigned char>(m_unk_0[pos]) << 24;
    m_unk_C = pos + 1;
    value |= static_cast<unsigned char>(m_unk_0[m_unk_C]) << 16;
    m_unk_C = pos + 2;
    value |= static_cast<unsigned char>(m_unk_0[m_unk_C]) << 8;
    m_unk_C = pos + 3;
    value |= static_cast<unsigned char>(m_unk_0[m_unk_C]);
    m_unk_C = pos + 4;
}

void CMemoryStream::Read(unsigned short &value)
{
    if (static_cast<unsigned int>(m_unk_8 - m_unk_C) < sizeof(unsigned short)) {
        ReportAssertFailure("m_length - m_pos >= sizeof(unsigned short)", 261, kMemoryStreamSource);
    }

    unsigned int pos = m_unk_C;
    value = static_cast<unsigned short>(static_cast<unsigned char>(m_unk_0[pos]) << 8);
    m_unk_C = pos + 1;
    value |= static_cast<unsigned char>(m_unk_0[m_unk_C]);
    m_unk_C = pos + 2;
}

int CMemoryStream::ReadInt()
{
    if (static_cast<unsigned int>(m_unk_8 - m_unk_C) < sizeof(int)) {
        ReportAssertFailure("m_length - m_pos >= sizeof(int)", 289, kMemoryStreamSource);
    }

    int b0 = static_cast<unsigned char>(m_unk_0[m_unk_C++]) << 24;
    int b1 = static_cast<unsigned char>(m_unk_0[m_unk_C++]) << 16;
    int b2 = static_cast<unsigned char>(m_unk_0[m_unk_C++]) << 8;
    return b0 | b1 | b2 | static_cast<unsigned char>(m_unk_0[m_unk_C++]);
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

    int pos = m_unk_C;
    value = static_cast<short>(static_cast<unsigned char>(m_unk_0[pos]) << 8);
    m_unk_C = pos + 1;
    value |= static_cast<unsigned char>(m_unk_0[m_unk_C]);
    m_unk_C = pos + 2;
}

float CMemoryStream::ReadFloat()
{
    const int base = m_unk_C;
    const char *data = m_unk_0;
    if (static_cast<unsigned int>(m_unk_8 - m_unk_C) < sizeof(float)) {
        ReportAssertFailure("m_length - m_pos >= sizeof(float)", 355, kMemoryStreamSource);
    }

    FloatBits result;
    int pos = base;
    result.bits = static_cast<unsigned char>(data[pos]) << 24;
    m_unk_C = ++pos;
    result.bits |= static_cast<unsigned char>(data[pos]) << 16;
    m_unk_C = pos + 1;
    result.bits |= static_cast<unsigned char>(data[base + 2]) << 8;
    m_unk_C = base + 3;
    result.bits |= static_cast<unsigned char>(data[base + 3]);
    m_unk_C = base + 4;
    return result.value;
}

void CMemoryStream::Read(float &value)
{
    if (static_cast<unsigned int>(m_unk_8 - m_unk_C) < sizeof(float)) {
        ReportAssertFailure("m_length - m_pos >= sizeof(float)", 392, kMemoryStreamSource);
    }

    int *out = reinterpret_cast<int *>(&value);
    *out = static_cast<unsigned char>(m_unk_0[m_unk_C++]) << 24;
    *out |= static_cast<unsigned char>(m_unk_0[m_unk_C++]) << 16;
    *out |= static_cast<unsigned char>(m_unk_0[m_unk_C++]) << 8;
    *out |= static_cast<unsigned char>(m_unk_0[m_unk_C++]);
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


#pragma clang optimize off
#pragma clang optimize on

const char *CMemoryStream::ReadString()
{
    int number = m_unk_C;
    char *text = m_unk_0;
    m_unk_C = number + 1 + strlen(&text[number]);
    return &text[number];
}

void CMemoryStream::WriteBlockStart()
{
    m_unk_10.push_back(m_unk_C);
    Write(static_cast<short>(-1));
}

void CMemoryStream::Write(int value)
{
    if (!AssureAddSize(4))
        return;

    int pos = m_unk_C;
    m_unk_0[pos] = static_cast<char>(value >> 24);
    m_unk_0[pos + 1] = static_cast<char>(value >> 16);
    m_unk_0[pos + 2] = static_cast<char>(value >> 8);
    m_unk_0[pos + 3] = static_cast<char>(value);
    m_unk_C = pos + 4;
    if (m_unk_C > m_unk_8)
        m_unk_8 = m_unk_C;
}

void CMemoryStream::Write(short value)
{
    if (!AssureAddSize(2))
        return;

    int pos = m_unk_C;
    m_unk_0[pos] = static_cast<char>(value >> 8);
    m_unk_0[pos + 1] = static_cast<char>(value);
    m_unk_C = pos + 2;
    if (m_unk_C > m_unk_8)
        m_unk_8 = m_unk_C;
}

void CMemoryStream::WriteInt(int value)
{
    if (!AssureAddSize(4))
        return;

    int pos = m_unk_C;
    m_unk_0[pos] = static_cast<char>(value >> 24);
    m_unk_0[pos + 1] = static_cast<char>(value >> 16);
    m_unk_0[pos + 2] = static_cast<char>(value >> 8);
    m_unk_0[pos + 3] = static_cast<char>(value);
    m_unk_C = pos + 4;
    if (m_unk_C > m_unk_8)
        m_unk_8 = m_unk_C;
}

void CMemoryStream::Write(const glitch::core::vector3df &value)
{
    WriteFloat(value.X);
    WriteFloat(value.Y);
    WriteFloat(value.Z);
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

void CMemoryStream::WriteFloat(float value)
{
    if (!AssureAddSize(4))
        return;

    int pos = m_unk_C;
    m_unk_0[pos] = static_cast<char>((*reinterpret_cast<int *>(&value)) >> 24);
    m_unk_0[pos + 1] = static_cast<char>((*reinterpret_cast<int *>(&value)) >> 16);
    m_unk_0[pos + 2] = static_cast<char>((*reinterpret_cast<int *>(&value)) >> 8);
    m_unk_0[pos + 3] = static_cast<char>(*reinterpret_cast<int *>(&value));
    m_unk_C = pos + 4;
    if (m_unk_C > m_unk_8)
        m_unk_8 = m_unk_C;
}

void CMemoryStream::Write(float value)
{
    if (!AssureAddSize(4))
        return;

    int pos = m_unk_C;
    m_unk_0[pos] = static_cast<char>((*reinterpret_cast<int *>(&value)) >> 24);
    m_unk_0[pos + 1] = static_cast<char>((*reinterpret_cast<int *>(&value)) >> 16);
    m_unk_0[pos + 2] = static_cast<char>((*reinterpret_cast<int *>(&value)) >> 8);
    m_unk_0[pos + 3] = static_cast<char>(*reinterpret_cast<int *>(&value));
    m_unk_C = pos + 4;
    if (m_unk_C > m_unk_8)
        m_unk_8 = m_unk_C;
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

    const int capacity = static_cast<int>(m_unk_4);
    int requiredSize = m_unk_C + size;
    if (requiredSize > capacity)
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


namespace {


}

glitch::core::stringc &fn_00443cde(
    glitch::core::stringc &value, const char *data, unsigned long length);

#pragma clang optimize off
#pragma clang optimize on
#pragma clang optimize off
#pragma clang optimize on
#pragma clang optimize off
#pragma clang optimize on

void CMemoryStream::WriteBlockEnd()
{
    int blockStart = m_unk_10.back();
    m_unk_10.pop_back();
    int endPosition = m_unk_C;
    if (blockStart > m_unk_8)
        ReportAssertFailure("pos <= m_length", 25, "../../src/IO/Memory/MemoryStream.h");

    m_unk_C = blockStart;
    Write(static_cast<short>(endPosition - blockStart - 2));
    if (endPosition > m_unk_8)
        ReportAssertFailure("pos <= m_length", 25, "../../src/IO/Memory/MemoryStream.h");

    m_unk_C = endPosition;
    if (AssureAddSize(1)) {
        int pos = m_unk_C;
        m_unk_0[pos] = 'U';
        m_unk_C = pos + 1;
        if (m_unk_C > m_unk_8)
            m_unk_8 = m_unk_C;
    }
}

void CMemoryStream::Read(std::vector<int> &values)
{
    int count = ReadInt();
    values.resize(count, 0);
    for (int index = 0; index < count; ++index)
        Read(values[index]);
}

void CMemoryStream::SkipBlock()
{
    short blockSize;
    Read(blockSize);
    m_unk_C += static_cast<unsigned short>(blockSize);
    if (m_unk_8 < m_unk_C)
        ReportAssertFailure("m_pos <= m_length", 26, "../../src/IO/Memory/MemoryStream.h");

    ReadBlockEnd();
}

void CMemoryStream::ReadBlockEnd()
{
    if (m_unk_8 == m_unk_C)
        ReportAssertFailure("m_length - m_pos >= sizeof(char)", 156, kMemoryStreamSource);

    unsigned char blockTerm = static_cast<unsigned char>(m_unk_0[m_unk_C]);
    ++m_unk_C;
    if (blockTerm != 0x55)
        ReportAssertFailure("blockTerm == 0x55", 588, kMemoryStreamSource);
}

void CMemoryStream::ReadString(glitch::core::stringc &value)
{
    short length = static_cast<short>(ReadShort());
    if (m_unk_C + length > m_unk_8)
        ReportAssertFailure("m_pos + length <= m_length", 431, kMemoryStreamSource);

    value.assign("");
    if (length > 0) {
        fn_00443cde(value, &m_unk_0[m_unk_C], static_cast<unsigned long>(length));
        m_unk_C += length;
    }
}

CMemoryStream::CMemoryStream(const void *data, unsigned int length, bool ownData)
{
    unsigned int ownedLength = 0;
    if (ownData)
        ownedLength = length;
    m_unk_4 = ownedLength;
    m_unk_8 = length;
    m_unk_C = 0;
    m_unk_0 = const_cast<char *>(static_cast<const char *>(data));
}

void CMemoryStream::Read(bool &value)
{
    if (m_unk_8 == m_unk_C)
        ReportAssertFailure("m_length - m_pos >= sizeof(bool)", 93, kMemoryStreamSource);

    bool result = m_unk_0[m_unk_C] != '\0';
    ++m_unk_C;
    value = result;
}

void CMemoryStream::Write(unsigned char value)
{
    if (AssureAddSize(1)) {
        int i = m_unk_C;
        m_unk_0[i] = value;
        i += 1;
        m_unk_C = i;
        if (m_unk_8 < i) {
            m_unk_8 = i;
        }
    }
}

CMemoryStream::~CMemoryStream()
{
    if (m_unk_4 != 0 && m_unk_0 != NULL)
        delete[] m_unk_0;
}

void CMemoryStream::WriteBool(bool enabled)
{
    if (AssureAddSize(1)) {
        int i = m_unk_C;
        m_unk_0[i] = enabled;
        i += 1;
        m_unk_C = i;
        if (m_unk_8 < i) {
            m_unk_8 = i;
        }
    }
}

void CMemoryStream::WriteChar(char a_character)
{
    if (AssureAddSize(1)) {
        int i = m_unk_C;
        m_unk_0[i] = a_character;
        i += 1;
        m_unk_C = i;
        if (m_unk_8 < i) {
            m_unk_8 = i;
        }
    }
}

void CMemoryStream::Write(const std::vector<int> &values)
{
    WriteInt(static_cast<int>(values.size()));
    for (int index = 0; values.size() > index; ++index)
        Write(values[index]);
}

void CMemoryStream::WriteShort(short value)
{
    if (!AssureAddSize(2))
        return;

    int pos = m_unk_C;
    m_unk_0[pos] = static_cast<char>(value >> 8);
    m_unk_0[pos + 1] = static_cast<char>(value);
    m_unk_C = pos + 2;
    if (m_unk_C > m_unk_8)
        m_unk_8 = m_unk_C;
}


void CMemoryStream::Write(bool value)
{
    if (!AssureAddSize(1))
        return;

    int position = m_unk_C;
    m_unk_0[position] = static_cast<char>(value);
    ++position;
    m_unk_C = position;
    if (position > m_unk_8)
        m_unk_8 = position;
}
