#include "game/GLXPlayerUserFriend.h"
#include <cstring>
#include <new>

extern "C" {
int XP_API_STRLEN(const char *);
int XP_API_ATOI(const char *);
double XP_API_ATOF(const char *);
void XP_API_MEMSET(void *, int, unsigned int);
int getValue(const char *, char *, int, char);
}

int GLXPlayerUserFriend::processFriendsList(char *response)
{
    clearFriendsList();
    if (!response || XP_API_STRLEN(response) <= 0)
        return 0;

    char friendData[512];
    char value[256];
    std::memset(friendData, 0, sizeof(friendData));
    std::memset(value, 0, sizeof(value));
    getValue(response, value, 0, '|');
    XP_API_MEMSET(value, 0, sizeof(value));
    getValue(response, value, 1, '|');
    m_friendsCount = XP_API_ATOI(value);
    XP_API_MEMSET(value, 0, sizeof(value));
    if (m_friendsCount == 0)
        return 0;

    // Allocation sizes use the original unsigned 32-bit multiplication.
    m_unk_4C = static_cast<double *>(::operator new[](static_cast<unsigned int>(m_friendsCount) * sizeof(double)));
    m_unk_50 = static_cast<int *>(::operator new[](static_cast<unsigned int>(m_friendsCount) * sizeof(int)));
    m_unk_54 = static_cast<int *>(::operator new[](static_cast<unsigned int>(m_friendsCount) * sizeof(int)));
    m_unk_58 = static_cast<int *>(::operator new[](static_cast<unsigned int>(m_friendsCount) * sizeof(int)));
    m_unk_60 = static_cast<int *>(::operator new[](static_cast<unsigned int>(m_friendsCount) * sizeof(int)));
    m_unk_70 = static_cast<int *>(::operator new[](static_cast<unsigned int>(m_friendsCount) * sizeof(int)));
    m_unk_40 = static_cast<char * *>(::operator new[](static_cast<unsigned int>(m_friendsCount) * sizeof(char *)));
    m_unk_44 = static_cast<char * *>(::operator new[](static_cast<unsigned int>(m_friendsCount) * sizeof(char *)));
    m_unk_48 = static_cast<char * *>(::operator new[](static_cast<unsigned int>(m_friendsCount) * sizeof(char *)));
    m_unk_5C = static_cast<char * *>(::operator new[](static_cast<unsigned int>(m_friendsCount) * sizeof(char *)));
    m_unk_64 = static_cast<char * *>(::operator new[](static_cast<unsigned int>(m_friendsCount) * sizeof(char *)));
    m_unk_6C = static_cast<char * *>(::operator new[](static_cast<unsigned int>(m_friendsCount) * sizeof(char *)));
    m_unk_68 = static_cast<char * *>(::operator new[](static_cast<unsigned int>(m_friendsCount) * sizeof(char *)));
    XP_API_MEMSET(value, 0, sizeof(value));
    getValue(response, value, 2, '|');
    for (int friendIndex = 0; friendIndex < m_friendsCount; ++friendIndex) {
        XP_API_MEMSET(friendData, 0, sizeof(friendData));
        getValue(response, friendData, friendIndex + 3, '|');
        m_unk_40[friendIndex] = new char[128];
        m_unk_44[friendIndex] = new char[128];
        m_unk_48[friendIndex] = new char[128];
        m_unk_5C[friendIndex] = new char[128];
        m_unk_64[friendIndex] = new char[3];
        m_unk_6C[friendIndex] = new char[32];
        m_unk_68[friendIndex] = new char[32];
        XP_API_MEMSET(m_unk_40[friendIndex], 0, 128);
        XP_API_MEMSET(m_unk_44[friendIndex], 0, 128);
        XP_API_MEMSET(m_unk_48[friendIndex], 0, 128);
        XP_API_MEMSET(m_unk_5C[friendIndex], 0, 128);
        XP_API_MEMSET(m_unk_64[friendIndex], 0, 3);
        XP_API_MEMSET(m_unk_6C[friendIndex], 0, 32);
        XP_API_MEMSET(m_unk_68[friendIndex], 0, 32);
        getValue(friendData, m_unk_40[friendIndex], 0, '^');
        getValue(friendData, m_unk_44[friendIndex], 1, '^');
        getValue(friendData, m_unk_48[friendIndex], 2, '^');
        XP_API_MEMSET(value, 0, sizeof(value));
        getValue(friendData, value, 3, '^');
        char number[128];
        std::memset(number, 0, sizeof(number));
        XP_API_MEMSET(number, 0, sizeof(number));
        getValue(value, number, 0, ',');
        m_unk_4C[friendIndex] = XP_API_ATOF(number);
        XP_API_MEMSET(number, 0, sizeof(number));
        getValue(value, number, 1, ',');
        m_unk_50[friendIndex] = XP_API_ATOI(number);
        XP_API_MEMSET(number, 0, sizeof(number));
        getValue(value, number, 2, ',');
        m_unk_54[friendIndex] = XP_API_ATOI(number);
        XP_API_MEMSET(value, 0, sizeof(value));
        getValue(friendData, value, 4, '^');
        m_unk_70[friendIndex] = XP_API_ATOI(value);
        XP_API_MEMSET(value, 0, sizeof(value));
        getValue(friendData, value, 5, '^');
        m_unk_58[friendIndex] = XP_API_ATOI(value);
        getValue(friendData, m_unk_5C[friendIndex], 6, '^');
        XP_API_MEMSET(value, 0, sizeof(value));
        getValue(friendData, value, 7, '^');
        m_unk_60[friendIndex] = XP_API_ATOI(value);
        getValue(friendData, m_unk_64[friendIndex], 8, '^');
        getValue(friendData, m_unk_68[friendIndex], 9, '^');
        getValue(friendData, m_unk_6C[friendIndex], 10, '^');
    }
    return 0;
}
