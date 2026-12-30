// GLXPlayerUser.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "game/GLXPlayerUser.h"
#include "game/GLXPlayerHttp.h"
#include "game/GLXPlayerObserver.h"
#include "game/channel.h"
#include "game/item.h"
#include "slim/XmlDocument.h"
#include <cstdio>
#include <cstring>

extern "C" {
int getValue(const char *text, char *value, int index, int separator);
int XP_API_ATOI(const char *text);
double XP_API_ATOF(const char *text);
int XP_API_STRCMP(const char *first, const char *second);
int XP_API_STRLEN(const char *text);
char *XP_API_STRCAT(char *destination, const char *source);
char *XP_API_STRNEW(const char *text);
void *XP_API_MEMCPY(void *destination, const void *source, unsigned int count);
void XP_API_MEMSET(void *destination, int value, unsigned int count);
void XP_API_PARSE_DATA(const char *text, char *value, int index, int separator);
void XP_API_PARSE_DATA_NEW(const char *text, char **value, int index, int separator);
void XP_DEBUG_OUT(const char *format, ...);
}

GLXPlayerUser::GLXPlayerUser()
{
    LoadConfig();
    m_glxPlayerHttp = new GLXPlayerHttp(m_unk_10, m_unk_18, m_unk_14);
    m_unk_3C = 0;
    m_unk_40 = 0;
    m_unk_44 = 0;
    m_unk_48 = 0;
    m_unk_4C = 0;
    m_unk_54 = 0;
    m_unk_58 = 0;
    m_unk_5C = 0;
    m_unk_64 = 0;
    m_unk_68 = 0;
    m_unk_6C = 0;
    m_unk_50 = false;
    m_unk_60 = false;
    m_unk_70 = 0;
    m_unk_74 = 0;
    m_unk_78 = 0;
    m_numberUserGameList = 0;
    m_unk_8C = 0.0;
    m_unk_94 = 0;
    m_unk_98 = 0;
    m_unk_80 = -1;
    m_unk_84 = -1;
    m_unk_88 = 0;
    m_unk_A0 = -1;
    m_unk_A4 = 0;
    m_unk_A8 = 0;
    m_unk_AC = 0;
    m_unk_B0 = 0;
    m_userAvatarData = 0;
    m_unk_B8 = 0;
    m_unk_BC = 0;
    m_unk_C0 = 0;
    m_unk_C4 = 0;
    m_unk_C8 = 0;
    m_unk_CC = 0;
    m_unk_F0 = 0;
    XP_API_MEMSET(m_unk_D8, 0, sizeof(m_unk_D8));
    m_unk_E0 = 0;
    m_unk_104 = 0;
    m_unk_108 = 0;
    m_unk_10C = 0;
    m_unk_114 = 0;
    m_unk_118 = 0;
    m_unk_11C = 0;
    m_unk_D0 = -1;
}

GLXPlayerUser::~GLXPlayerUser()
{
    clearUserGameList();
    clearUserState();
    clearUserInformation();
    clearAvatarList();
    if (m_unk_48) {
        delete[] m_unk_48;
        m_unk_48 = 0;
    }
    if (m_unk_BC) {
        delete[] m_unk_BC;
        m_unk_BC = 0;
    }
    if (m_unk_C0) {
        delete[] m_unk_C0;
        m_unk_C0 = 0;
    }
    if (m_unk_C4) {
        delete[] m_unk_C4;
        m_unk_C4 = 0;
    }
    if (m_unk_3C) {
        delete m_unk_3C;
        m_unk_3C = 0;
    }
    if (m_unk_C8) {
        delete[] m_unk_C8;
        m_unk_C8 = 0;
    }
    if (m_unk_CC) {
        delete[] m_unk_CC;
        m_unk_CC = 0;
    }
    if (m_unk_F0) {
        delete m_unk_F0;
        m_unk_F0 = 0;
    }
    if (m_unk_A4) {
        delete m_unk_A4;
        m_unk_A4 = 0;
    }
    if (m_unk_A8) {
        delete m_unk_A8;
        m_unk_A8 = 0;
    }
    if (m_unk_AC) {
        delete m_unk_AC;
        m_unk_AC = 0;
    }
    if (m_unk_B0) {
        delete m_unk_B0;
        m_unk_B0 = 0;
    }
    if (m_userAvatarData) {
        delete m_userAvatarData;
        m_userAvatarData = 0;
    }
    if (m_unk_B8) {
        delete m_unk_B8;
        m_unk_B8 = 0;
    }
    if (m_unk_114) {
        delete[] m_unk_114;
        m_unk_114 = 0;
    }
    if (m_unk_118) {
        delete m_unk_118;
        m_unk_118 = 0;
    }
    if (m_unk_11C) {
        delete m_unk_11C;
        m_unk_11C = 0;
    }
}

