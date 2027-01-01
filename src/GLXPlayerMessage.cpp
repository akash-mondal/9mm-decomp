// GLXPlayerMessage.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "game/GLXPlayerMessage.h"
#include "game/GLXPlayerHttp.h"
#include "game/GLXPlayerObserver.h"
#include <cstdio>
#include <cstring>

extern "C" {
int getValue(const char *text, char *value, int index, int separator);
int XP_API_ATOI(const char *text);
int XP_API_STRLEN(const char *text);
char *XP_API_STRNEW(const char *text);
void XP_API_MEMSET(void *destination, int value, unsigned int count);
void XP_DEBUG_OUT(const char *format, ...);
}

GLXPlayerMessage::GLXPlayerMessage()
{
    LoadConfig();
    m_glxPlayerHttp = new GLXPlayerHttp(m_unk_10, m_unk_18, m_unk_14);
    m_unk_3C = 0;
    m_unk_5C = 0;
    m_unk_40 = 0;
    m_unk_44 = 0;
    m_unk_48 = 0;
    m_unk_4C = 0;
    m_unk_50 = 0;
    m_unk_54 = 0;
    m_unk_58 = 0;
    m_unk_68 = 0;
    m_unk_60 = 0;
    m_unk_64 = -1;
    m_unk_B4 = 0;
    for (int i = 0; i < 6; ++i)
        for (int field = 0; field < 3; ++field)
            m_unk_6C[i][field] = 0;
}

GLXPlayerMessage::~GLXPlayerMessage()
{
    clearMessageList();
    if (m_unk_68)
    {
        delete m_unk_68;
        m_unk_68 = 0;
    }
}

bool GLXPlayerMessage::OnUpdateSuccess(int updateCode)
{
    switch (updateCode)
    {
    case 0x4A:
        processMsgCount(m_unk_24);
        break;
    case 0x5B:
    {
        char *value = new char[0x10];
        XP_API_MEMSET(value, 0, 0x10);
        getValue(m_unk_24, value, 0, '|');
        m_unk_B4 = XP_API_ATOI(value);
        if (value)
            delete value;
        break;
    }
    case 0x4B:
        processMsgHeaderList(m_unk_24);
        break;
    case 0x5C:
        processMySentMsgHeaderList(m_unk_24);
        break;
    case 0x4C:
    case 0x5D:
        if (m_unk_68)
        {
            delete m_unk_68;
            m_unk_68 = 0;
        }
        m_unk_68 = XP_API_STRNEW(m_unk_24);
        break;
    }
    return GLXPlayerWebComponent::OnUpdateSuccess(updateCode);
}

// Unused in the Mac program, removed by its linker.
bool GLXPlayerMessage::SendReadMessage(int messageId)
{
    m_unk_64 = messageId;
    char request[4096];
    XP_API_MEMSET(request, 0, sizeof(request));
    sprintf(request, "f|%d|i|%d|u|%s|m|%d|", 76, m_ggi, m_uid, m_unk_64);
    XP_DEBUG_OUT("[SendReadMessage] %s\n", request);
    return SendByGet(request);
}

bool GLXPlayerMessage::SendReadMySentMessage(int messageId)
{
    m_unk_64 = messageId;
    char request[4096];
    XP_API_MEMSET(request, 0, sizeof(request));
    sprintf(request, "f|%d|i|%d|u|%s|m|%d|", 93, m_ggi, m_uid, m_unk_64);
    XP_DEBUG_OUT("[SendReadMySentMessage] %s\n", request);
    return SendByGet(request);
}

bool GLXPlayerMessage::SendOnlineMessage(char *recipient, int type, char *title, char *text, int level, bool byUserName)
{
    char request[4096];
    XP_API_MEMSET(request, 0, sizeof(request));
    if (type != 8) {
        if (!recipient || !title || !text || type == 1 || XP_API_STRLEN(text) == 0) {
            m_glxPlayerObserver->OnRequestFailure(0x4d, -100);
            return false;
        }
        if (byUserName) {
            if (level != -1)
                sprintf(request, "f|%d|i|%d|u|%s|t|%d|l|%s|o|%s|un|%s|level|%d|", 0x4d, m_ggi, m_uid, type, title, text, recipient, level);
            else
                sprintf(request, "f|%d|i|%d|u|%s|t|%d|l|%s|o|%s|un|%s|", 0x4d, m_ggi, m_uid, type, title, text, recipient);
        } else {
            if (level != -1)
                sprintf(request, "f|%d|i|%d|u|%s|t|%d|l|%s|o|%s|n|%s|level|%d|", 0x4d, m_ggi, m_uid, type, title, text, recipient, level);
            else
                sprintf(request, "f|%d|i|%d|u|%s|t|%d|l|%s|o|%s|n|%s|", 0x4d, m_ggi, m_uid, type, title, text, recipient);
        }
    } else {
        if (!recipient) {
            m_glxPlayerObserver->OnRequestFailure(0x4d, -100);
            return false;
        }
        if (byUserName) {
            if (level != -1)
                sprintf(request, "f|%d|i|%d|u|%s|t|%d|l|%s|o|%s|un|%s|level|%d|", 0x4d, m_ggi, m_uid, 8, "", "", recipient, level);
            else
                sprintf(request, "f|%d|i|%d|u|%s|t|%d|l|%s|o|%s|un|%s|", 0x4d, m_ggi, m_uid, 8, "", "", recipient);
        } else {
            if (level != -1)
                sprintf(request, "f|%d|i|%d|u|%s|t|%d|l|%s|o|%s|n|%s|level|%d|", 0x4d, m_ggi, m_uid, 8, "", "", recipient, level);
            else
                sprintf(request, "f|%d|i|%d|u|%s|t|%d|l|%s|o|%s|n|%s|", 0x4d, m_ggi, m_uid, 8, "", "", recipient);
        }
    }
    XP_DEBUG_OUT("[SendOnlineMessage] %s\n", request);
    return SendByGet(request);
}

