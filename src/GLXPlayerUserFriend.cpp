#include "game/GLXPlayerUserFriend.h"
#include "game/GLXPlayerHttp.h"
#include <cstdio>
#include <cstring>

extern "C" {
int getValue(const char *text, char *value, int index, int separator);
}
extern "C" {
int XP_API_ATOI(const char *text);
}
extern "C" {
double XP_API_ATOF(const char *text);
}
extern "C" {
int XP_API_STRLEN(const char *text);
}
extern "C" {
char *XP_API_STRCAT(char *destination, const char *text);
}
extern "C" {
void XP_API_MEMSET(void *destination, int value, unsigned int count);
}
extern "C" {
void XP_DEBUG_OUT(const char *format, ...);
}

GLXPlayerUserFriend::GLXPlayerUserFriend()
{
    LoadConfig();
    m_glxPlayerHttp = new GLXPlayerHttp(m_unk_10, m_unk_18, m_unk_14);
    m_friendsCount = 0;
    m_unk_40 = 0;
    m_unk_44 = 0;
    m_unk_58 = 0;
    m_unk_48 = 0;
    m_unk_4C = 0;
    m_unk_50 = 0;
    m_unk_54 = 0;
    m_unk_5C = 0;
    m_unk_60 = 0;
    m_unk_70 = 0;
    m_unk_64 = 0;
    m_unk_6C = 0;
    m_unk_68 = 0;
}

GLXPlayerUserFriend::~GLXPlayerUserFriend()
{
    clearFriendsList();
}

bool GLXPlayerUserFriend::OnUpdateSuccess(int updateCode)
{
    switch (updateCode) {
    case 0x49: {
        clearFriendsList();
        char value[8] = {0};
        getValue(m_unk_24, value, 0, '|');
        m_friendsCount = XP_API_ATOI(value);
        break;
    }
    case 0x3d:
        processFriendsList(m_unk_24);
        break;
    }
    return GLXPlayerWebComponent::OnUpdateSuccess(updateCode);
}

bool GLXPlayerUserFriend::sendAddUserFriend(char *friendUid, char *message, bool useUnPrefix)
{
    char request[4096];
    char messagePart[256];

    XP_API_MEMSET(request, 0, sizeof(request));
    if (useUnPrefix)
        sprintf(request, "f|%d|i|%d|u|%s|un|%s|", 59, static_cast<int>(m_ggi), m_uid, friendUid);
    else
        sprintf(request, "f|%d|i|%d|u|%s|n|%s|", 59, static_cast<int>(m_ggi), m_uid, friendUid);

    if (message) {
        memset(messagePart, 0, sizeof(messagePart));
        sprintf(messagePart, "m|%s|", message);
        XP_API_STRCAT(request, messagePart);
    }

    XP_DEBUG_OUT("GLXPlayerUser::sendAddUserFriend before String2Blob -> buffer = %s\n", request);
    return SendByGet(request);
}

bool GLXPlayerUserFriend::sendConfirmUserFriend(char *friendUid, int confirm, bool useUnPrefix)
{
    char request[4096];
    XP_API_MEMSET(request, 0, sizeof(request));
    if (confirm) {
        if (useUnPrefix)
            sprintf(request, "f|%d|i|%d|u|%s|un|%s|c|%d|", 62, static_cast<int>(m_ggi), m_uid, friendUid, 1);
        else
            sprintf(request, "f|%d|i|%d|u|%s|n|%s|c|%d|", 62, static_cast<int>(m_ggi), m_uid, friendUid, 1);
    } else {
        if (useUnPrefix)
            sprintf(request, "f|%d|i|%d|u|%s|un|%s|c|%d|", 62, static_cast<int>(m_ggi), m_uid, friendUid, 0);
        else
            sprintf(request, "f|%d|i|%d|u|%s|n|%s|c|%d|", 62, static_cast<int>(m_ggi), m_uid, friendUid, 0);
    }
    XP_DEBUG_OUT("GLXPlayerUser::sendConfirmUserFriend before String2Blob -> buffer = %s\n", request);
    return SendByGet(request);
}

bool GLXPlayerUserFriend::sendDelUserFriend(char *friendUid, bool useUnPrefix)
{
    char request[4096];
    XP_API_MEMSET(request, 0, sizeof(request));
    if (useUnPrefix)
        sprintf(request, "f|%d|i|%d|u|%s|un|%s|", 60, static_cast<int>(m_ggi), m_uid, friendUid);
    else
        sprintf(request, "f|%d|i|%d|u|%s|n|%s|", 60, static_cast<int>(m_ggi), m_uid, friendUid);
    XP_DEBUG_OUT("GLXPlayerUser::sendDelUserFriend before String2Blob -> buffer = %s\n", request);
    return SendByGet(request);
}