bool GLXPlayerUser::OnUpdateSuccess(int request)
{
    switch (request) {
    case 0x3a:
        if (m_unk_3C) {
            delete m_unk_3C;
            m_unk_3C = 0;
        }
        m_unk_3C = XP_API_STRNEW(m_unk_24);
        break;
    case 0x3f:
        if (m_unk_C0) {
            delete m_unk_C0;
            m_unk_C0 = 0;
        }
        processUserGameList(m_unk_24);
        break;
    case 0x40:
        if (m_unk_C0) {
            delete m_unk_C0;
            m_unk_C0 = 0;
        }
        processUserState(m_unk_24);
        break;
    case 0x43:
        if (m_unk_C0) {
            delete m_unk_C0;
            m_unk_C0 = 0;
        }
        processUserReputation(m_unk_24);
        break;
    case 0x51:
        if (m_unk_C0) {
            delete m_unk_C0;
            m_unk_C0 = 0;
        }
        processUserInformation(m_unk_24);
        break;
    case 0x45:
        if (m_unk_C0) {
            delete m_unk_C0;
            m_unk_C0 = 0;
        }
        processUserBestScore(m_unk_24);
        break;
    case 0x46:
        if (m_unk_C0) {
            delete m_unk_C0;
            m_unk_C0 = 0;
        }
        processUserAvatar(m_unk_24);
        break;
    case 0x41:
        if (m_unk_C0) {
            delete m_unk_C0;
            m_unk_C0 = 0;
        }
        processUserData(m_unk_24);
        break;
    case 0x35:
        m_unk_54 = new char[128];
        XP_API_MEMSET(m_unk_54, 0, 128);
        getValue(m_unk_24, m_unk_54, 1, '|');
        break;
    case 0x5a:
        processUserGameIcon(m_unk_24);
        break;
    case 0x54:
        processUserTrophyIcon(m_unk_24);
        break;
    case 0x58:
        processGetADV_RSS(m_unk_24);
        break;
    case 0x59:
        processRssAttachment(m_unk_24);
        break;
    case 0xcc:
        processGetPromo_RSS(m_unk_24);
        break;
    case 0xcd:
        processPromoAttachment(m_unk_24);
        break;
    case 0x65:
        processDownloadAvatar(m_unk_24);
        break;
    case 0x67:
        processUserAvatarList(m_unk_24);
        break;
    case 0x63:
        processUserChatWarning(m_unk_24);
        break;
    case 0x62: {
        char *token = new char[XP_API_STRLEN(m_unk_24)];
        if (IsNextResponseStringToken("d")) {
            if (m_unk_118) {
                delete[] m_unk_118;
                m_unk_118 = 0;
            }
            m_unk_118 = XP_API_STRNEW(GetNextResponseToken(token));
        }
        if (IsNextResponseStringToken("t")) {
            if (m_unk_11C) {
                delete[] m_unk_11C;
                m_unk_11C = 0;
            }
            m_unk_11C = XP_API_STRNEW(GetNextResponseToken(token));
        }
        if (token)
            delete token;
        break;
    }
    case 0x74: {
        char token[256];
        memset(token, 0, sizeof(token));
        m_unk_120 = XP_API_ATOI(GetNextResponseToken(token));
        break;
    }
    }
    return GLXPlayerWebComponent::OnUpdateSuccess(request);
}

bool GLXPlayerUser::sendGetUserAvatar(char *user, bool byUserName)
{
    char buffer[4096];
    XP_API_MEMSET(buffer, 0, sizeof(buffer));
    sprintf(buffer, "f|%d|i|%d|u|%s|", 0x46, m_ggi, m_uid);
    if (user) {
        char part[128];
        memset(part, 0, sizeof(part));
        if (byUserName)
            sprintf(part, "un|%s|", user);
        else
            sprintf(part, "n|%s|", user);
        XP_API_STRCAT(buffer, part);
    }
    XP_DEBUG_OUT("GLXPlayerUser::sendGetUserAvatar before String2Blob -> buffer = %s\n", buffer);
    return SendByGet(buffer);
}

