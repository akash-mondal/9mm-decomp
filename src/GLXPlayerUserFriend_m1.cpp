#include "game/GLXPlayerUserFriend.h"

extern "C" {
void XP_API_MEMSET(void *, int, unsigned int);
char *XP_API_STRCAT(char *, const char *);
void XP_DEBUG_OUT(const char *, ...);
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