// Unused in the Mac program, removed by its linker.
bool GLXPlayerMessage::SendDeleteMessage(int messageId)
{
    char request[4096];
    XP_API_MEMSET(request, 0, sizeof(request));
    sprintf(request, "f|%d|i|%d|u|%s|m|%d|", 78, m_ggi, m_uid, messageId);
    XP_DEBUG_OUT("[SendDeleteMessage] %s\n", request);
    return SendByGet(request);
}

bool GLXPlayerMessage::SendDelMySentMessage(int messageId)
{
    char request[4096];
    XP_API_MEMSET(request, 0, sizeof(request));
    sprintf(request, "f|%d|i|%d|u|%s|m|%d|", 94, m_ggi, m_uid, messageId);
    XP_DEBUG_OUT("[SendDelMySentMessage] %s\n", request);
    return SendByGet(request);
}

bool GLXPlayerMessage::SendGetMySentMessageCount()
{
    char request[4096];
    XP_API_MEMSET(request, 0, sizeof(request));
    sprintf(request, "f|%d|i|%d|u|%s|", 91, m_ggi, m_uid);
    XP_DEBUG_OUT("[GLXPlayerMessage::SendGetMySentMessageCount] %s\n", request);
    return SendByGet(request);
}

bool GLXPlayerMessage::SendGetMySentMessageHeader(int first, int count)
{
    char request[4096];
    XP_API_MEMSET(request, 0, sizeof(request));
    sprintf(request, "f|%d|i|%d|u|%s|a|%d|c|%d|", 92, m_ggi, m_uid, first, count);
    XP_DEBUG_OUT("[SendGetMessageHeader] %s\n", request);
    return SendByGet(request);
}

void GLXPlayerMessage::processMsgHeaderList(char *response)
{
    clearMessageList();
    if (!response || XP_API_STRLEN(response) <= 0)
        return;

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
    m_unk_5C = new int[m_unk_60];
    m_unk_58 = new bool[m_unk_60];
    m_unk_40 = new char *[m_unk_60];
    m_unk_48 = new char *[m_unk_60];
    m_unk_44 = new char *[m_unk_60];
    m_unk_54 = new char *[m_unk_60];
    XP_API_MEMSET(value, 0, sizeof(value));
    getValue(response, value, 2, '|');
    for (int i = 0; i < m_unk_60; ++i) {
        XP_API_MEMSET(message, 0, sizeof(message));
        getValue(response, message, i + 3, '|');
        m_unk_40[i] = new char[128];
        m_unk_48[i] = new char[128];
        m_unk_44[i] = new char[128];
        m_unk_54[i] = new char[128];
        XP_API_MEMSET(m_unk_40[i], 0, 128);
        XP_API_MEMSET(m_unk_48[i], 0, 128);
        XP_API_MEMSET(m_unk_44[i], 0, 128);
        XP_API_MEMSET(m_unk_54[i], 0, 128);
        XP_API_MEMSET(value, 0, sizeof(value));
        getValue(message, value, 0, '^');
        m_unk_3C[i] = XP_API_ATOI(value);
        XP_API_MEMSET(value, 0, sizeof(value));
        getValue(message, value, 1, '^');
        m_unk_5C[i] = XP_API_ATOI(value);
        getValue(message, m_unk_40[i], 2, '^');
        getValue(message, m_unk_48[i], 3, '^');
        getValue(message, m_unk_44[i], 4, '^');
        getValue(message, m_unk_54[i], 5, '^');
        XP_API_MEMSET(value, 0, sizeof(value));
        getValue(message, value, 6, '^');
        int read = XP_API_ATOI(value);
        XP_API_MEMSET(value, 0, sizeof(value));
        if (read)
            m_unk_58[i] = true;
        else
            m_unk_58[i] = false;
    }
}