bool GLXPlayerUser::sendDownloadUserAvatar(char *avatar)
{
    char buffer[4096];
    XP_API_MEMSET(buffer, 0, sizeof(buffer));
    sprintf(buffer, "f|%d|i|%d|u|%s|d|%s|", 0x65, m_ggi, m_uid, avatar);
    XP_DEBUG_OUT("GLXPlayerUser::sendGetUserAvatar before String2Blob -> buffer = %s\n", buffer);
    return SendByGet(buffer);
}

bool GLXPlayerUser::sendSetUserState(int state)
{
    char buffer[4096];
    if (state != 2 && state != 3) {
        m_glxPlayerObserver->OnRequestFailure(0x61, -100);
        return false;
    }

    XP_API_MEMSET(buffer, 0, sizeof(buffer));
    sprintf(buffer, "f|%d|i|%d|u|%s|a|%d|", 0x61, m_ggi, m_uid, state);
    XP_DEBUG_OUT("GLXPlayerUser::sendSetUserState -> buffer = %s\n", buffer);
    return SendByGet(buffer);
}

void GLXPlayerUser::processUserReputation(char *data)
{
    if (!data || XP_API_STRLEN(data) <= 0)
        return;

    char row[512];
    memset(row, 0, sizeof(row));
    getValue(data, row, 0, '|');
    int first = 0;
    if (XP_API_STRCMP(row, "n") == 0) {
        m_unk_C0 = new char[16];
        getValue(data, m_unk_C0, 1, '|');
        first = 2;
    }
    XP_API_MEMSET(row, 0, sizeof(row));
    getValue(data, row, first, '|');
    char number[128];
    memset(number, 0, sizeof(number));
    XP_API_MEMSET(number, 0, sizeof(number));
    getValue(row, number, 0, ',');
    m_unk_8C = XP_API_ATOF(number);
    XP_API_MEMSET(number, 0, sizeof(number));
    getValue(row, number, 1, ',');
    m_unk_94 = XP_API_ATOI(number);
    XP_API_MEMSET(number, 0, sizeof(number));
    getValue(row, number, 2, ',');
    m_unk_98 = XP_API_ATOI(number);
}

void GLXPlayerUser::processUserGameList(char *data)
{
    clearUserGameList();
    if (!data || XP_API_STRLEN(data) <= 0)
        return;

    char game[256];
    memset(game, 0, sizeof(game));
    char number[8];
    memset(number, 0, sizeof(number));
    getValue(data, game, 0, '|');
    int first = 1;
    if (XP_API_STRCMP(game, "n") == 0) {
        m_unk_C0 = new char[16];
        getValue(data, m_unk_C0, 1, '|');
        first = 2;
    }
    m_numberUserGameList = 1;
    for (int i = 0; i < XP_API_STRLEN(data); ++i) {
        if (data[i] == '|')
            ++m_numberUserGameList;
    }
    m_numberUserGameList -= first - 1;
    first = first > 1 ? first : 0;

    m_unk_70 = new char *[m_numberUserGameList];
    m_unk_74 = new char *[m_numberUserGameList];
    m_unk_78 = new int[m_numberUserGameList];
    for (int i = 0; i < m_numberUserGameList; ++i) {
        XP_API_MEMSET(game, 0, sizeof(game));
        getValue(data, game, i + first, '|');
        m_unk_70[i] = new char[128];
        m_unk_74[i] = new char[128];
        XP_API_MEMSET(m_unk_70[i], 0, 128);
        getValue(game, m_unk_70[i], 0, '^');
        XP_API_MEMSET(m_unk_74[i], 0, 128);
        getValue(game, m_unk_74[i], 1, '^');
        XP_API_MEMSET(number, 0, sizeof(number));
        getValue(game, number, 2, '^');
        m_unk_78[i] = XP_API_ATOI(number);
    }
}

