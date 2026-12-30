#include "game/GLXPlayerUser.h"
#include "slim/XmlDocument.h"

extern "C" int XP_API_STRLEN(const char *text);
extern "C" void *XP_API_MEMCPY(void *destination, const void *source, size_t count);
extern "C" void *XP_API_MEMSET(void *destination, int value, size_t count);
extern "C" char *XP_API_STRNEW(const char *text);
extern "C" void XP_API_PARSE_DATA_NEW(char *text, char **value, int index, int separator);
extern "C" void XP_API_PARSE_DATA(char *text, void *value, int index, int separator);
extern "C" int XP_API_ATOI(const char *text);

struct rss {
    void read(const slim::XmlNode *node);
};

int GLXPlayerUser::getNumberUserGameList()
{
    return m_numberUserGameList;
}

wchar_t *GLXPlayerUser::getUserGameName(int index)
{
    if (index >= 0 && m_unk_74 != NULL)
        return m_unk_74[index];
    return NULL;
}

int GLXPlayerUser::getUserAvatarData()
{
    return m_userAvatarData;
}

void GLXPlayerUser::clearUserInformation()
{
    if (m_unk_40) {
        delete[] m_unk_40;
        m_unk_40 = NULL;
    }
    if (m_unk_44) {
        delete[] m_unk_44;
        m_unk_44 = NULL;
    }
    if (m_unk_4C) {
        delete[] m_unk_4C;
        m_unk_4C = NULL;
    }
    if (m_unk_54) {
        delete[] m_unk_54;
        m_unk_54 = NULL;
    }
    if (m_unk_58) {
        delete[] m_unk_58;
        m_unk_58 = NULL;
    }
    if (m_unk_5C) {
        delete[] m_unk_5C;
        m_unk_5C = NULL;
    }
    if (m_unk_64) {
        delete[] m_unk_64;
        m_unk_64 = NULL;
    }
    if (m_unk_C0) {
        delete[] m_unk_C0;
        m_unk_C0 = NULL;
    }
    if (m_unk_A4) {
        delete[] m_unk_A4;
        m_unk_A4 = NULL;
    }
    if (m_unk_AC) {
        delete[] m_unk_AC;
        m_unk_AC = NULL;
    }
    m_unk_68 = 0;
    m_unk_6C = 0;
    m_unk_50 = false;
    m_unk_60 = false;
}

void GLXPlayerUser::clearAvatarList()
{
    if (m_unk_104) {
        for (int index = 0; index < m_unk_110; ++index) {
            if (m_unk_104[index]) {
                delete[] m_unk_104[index];
                m_unk_104[index] = NULL;
            }
        }
        delete[] m_unk_104;
        m_unk_104 = NULL;
    }
    if (m_unk_108) {
        for (int index = 0; index < m_unk_110; ++index) {
            if (m_unk_108[index]) {
                delete[] m_unk_108[index];
                m_unk_108[index] = NULL;
            }
        }
        delete[] m_unk_108;
        m_unk_108 = NULL;
    }
    if (m_unk_10C) {
        delete m_unk_10C;
        m_unk_10C = NULL;
    }
    m_unk_110 = 0;
}

void GLXPlayerUser::clearUserState()
{
    if (m_unk_88) {
        delete m_unk_88;
        m_unk_88 = NULL;
    }
    if (m_unk_C0) {
        delete[] m_unk_C0;
        m_unk_C0 = NULL;
    }
    m_unk_84 = -1;
    m_unk_80 = -1;
}

void GLXPlayerUser::clearUserGameList()
{
    if (m_unk_70) {
        for (int index = 0; index < m_numberUserGameList; ++index) {
            if (m_unk_70[index]) {
                delete[] m_unk_70[index];
                m_unk_70[index] = NULL;
            }
        }
        delete[] m_unk_70;
        m_unk_70 = NULL;
    }
    if (m_unk_74) {
        for (int index = 0; index < m_numberUserGameList; ++index) {
            if (m_unk_74[index]) {
                delete[] m_unk_74[index];
                m_unk_74[index] = NULL;
            }
        }
        delete[] m_unk_74;
        m_unk_74 = NULL;
    }
    if (m_unk_78) {
        delete m_unk_78;
        m_unk_78 = NULL;
    }
    if (m_unk_C0) {
        delete[] m_unk_C0;
        m_unk_C0 = NULL;
    }
    m_numberUserGameList = 0;
}

void GLXPlayerUser::processUserChatWarning(char *text)
{
    if (m_unk_114) {
        delete[] m_unk_114;
        m_unk_114 = NULL;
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

void GLXPlayerUser::processPromoAttachment(char *text)
{
    if (m_unk_100) {
        delete m_unk_100;
        m_unk_100 = NULL;
    }
    if (text && XP_API_STRLEN(text) > 0)
        m_unk_100 = XP_API_STRNEW(text);
}

void GLXPlayerUser::processRssAttachment(char *text)
{
    if (m_unk_F0) {
        delete m_unk_F0;
        m_unk_F0 = NULL;
    }
    if (text && XP_API_STRLEN(text) > 0)
        m_unk_F0 = XP_API_STRNEW(text);
}

void GLXPlayerUser::processGetPromo_RSS(char *xml)
{
    slim::XmlDocument document;
    document.loadFromMemory(xml, XP_API_STRLEN(xml));
    slim::XmlNode *node = document.findChild("rss");
    if (node)
        reinterpret_cast<rss *>(&m_unk_F4)->read(node);
}

void GLXPlayerUser::processGetADV_RSS(char *xml)
{
    slim::XmlDocument document;
    document.loadFromMemory(xml, XP_API_STRLEN(xml));
    slim::XmlNode *node = document.findChild("rss");
    if (node)
        reinterpret_cast<rss *>(&m_unk_E4)->read(node);
}

void GLXPlayerUser::processUserTrophyIcon(char *data)
{
    if (!data || XP_API_STRLEN(data) <= 0)
        return;

    switch (m_unk_D0) {
    case 0:
        if (m_unk_C8) {
            delete[] m_unk_C8;
            m_unk_C8 = NULL;
        }
        m_unk_C8 = XP_API_STRNEW(data);
        break;
    case 1:
        if (m_unk_CC) {
            delete[] m_unk_CC;
            m_unk_CC = NULL;
        }
        m_unk_CC = XP_API_STRNEW(data);
        break;
    case 2:
        if (m_unk_C8) {
            delete[] m_unk_C8;
            m_unk_C8 = NULL;
        }
        if (m_unk_CC) {
            delete[] m_unk_CC;
            m_unk_CC = NULL;
        }
        XP_API_PARSE_DATA_NEW(data, &m_unk_CC, 1, '|');
        XP_API_PARSE_DATA_NEW(data, &m_unk_C8, 3, '|');
        break;
    }
}

void GLXPlayerUser::processUserGameIcon(char *data)
{
    if (m_unk_C4) {
        delete[] m_unk_C4;
        m_unk_C4 = NULL;
    }
    if (!data || XP_API_STRLEN(data) <= 0)
        return;

    XP_API_PARSE_DATA_NEW(data, &m_unk_C4, 1, '|');
    XP_API_PARSE_DATA(data, &pad_D4[4], 3, '|');
    char buffer[32] = {};
    XP_API_MEMSET(buffer, 0, sizeof(buffer));
    XP_API_PARSE_DATA(data, buffer, 5, '|');
    m_unk_E0 = XP_API_ATOI(buffer);
}
