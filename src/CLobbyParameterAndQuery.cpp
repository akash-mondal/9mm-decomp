#include "game/CLobbyParameterAndQuery.h"

extern "C" {
unsigned int XP_API_STRLEN(const char *text);
void XP_API_MEMCPY(void *destination, const void *source, unsigned int size);
void XP_API_MEMSET(void *destination, int value, unsigned int size);
char *XP_API_ITOA(int value, char *string, int radix);
}

void CLobbyParameterAndQuery::AddQueryMaxPlayerCount(compareOptT option, int count)
{
    m_unk_40 = option;
    m_unk_44 = count;
}

int CLobbyParameterAndQuery::AddQueryCondition(int index, compareOptT option, int value)
{
    char valueString[32] = {0};
    AddQueryCondition(index, option, XP_API_ITOA(value, valueString, 10));
    return 0;
}

void CLobbyParameterAndQuery::AddQueryCondition(int index, compareOptT option, char *value)
{
    unsigned int length;

    if (index > m_unk_4 - 1)
        return;
    if (index < 0)
        return;
    if (value == 0)
        return;

    length = XP_API_STRLEN(value);
    if (m_unk_14[index])
    {
        delete m_unk_14[index];
        m_unk_14[index] = 0;
    }

    m_unk_14[index] = new char[length + 5];
    XP_API_MEMSET(m_unk_14[index], 0, length + 5);
    m_unk_18[index] = length + 4;
    m_unk_14[index][0] = (char)index;
    m_unk_14[index][1] = (char)option;
    m_unk_14[index][2] = static_cast<char>((length & 0xff00) >> 8);
    m_unk_14[index][3] = static_cast<char>(length & 0xff);
    XP_API_MEMCPY(m_unk_14[index] + 4, value, length);
}

void CLobbyParameterAndQuery::SetParameterValue(int index, char *value)
{
    unsigned int length;

    if (index > m_unk_4 - 1)
        return;
    if (index < 0)
        return;
    if (value == 0)
        return;

    length = XP_API_STRLEN(value);
    if (m_unk_14[index])
    {
        delete m_unk_14[index];
        m_unk_14[index] = 0;
    }

    m_unk_14[index] = new char[length + 5];
    XP_API_MEMSET(m_unk_14[index], 0, length + 5);
    m_unk_18[index] = length + 4;
    m_unk_14[index][0] = (char)index;
    m_unk_14[index][1] = (char)m_unk_8[index];
    m_unk_14[index][2] = static_cast<char>((length & 0xff00) >> 8);
    m_unk_14[index][3] = static_cast<char>(length & 0xff);
    XP_API_MEMCPY(m_unk_14[index] + 4, value, length);
}

CLobbyParameterAndQuery::~CLobbyParameterAndQuery()
{
    for (int index = 0; index < m_unk_4; index++)
    {
        if (m_unk_14[index])
        {
            delete m_unk_14[index];
            m_unk_14[index] = 0;
        }
    }

    if (m_unk_14)
    {
        delete m_unk_14;
        m_unk_14 = 0;
    }
}