void GLXPlayerUser::processUserState(char *data)
{
    clearUserState();
    if (!data || XP_API_STRLEN(data) <= 0)
        return;

    char value[256];
    memset(value, 0, sizeof(value));
    getValue(data, value, 0, '|');
    if (XP_API_STRCMP(value, "n") == 0 || XP_API_STRCMP(value, "un") == 0) {
        m_unk_C0 = new char[16];
        getValue(data, m_unk_C0, 1, '|');
        XP_API_MEMSET(value, 0, sizeof(value));
        getValue(data, value, 2, '|');
        int index = 3;
        if (XP_API_STRCMP(value, "t") == 0) {
            XP_API_MEMSET(value, 0, sizeof(value));
            getValue(data, value, 3, '|');
            m_unk_84 = XP_API_ATOI(value);
            index = 4;
        }
        XP_API_MEMSET(value, 0, sizeof(value));
        getValue(data, value, index++, '|');
        m_unk_88 = new char[16];
        XP_API_MEMSET(m_unk_88, 0, 16);
        getValue(data, m_unk_88, index++, '|');
        XP_API_MEMSET(value, 0, sizeof(value));
        getValue(data, value, index++, '|');
        if (XP_API_STRCMP(value, "a") == 0) {
            XP_API_MEMSET(value, 0, sizeof(value));
            getValue(data, value, index, '|');
            m_unk_80 = XP_API_ATOI(value);
        }
    } else if (XP_API_STRCMP(value, "t") == 0) {
        XP_API_MEMSET(value, 0, sizeof(value));
        getValue(data, value, 1, '|');
        m_unk_84 = XP_API_ATOI(value);
        XP_API_MEMSET(value, 0, sizeof(value));
        getValue(data, value, 2, '|');
        m_unk_88 = new char[16];
        XP_API_MEMSET(m_unk_88, 0, 16);
        getValue(data, m_unk_88, 3, '|');
        XP_API_MEMSET(value, 0, sizeof(value));
        getValue(data, value, 4, '|');
        if (XP_API_STRCMP(value, "a") == 0) {
            XP_API_MEMSET(value, 0, sizeof(value));
            getValue(data, value, 5, '|');
            m_unk_80 = XP_API_ATOI(value);
        }
    }
}

void GLXPlayerUser::processUserInformation(char *data)
{
    clearUserInformation();
    if (!data || XP_API_STRLEN(data) <= 0)
        return;

    char value[256];
    memset(value, 0, sizeof(value));
    getValue(data, value, 0, '|');
    int index = 0;
    if (XP_API_STRCMP(value, "n") == 0) {
        m_unk_C0 = new char[16];
        getValue(data, m_unk_C0, 1, '|');
        index = 2;
    }
    ++index;
    char number[32] = {0};
    m_unk_40 = new char[16];
    getValue(data, m_unk_40, index, '|');
    index += 2;
    m_unk_44 = new char[16];
    getValue(data, m_unk_44, index, '|');
    index += 2;
    m_unk_4C = new char[128];
    getValue(data, m_unk_4C, index, '|');
    index += 2;
    XP_API_MEMSET(value, 0, sizeof(value));
    getValue(data, value, index, '|');
    m_unk_50 = XP_API_ATOI(value) != 0;
    index += 2;
    m_unk_54 = new char[128];
    getValue(data, m_unk_54, index, '|');
    index += 2;
    m_unk_A4 = new char[128];
    XP_API_MEMSET(m_unk_A4, 0, 128);
    getValue(data, m_unk_A4, index, '|');
    index += 2;
    m_unk_AC = new char[128];
    XP_API_MEMSET(m_unk_AC, 0, 128);
    getValue(data, m_unk_AC, index, '|');
    index += 2;
    XP_API_MEMSET(number, 0, sizeof(number));
    getValue(data, number, index, '|');
    m_unk_8C = XP_API_ATOI(number);
    index += 2;
    m_unk_58 = new char[128];
    getValue(data, m_unk_58, index, '|');
    index += 2;
    m_unk_5C = new char[128];
    getValue(data, m_unk_5C, index, '|');
    index += 2;
    XP_API_MEMSET(value, 0, sizeof(value));
    getValue(data, value, index, '|');
    m_unk_60 = XP_API_ATOI(value) != 0;
    index += 2;
    m_unk_64 = new char[128];
    getValue(data, m_unk_64, index, '|');
    index += 2;
    XP_API_MEMSET(number, 0, sizeof(number));
    getValue(data, number, index, '|');
    m_unk_68 = XP_API_ATOI(number);
    index += 2;
    XP_API_MEMSET(number, 0, sizeof(number));
    getValue(data, number, index, '|');
    m_unk_6C = XP_API_ATOI(number);
}