void GLXPlayerMessage::processMySentMsgHeaderList(char *response)
{
    clearMessageList();
    if (!response || XP_API_STRLEN(response) <= 0)
        return;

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
    for (int i = 0; i < m_unk_60; ++i) {
        XP_API_MEMSET(message, 0, sizeof(message));
        getValue(response, message, i + 3, '|');
        m_unk_40[i] = new char[128];
        m_unk_4C[i] = new char[128];
        m_unk_50[i] = new char[128];
        m_unk_54[i] = new char[128];
        XP_API_MEMSET(m_unk_40[i], 0, 128);
        XP_API_MEMSET(m_unk_4C[i], 0, 128);
        XP_API_MEMSET(m_unk_50[i], 0, 128);
        XP_API_MEMSET(m_unk_54[i], 0, 128);
        XP_API_MEMSET(value, 0, sizeof(value));
        getValue(message, value, 0, '^');
        m_unk_3C[i] = XP_API_ATOI(value);
        getValue(message, m_unk_40[i], 1, '^');
        getValue(message, m_unk_4C[i], 2, '^');
        getValue(message, m_unk_50[i], 3, '^');
        getValue(message, m_unk_54[i], 4, '^');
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

// Unused in the Mac program, removed by its linker.
char *GLXPlayerMessage::getMsgDesUserNumber(int index, int field)
{
    if (!m_unk_4C)
        return 0;
    char *value = new char[16];
    XP_API_MEMSET(value, 0, 16);
    if (index >= 0 && index < m_unk_60)
        getValue(m_unk_4C[index], value, field, ',');
    return value;
}

char *GLXPlayerMessage::getMsgDesUserName(int index, int field)
{
    if (!m_unk_50)
        return 0;
    char *value = new char[16];
    XP_API_MEMSET(value, 0, 16);
    if (index >= 0 && index < m_unk_60)
        getValue(m_unk_50[index], value, field, ',');
    return value;
}

void GLXPlayerMessage::processMsgCount(char *response)
{
    for (int i = 0; i < 6; ++i)
        for (int field = 0; field < 3; ++field)
            m_unk_6C[i][field] = 0;
    if (!response || XP_API_STRLEN(response) <= 0)
        return;

    char message[32] = {0};
    char value[8] = {0};
    for (int i = 0; i < 6; ++i) {
        XP_API_MEMSET(message, 0, sizeof(message));
        getValue(response, message, i, '|');
        for (int field = 0; field < 3; ++field) {
            XP_API_MEMSET(value, 0, sizeof(value));
            getValue(message, value, field + 1, '^');
            m_unk_6C[i][field] = XP_API_ATOI(value);
        }
    }
}

// Unused in the Mac program, removed by its linker.
void GLXPlayerMessage::clearMsgCount()
{
    for (int i = 0; i < 6; ++i)
        for (int field = 0; field < 3; ++field)
            m_unk_6C[i][field] = 0;
}

int GLXPlayerMessage::getMsgType(int index)
{
    if (m_unk_5C && index >= 0 && index < m_unk_60)
        return m_unk_5C[index];
    return -1;
}

int GLXPlayerMessage::getCurrentMsgPosition()
{
    for (int i = 0; i < getMsgListCount(); ++i) {
        if (getMsgID(i) == getCurrentMsgID())
            return i;
    }
    return -1;
}

int GLXPlayerMessage::getCurrentMsgID()
{
    return m_unk_64;
}

bool GLXPlayerMessage::getMsgReadState(int index)
{
    if (m_unk_58 && index >= 0 && index < m_unk_60)
        return m_unk_58[index];
    return false;
}

char *GLXPlayerMessage::getMsgCreatedTime(int index)
{
    if (m_unk_54 && index >= 0 && index < m_unk_60)
        return m_unk_54[index];
    return 0;
}

char *GLXPlayerMessage::getMsgDesUserNameList(int index)
{
    if (m_unk_50 && index >= 0 && index < m_unk_60)
        return m_unk_50[index];
    return 0;
}

char *GLXPlayerMessage::getMsgDesUserNumberList(int index)
{
    if (m_unk_4C && index >= 0 && index < m_unk_60)
        return m_unk_4C[index];
    return 0;
}

char *GLXPlayerMessage::getMsgSender(int index)
{
    if (m_unk_48 && index >= 0 && index < m_unk_60)
        return m_unk_48[index];
    return 0;
}

char *GLXPlayerMessage::getMsgSenderNumber(int index)
{
    if (m_unk_44 && index >= 0 && index < m_unk_60)
        return m_unk_44[index];
    return 0;
}

char *GLXPlayerMessage::getMsgTitle(int index)
{
    if (m_unk_40 && index >= 0 && index < m_unk_60)
        return m_unk_40[index];
    return 0;
}

int GLXPlayerMessage::getMsgID(int index)
{
    if (m_unk_3C && index >= 0 && index < m_unk_60)
        return m_unk_3C[index];
    return -1;
}

int GLXPlayerMessage::getMySentMsgCount()
{
    return m_unk_B4;
}

int GLXPlayerMessage::getMsgCount(int type, int box)
{
    if (box >= 0 && box < 3) {
        switch (type) {
        case 1:
            return m_unk_6C[0][box];
        case 2:
            return m_unk_6C[1][box];
        case 4:
            return m_unk_6C[2][box];
        case 8:
            return m_unk_6C[3][box];
        case 16:
            return m_unk_6C[4][box];
        case 32:
            return m_unk_6C[5][box];
        }
    }
    return -1;
}

int GLXPlayerMessage::getMsgListCount()
{
    return m_unk_60;
}
