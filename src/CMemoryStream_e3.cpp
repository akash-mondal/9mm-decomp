#include "game/CMemoryStream.h"
#include "functions.h"
#include "globals.h"

namespace {

const char kMemoryStreamSource[] =
    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Memory/MemoryStream.cpp";

void ReportAssertFailure(const char *condition, int line, const char *source)
{
    printf("assert %s failed(%d) %s\n", condition, line, source);
}

}

glitch::core::stringc &fn_00443cde(
    glitch::core::stringc &value, const char *data, unsigned long length);

void CMemoryStream::WriteShort(short value)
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
        m_unk_0[m_unk_C] = 'U';
        ++m_unk_C;
        if (m_unk_C > m_unk_8)
            m_unk_8 = m_unk_C;
    }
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

void CMemoryStream::Read(std::vector<int> &values)
{
    int count = ReadInt();
    values.resize(count, 0);
    for (int index = 0; index < count; ++index)
        Read(values[index]);
}

void CMemoryStream::Read(bool &value)
{
    if (m_unk_8 == m_unk_C)
        ReportAssertFailure("m_length - m_pos >= sizeof(bool)", 93, kMemoryStreamSource);

    bool result = m_unk_0[m_unk_C] != '\0';
    ++m_unk_C;
    value = result;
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
    for (unsigned int index = 0; index < values.size(); ++index)
        Write(values[index]);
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