void GLXPlayerUser::processUserBestScore(char *data)
{
    if (!data || XP_API_STRLEN(data) <= 0)
        return;

    char value[256];
    memset(value, 0, sizeof(value));
    getValue(data, value, 0, '|');
    int first = 0;
    if (XP_API_STRCMP(value, "n") == 0) {
        m_unk_C0 = new char[16];
        getValue(data, m_unk_C0, 1, '|');
        first = 2;
    }
    getValue(data, value, first, '|');
    m_unk_A0 = XP_API_ATOI(value);
}

void GLXPlayerUser::processUserAvatar(char *data)
{
    if (!data || XP_API_STRLEN(data) <= 0)
        return;

    char *value = new char[32];
    XP_API_MEMSET(value, 0, 32);
    getValue(data, value, 0, '|');
    if (XP_API_STRCMP(value, "n") == 0) {
        if (m_unk_C0) {
            delete[] m_unk_C0;
            m_unk_C0 = 0;
        }
        m_unk_C0 = new char[16];
        getValue(data, m_unk_C0, 1, '|');
        XP_API_MEMSET(value, 0, 32);
        getValue(data, value, 2, '|');
        int index = 3;
        if (XP_API_STRCMP(value, "d") == 0) {
            if (m_unk_A8) {
                delete[] m_unk_A8;
                m_unk_A8 = 0;
            }
            m_unk_A8 = new char[32];
            XP_API_MEMSET(m_unk_A8, 0, 32);
            getValue(data, m_unk_A8, 3, '|');
            index = 4;
        }
        XP_API_MEMSET(value, 0, 32);
        getValue(data, value, index, '|');
        if (XP_API_STRCMP(value, "t") == 0) {
            if (m_unk_B0) {
                delete[] m_unk_B0;
                m_unk_B0 = 0;
            }
            m_unk_B0 = new char[32];
            XP_API_MEMSET(m_unk_B0, 0, 32);
            getValue(data, m_unk_B0, index + 1, '|');
        }
    } else {
        int index = 1;
        if (XP_API_STRCMP(value, "d") == 0) {
            if (m_unk_A4) {
                delete[] m_unk_A4;
                m_unk_A4 = 0;
            }
            m_unk_A4 = new char[32];
            XP_API_MEMSET(m_unk_A4, 0, 32);
            getValue(data, m_unk_A4, 1, '|');
            index = 2;
        }
        XP_API_MEMSET(value, 0, 32);
        getValue(data, value, index, '|');
        if (XP_API_STRCMP(value, "t") == 0) {
            if (m_unk_AC) {
                delete[] m_unk_AC;
                m_unk_AC = 0;
            }
            m_unk_AC = new char[32];
            XP_API_MEMSET(m_unk_AC, 0, 32);
            getValue(data, m_unk_AC, index + 1, '|');
        }
    }
    if (value)
        delete value;
}

void GLXPlayerUser::processDownloadAvatar(char *data)
{
    if (m_userAvatarData) {
        delete m_userAvatarData;
        m_userAvatarData = 0;
    }
    if (!data || XP_API_STRLEN(data) <= 0)
        return;

    int length = XP_API_STRLEN(data) + 1;
    char *value = new char[length];
    XP_API_MEMSET(value, 0, length);
    getValue(data, value, 0, '|');
    if (XP_API_STRCMP(value, "n") == 0) {
        m_unk_C0 = new char[16];
        getValue(data, m_unk_C0, 1, '|');
        m_unk_B8 = new char[length];
        XP_API_MEMSET(m_unk_B8, 0, length);
        getValue(data, m_unk_B8, 2, '|');
    } else {
        m_userAvatarData = XP_API_STRNEW(value);
    }
    if (value)
        delete value;
}

void GLXPlayerUser::processUserData(char *data)
{
    if (m_unk_BC) {
        delete m_unk_BC;
        m_unk_BC = 0;
    }
    if (!data || XP_API_STRLEN(data) <= 0)
        return;

    int length = XP_API_STRLEN(data) + 1;
    char *value = new char[length];
    XP_API_MEMSET(value, 0, length);
    getValue(data, value, 0, '|');
    int first = 0;
    if (XP_API_STRCMP(value, "n") == 0) {
        m_unk_C0 = new char[16];
        getValue(data, m_unk_C0, 1, '|');
        first = 2;
    }
    m_unk_BC = new char[length];
    XP_API_MEMSET(m_unk_BC, 0, length);
    getValue(data, m_unk_BC, first, '|');
    if (value)
        delete value;
}

