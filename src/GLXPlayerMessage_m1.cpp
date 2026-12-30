// game/GLXPlayerMessage_m1.cpp
#include "game/GLXPlayerMessage.h"
#include "game/GLXPlayerObserver.h"

extern "C" {
void getValue(char *, char *, int, char);
int XP_API_STRLEN(const char *);
int XP_API_ATOI(const char *);
void XP_API_MEMSET(void *, int, unsigned int);
void XP_DEBUG_OUT(const char *, ...);
}

void GLXPlayerMessage::processMsgCount(char *response)
{
    int *counts = &m_unk_6C;
    for (int index = 0; index < 6; ++index) {
        counts[index * 3] = 0;
        counts[index * 3 + 1] = 0;
        counts[index * 3 + 2] = 0;
    }

    if (response == 0 || XP_API_STRLEN(response) <= 0)
        return;

    char message[32] = {0};
    char value[8] = {0};
    for (int index = 0; index < 6; ++index) {
        XP_API_MEMSET(message, 0, sizeof(message));
        getValue(response, message, index, '|');
        XP_API_MEMSET(value, 0, sizeof(value));
        getValue(message, value, 1, '^');
        counts[index * 3] = XP_API_ATOI(value);
        for (int field = 1; field < 3; ++field) {
            XP_API_MEMSET(value, 0, sizeof(value));
            getValue(message, value, field + 1, '^');
            counts[index * 3 + field] = XP_API_ATOI(value);
        }
    }
}

void GLXPlayerMessage::clearMessageList()
{
    if (m_unk_3C) {
        delete m_unk_3C;
        m_unk_3C = 0;
    }
    if (m_unk_5C) {
        delete m_unk_5C;
        m_unk_5C = 0;
    }
    if (m_unk_58) {
        delete m_unk_58;
        m_unk_58 = 0;
    }
    if (m_unk_40) {
        for (int index = 0; index < m_unk_60; ++index) {
            if (m_unk_40[index]) {
                delete[] m_unk_40[index];
                m_unk_40[index] = 0;
            }
        }
        delete[] m_unk_40;
        m_unk_40 = 0;
    }
    if (m_unk_44) {
        for (int index = 0; index < m_unk_60; ++index) {
            if (m_unk_44[index]) {
                delete[] m_unk_44[index];
                m_unk_44[index] = 0;
            }
        }
        delete[] m_unk_44;
        m_unk_44 = 0;
    }
    if (m_unk_48) {
        for (int index = 0; index < m_unk_60; ++index) {
            if (m_unk_48[index]) {
                delete[] m_unk_48[index];
                m_unk_48[index] = 0;
            }
        }
        delete[] m_unk_48;
        m_unk_48 = 0;
    }
    if (m_unk_4C) {
        for (int index = 0; index < m_unk_60; ++index) {
            if (m_unk_4C[index]) {
                delete[] m_unk_4C[index];
                m_unk_4C[index] = 0;
            }
        }
        delete[] m_unk_4C;
        m_unk_4C = 0;
    }
    if (m_unk_50) {
        for (int index = 0; index < m_unk_60; ++index) {
            if (m_unk_50[index]) {
                delete[] m_unk_50[index];
                m_unk_50[index] = 0;
            }
        }
        delete[] m_unk_50;
        m_unk_50 = 0;
    }
    if (m_unk_54) {
        for (int index = 0; index < m_unk_60; ++index) {
            if (m_unk_54[index]) {
                delete[] m_unk_54[index];
                m_unk_54[index] = 0;
            }
        }
        delete[] m_unk_54;
        m_unk_54 = 0;
    }
    m_unk_60 = 0;
}

int GLXPlayerMessage::processMySentMsgHeaderList(char *response)
{
    clearMessageList();
    if (response == 0 || XP_API_STRLEN(response) <= 0)
        return 0;

    char message[256];
    char value[128];
    memset(message, 0, sizeof(message));
    memset(value, 0, sizeof(value));
    getValue(response, value, 0, '|');
    XP_API_MEMSET(value, 0, sizeof(value));
    getValue(response, value, 1, '|');
    m_unk_60 = XP_API_ATOI(value);
    XP_API_MEMSET(value, 0, sizeof(value));
    m_unk_3C = new int[m_unk_60];
    m_unk_40 = new char *[m_unk_60];
    m_unk_4C = new char *[m_unk_60];
    m_unk_50 = new char *[m_unk_60];
    m_unk_54 = new char *[m_unk_60];
    XP_API_MEMSET(value, 0, sizeof(value));
    getValue(response, value, 2, '|');
    for (int index = 0; index < m_unk_60; ++index) {
        XP_API_MEMSET(message, 0, sizeof(message));
        getValue(response, message, index + 3, '|');
        m_unk_40[index] = new char[0x80];
        m_unk_4C[index] = new char[0x80];
        m_unk_50[index] = new char[0x80];
        m_unk_54[index] = new char[0x80];
        XP_API_MEMSET(m_unk_40[index], 0, 0x80);
        XP_API_MEMSET(m_unk_4C[index], 0, 0x80);
        XP_API_MEMSET(m_unk_50[index], 0, 0x80);
        XP_API_MEMSET(m_unk_54[index], 0, 0x80);
        XP_API_MEMSET(value, 0, sizeof(value));
        getValue(message, value, 0, '^');
        m_unk_3C[index] = XP_API_ATOI(value);
        getValue(message, m_unk_40[index], 1, '^');
        getValue(message, m_unk_4C[index], 2, '^');
        getValue(message, m_unk_50[index], 3, '^');
        getValue(message, m_unk_54[index], 4, '^');
    }
    return 0;
}

bool GLXPlayerMessage::SendOnlineMessage(char *recipient, int messageType, char *title,
                                         char *message, int level, bool useUnPrefix)
{
    char request[0x1000];
    XP_API_MEMSET(request, 0, sizeof(request));

    if (messageType == 8) {
        if (recipient == 0) {
            m_glxPlayerObserver->OnRequestFailure(0x4d, -100);
            return false;
        }
        title = "";
        message = "";
    } else if (recipient == 0 || title == 0 || message == 0 || messageType == 1 ||
               XP_API_STRLEN(message) == 0) {
        m_glxPlayerObserver->OnRequestFailure(0x4d, -100);
        return false;
    }

    if (useUnPrefix) {
        if (level != -1)
            sprintf(request, "f|%d|i|%d|u|%s|t|%d|l|%s|o|%s|un|%s|level|%d|",
                    0x4d, static_cast<int>(m_ggi), m_uid, messageType, title, message,
                    recipient, level);
        else
            sprintf(request, "f|%d|i|%d|u|%s|t|%d|l|%s|o|%s|un|%s|",
                    0x4d, static_cast<int>(m_ggi), m_uid, messageType, title, message,
                    recipient);
    } else {
        if (level != -1)
            sprintf(request, "f|%d|i|%d|u|%s|t|%d|l|%s|o|%s|n|%s|level|%d|",
                    0x4d, static_cast<int>(m_ggi), m_uid, messageType, title, message,
                    recipient, level);
        else
            sprintf(request, "f|%d|i|%d|u|%s|t|%d|l|%s|o|%s|n|%s|",
                    0x4d, static_cast<int>(m_ggi), m_uid, messageType, title, message,
                    recipient);
    }
    XP_DEBUG_OUT("[SendOnlineMessage] %s\n", request);
    return SendByGet(request);
}
