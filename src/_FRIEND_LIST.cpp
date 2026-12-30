// _FRIEND_LIST.cpp: from the header of the lobby
#include "game/_FRIEND_LIST.h"

#define SAFE_DELETE(object) \
    if (object) {           \
        delete object;      \
        object = 0;         \
    }

extern "C" {
void XP_API_MEMCPY(void *, const void *, int);
void XP_API_MEMSET(void *, int, unsigned int);
char *XP_API_STRCPY(char *, const char *);
int XP_API_STRLEN(const char *);
}

enum { MAX_PACKED_FRIENDS = 20 };

_FRIEND_LIST &_FRIEND_LIST::operator=(const _FRIEND_LIST &other)
{
    Reset(0);
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_14 = other.m_unk_14;
    m_unk_8 = new char *[m_unk_0];
    for (int i = 0; i < m_unk_0; ++i) {
        if (i >= m_unk_4) {
            m_unk_8[i] = 0;
        } else {
            int length = XP_API_STRLEN(other.m_unk_8[i]);
            m_unk_8[i] = new char[length + 1];
            XP_API_MEMSET(m_unk_8[i], 0, length + 1);
            XP_API_STRCPY(m_unk_8[i], other.m_unk_8[i]);
        }
    }
    m_unk_10 = other.m_unk_10;
    m_unk_C = new char[m_unk_10];
    XP_API_MEMCPY(m_unk_C, other.m_unk_C, m_unk_10);
    return *this;
}

// all names one after the other, each with its length in two bytes in front
void _FRIEND_LIST::PackFriendList()
{
    SAFE_DELETE(m_unk_C);
    int count = m_unk_4;
    if (!count)
        return;
    if (m_unk_4 > MAX_PACKED_FRIENDS)
        m_unk_4 = MAX_PACKED_FRIENDS;

    int size = 0;
    for (int i = 0; i < m_unk_4; ++i)
        size += XP_API_STRLEN(m_unk_8[i]);
    size += m_unk_4 * 2;
    m_unk_C = new char[size];
    XP_API_MEMSET(m_unk_C, 0, size);

    m_unk_10 = 0;
    for (int i = 0; i < m_unk_4; ++i) {
        int length = XP_API_STRLEN(m_unk_8[i]);
        int position = m_unk_10;
        m_unk_C[position] = static_cast<unsigned int>(length) >> 8;
        m_unk_C[position + 1] = length;
        m_unk_10 = position + 2;
        XP_API_MEMCPY(m_unk_C + m_unk_10, m_unk_8[i], length);
        m_unk_10 += length;
    }
    m_unk_14 = m_unk_4;
    m_unk_4 = count;
}

char *_FRIEND_LIST::SetFriendName(char *name)
{
    if (m_unk_0 >= 1 && !m_unk_8) {
        m_unk_8 = new char *[m_unk_0];
        for (int i = 0; i < m_unk_0; ++i)
            m_unk_8[i] = 0;
    }
    if (m_unk_4 >= m_unk_0 || !name)
        return 0;

    int length = XP_API_STRLEN(name);
    SAFE_DELETE(m_unk_8[m_unk_4]);
    m_unk_8[m_unk_4] = new char[length + 1];
    XP_API_MEMSET(m_unk_8[m_unk_4], 0, length + 1);
    XP_API_STRCPY(m_unk_8[m_unk_4], name);
    ++m_unk_4;
    return m_unk_8[m_unk_4 - 1];
}

void _FRIEND_LIST::Reset(int capacity)
{
    if (m_unk_8) {
        for (int i = 0; i < m_unk_4; ++i) {
            SAFE_DELETE(m_unk_8[i]);
        }
        SAFE_DELETE(m_unk_8);
    }
    m_unk_10 = 0;
    SAFE_DELETE(m_unk_C);
    m_unk_4 = 0;
    m_unk_0 = capacity;
    m_unk_14 = 0;
}