void GLXPlayerUser::processUserAvatarList(char *data)
{
    clearAvatarList();
    if (!data || XP_API_STRLEN(data) <= 0)
        return;

    m_unk_110 = 1;
    for (int i = 0; i < XP_API_STRLEN(data); ++i) {
        if (data[i] == '|')
            ++m_unk_110;
    }

    m_unk_104 = new char *[m_unk_110];
    m_unk_108 = new char *[m_unk_110];
    m_unk_10C = new int[m_unk_110];
    char avatar[128];
    memset(avatar, 0, sizeof(avatar));
    char number[32];
    memset(number, 0, sizeof(number));
    for (int i = 0; i < m_unk_110; ++i) {
        XP_API_MEMSET(avatar, 0, sizeof(avatar));
        getValue(data, avatar, i, '|');
        m_unk_104[i] = new char[32];
        m_unk_108[i] = new char[32];
        m_unk_10C[i] = 0;
        getValue(avatar, m_unk_104[i], 0, '^');
        getValue(avatar, m_unk_108[i], 1, '^');
        XP_API_MEMSET(number, 0, sizeof(number));
        getValue(avatar, number, 2, '^');
        m_unk_10C[i] = XP_API_ATOI(number);
    }
}

void GLXPlayerUser::processUserGameIcon(char *data)
{
    if (m_unk_C4) {
        delete[] m_unk_C4;
        m_unk_C4 = 0;
    }
    if (!data || XP_API_STRLEN(data) <= 0)
        return;

    XP_API_PARSE_DATA_NEW(data, &m_unk_C4, 1, '|');
    XP_API_PARSE_DATA(data, m_unk_D8, 3, '|');
    char buffer[32] = {0};
    XP_API_MEMSET(buffer, 0, sizeof(buffer));
    XP_API_PARSE_DATA(data, buffer, 5, '|');
    m_unk_E0 = XP_API_ATOI(buffer);
}

void GLXPlayerUser::processUserTrophyIcon(char *data)
{
    if (!data || XP_API_STRLEN(data) <= 0)
        return;

    if (m_unk_D0 == 0) {
        if (m_unk_C8) {
            delete[] m_unk_C8;
            m_unk_C8 = 0;
        }
        m_unk_C8 = XP_API_STRNEW(data);
    } else if (m_unk_D0 == 1) {
        if (m_unk_CC) {
            delete[] m_unk_CC;
            m_unk_CC = 0;
        }
        m_unk_CC = XP_API_STRNEW(data);
    } else if (m_unk_D0 == 2) {
        if (m_unk_C8) {
            delete[] m_unk_C8;
            m_unk_C8 = 0;
        }
        if (m_unk_CC) {
            delete[] m_unk_CC;
            m_unk_CC = 0;
        }
        XP_API_PARSE_DATA_NEW(data, &m_unk_CC, 1, '|');
        XP_API_PARSE_DATA_NEW(data, &m_unk_C8, 3, '|');
    }
}

void GLXPlayerUser::processGetADV_RSS(char *xml)
{
    slim::XmlDocument document;
    document.loadFromMemory(xml, XP_API_STRLEN(xml));
    slim::XmlNode *node = document.findChild("rss");
    if (node)
        m_unk_E4.read(node);
}

void GLXPlayerUser::processGetPromo_RSS(char *xml)
{
    slim::XmlDocument document;
    document.loadFromMemory(xml, XP_API_STRLEN(xml));
    slim::XmlNode *node = document.findChild("rss");
    if (node)
        m_unk_F4.read(node);
}

void GLXPlayerUser::processRssAttachment(char *text)
{
    if (m_unk_F0) {
        delete m_unk_F0;
        m_unk_F0 = 0;
    }
    if (text && XP_API_STRLEN(text) > 0)
        m_unk_F0 = XP_API_STRNEW(text);
}