bool GLXPlayerUserFriend::sendGetUserFriends(int start, int count)
{
    char request[4096];
    XP_API_MEMSET(request, 0, sizeof(request));
    sprintf(request, "f|%d|i|%d|u|%s|a|%d|c|%d|", 0x3d, m_ggi, m_uid, start, count);
    XP_DEBUG_OUT("GLXPlayerUser::sendGetUserFriends before String2Blob -> buffer = %s\n", request);
    return SendByGet(request);
}

void GLXPlayerUserFriend::processFriendsList(char *response)
{
    clearFriendsList();
    if (!response || XP_API_STRLEN(response) <= 0)
        return;

    char friendData[512];
    char value[256];
    memset(friendData, 0, sizeof(friendData));
    memset(value, 0, sizeof(value));
    getValue(response, value, 0, '|');
    XP_API_MEMSET(value, 0, sizeof(value));
    getValue(response, value, 1, '|');
    m_friendsCount = XP_API_ATOI(value);
    XP_API_MEMSET(value, 0, sizeof(value));
    if (m_friendsCount == 0)
        return;

    m_unk_4C = new double[m_friendsCount];
    m_unk_50 = new int[m_friendsCount];
    m_unk_54 = new int[m_friendsCount];
    m_unk_58 = new int[m_friendsCount];
    m_unk_60 = new int[m_friendsCount];
    m_unk_70 = new int[m_friendsCount];
    m_unk_40 = new char *[m_friendsCount];
    m_unk_44 = new char *[m_friendsCount];
    m_unk_48 = new char *[m_friendsCount];
    m_unk_5C = new char *[m_friendsCount];
    m_unk_64 = new char *[m_friendsCount];
    m_unk_6C = new char *[m_friendsCount];
    m_unk_68 = new char *[m_friendsCount];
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
        memset(number, 0, sizeof(number));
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
}

void GLXPlayerUserFriend::clearFriendsList()
{
    if (m_unk_4C) {
        delete m_unk_4C;
        m_unk_4C = 0;
    }
    if (m_unk_50) {
        delete m_unk_50;
        m_unk_50 = 0;
    }
    if (m_unk_54) {
        delete m_unk_54;
        m_unk_54 = 0;
    }
    if (m_unk_58) {
        delete m_unk_58;
        m_unk_58 = 0;
    }
    if (m_unk_60) {
        delete m_unk_60;
        m_unk_60 = 0;
    }
    if (m_unk_70) {
        delete m_unk_70;
        m_unk_70 = 0;
    }

    if (m_unk_40) {
        for (int index = 0; index < m_friendsCount; ++index) {
            if (m_unk_40[index]) {
                delete[] m_unk_40[index];
                m_unk_40[index] = 0;
            }
        }
        delete[] m_unk_40;
        m_unk_40 = 0;
    }
    if (m_unk_44) {
        for (int index = 0; index < m_friendsCount; ++index) {
            if (m_unk_44[index]) {
                delete[] m_unk_44[index];
                m_unk_44[index] = 0;
            }
        }
        delete[] m_unk_44;
        m_unk_44 = 0;
    }
    if (m_unk_48) {
        for (int index = 0; index < m_friendsCount; ++index) {
            if (m_unk_48[index]) {
                delete[] m_unk_48[index];
                m_unk_48[index] = 0;
            }
        }
        delete[] m_unk_48;
        m_unk_48 = 0;
    }
    if (m_unk_5C) {
        for (int index = 0; index < m_friendsCount; ++index) {
            if (m_unk_5C[index]) {
                delete[] m_unk_5C[index];
                m_unk_5C[index] = 0;
            }
        }
        delete[] m_unk_5C;
        m_unk_5C = 0;
    }
    if (m_unk_64) {
        for (int index = 0; index < m_friendsCount; ++index) {
            if (m_unk_64[index]) {
                delete[] m_unk_64[index];
                m_unk_64[index] = 0;
            }
        }
        delete[] m_unk_64;
        m_unk_64 = 0;
    }
    if (m_unk_6C) {
        for (int index = 0; index < m_friendsCount; ++index) {
            if (m_unk_6C[index]) {
                delete[] m_unk_6C[index];
                m_unk_6C[index] = 0;
            }
        }
        delete[] m_unk_6C;
        m_unk_6C = 0;
    }
    if (m_unk_68) {
        for (int index = 0; index < m_friendsCount; ++index) {
            if (m_unk_68[index]) {
                delete[] m_unk_68[index];
                m_unk_68[index] = 0;
            }
        }
        delete[] m_unk_68;
        m_unk_68 = 0;
    }
    m_friendsCount = 0;
}

int GLXPlayerUserFriend::GetState(int value)
{
    if (m_unk_58 && 0 <= value && m_friendsCount >= value) {
        return m_unk_58[value];
    }
    return -1;
}

wchar_t *GLXPlayerUserFriend::GetName(int value)
{
    if (m_unk_44 && 0 <= value && (m_friendsCount - 1) >= value) {
        return reinterpret_cast<int *>(m_unk_44[value]);
    }
    return 0;
}

int GLXPlayerUserFriend::GetFriendsCount()
{
    return m_friendsCount;
}