void GLXPlayerUser::processPromoAttachment(char *text)
{
    if (m_unk_100) {
        delete m_unk_100;
        m_unk_100 = 0;
    }
    if (text && XP_API_STRLEN(text) > 0)
        m_unk_100 = XP_API_STRNEW(text);
}

void GLXPlayerUser::processUserChatWarning(char *text)
{
    if (m_unk_114) {
        delete[] m_unk_114;
        m_unk_114 = 0;
    }
    if (!text)
        return;
    if (XP_API_STRLEN(text) <= 0)
        return;

    int length = XP_API_STRLEN(text);
    m_unk_114 = new char[length + 1];
    XP_API_MEMCPY(m_unk_114, text, length);
    m_unk_114[length] = '\0';
}

void GLXPlayerUser::clearUserGameList()
{
    if (m_unk_70) {
        for (int index = 0; index < m_numberUserGameList; ++index) {
            if (m_unk_70[index]) {
                delete[] m_unk_70[index];
                m_unk_70[index] = 0;
            }
        }
        delete[] m_unk_70;
        m_unk_70 = 0;
    }
    if (m_unk_74) {
        for (int index = 0; index < m_numberUserGameList; ++index) {
            if (m_unk_74[index]) {
                delete[] m_unk_74[index];
                m_unk_74[index] = 0;
            }
        }
        delete[] m_unk_74;
        m_unk_74 = 0;
    }
    if (m_unk_78) {
        delete m_unk_78;
        m_unk_78 = 0;
    }
    if (m_unk_C0) {
        delete[] m_unk_C0;
        m_unk_C0 = 0;
    }
    m_numberUserGameList = 0;
}

void GLXPlayerUser::clearUserState()
{
    if (m_unk_88) {
        delete m_unk_88;
        m_unk_88 = 0;
    }
    if (m_unk_C0) {
        delete[] m_unk_C0;
        m_unk_C0 = 0;
    }
    m_unk_84 = -1;
    m_unk_80 = -1;
}

void GLXPlayerUser::clearAvatarList()
{
    if (m_unk_104) {
        for (int index = 0; index < m_unk_110; ++index) {
            if (m_unk_104[index]) {
                delete[] m_unk_104[index];
                m_unk_104[index] = 0;
            }
        }
        delete[] m_unk_104;
        m_unk_104 = 0;
    }
    if (m_unk_108) {
        for (int index = 0; index < m_unk_110; ++index) {
            if (m_unk_108[index]) {
                delete[] m_unk_108[index];
                m_unk_108[index] = 0;
            }
        }
        delete[] m_unk_108;
        m_unk_108 = 0;
    }
    if (m_unk_10C) {
        delete m_unk_10C;
        m_unk_10C = 0;
    }
    m_unk_110 = 0;
}

void GLXPlayerUser::clearUserInformation()
{
    if (m_unk_40) {
        delete[] m_unk_40;
        m_unk_40 = 0;
    }
    if (m_unk_44) {
        delete[] m_unk_44;
        m_unk_44 = 0;
    }
    if (m_unk_4C) {
        delete[] m_unk_4C;
        m_unk_4C = 0;
    }
    if (m_unk_54) {
        delete[] m_unk_54;
        m_unk_54 = 0;
    }
    if (m_unk_58) {
        delete[] m_unk_58;
        m_unk_58 = 0;
    }
    if (m_unk_5C) {
        delete[] m_unk_5C;
        m_unk_5C = 0;
    }
    if (m_unk_64) {
        delete[] m_unk_64;
        m_unk_64 = 0;
    }
    if (m_unk_C0) {
        delete[] m_unk_C0;
        m_unk_C0 = 0;
    }
    if (m_unk_A4) {
        delete[] m_unk_A4;
        m_unk_A4 = 0;
    }
    if (m_unk_AC) {
        delete[] m_unk_AC;
        m_unk_AC = 0;
    }
    m_unk_68 = 0;
    m_unk_6C = 0;
    m_unk_50 = false;
    m_unk_60 = false;
}

char *GLXPlayerUser::getUserAvatarData()
{
    return m_userAvatarData;
}

wchar_t *GLXPlayerUser::getUserGameName(int index)
{
    if (index >= 0 && m_unk_74 != 0)
        return reinterpret_cast<wchar_t *>(m_unk_74[index]);
    return 0;
}

int GLXPlayerUser::getNumberUserGameList()
{
    return m_numberUserGameList;
}
