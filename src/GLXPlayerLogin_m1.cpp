#include "game/GLXPlayerLogin.h"
#include "game/GLXPlayerObserver.h"
#include "game/GLXPlayerSereverConfig.h"

extern "C" {
void getValue(char *, char *, int, char);
int XP_API_STRLEN(const char *);
int XP_API_ATOI(const char *);
void XP_API_MEMSET(void *, int, unsigned int);
void XP_API_STRCAT(char *, const char *);
void XP_DEBUG_OUT(const char *, ...);
}

int GLXPlayerLogin::processApplePushServer(char *response)
{
    if (response == 0 || XP_API_STRLEN(response) <= 0)
        return 0;

    if (m_unk_48) {
        delete m_unk_48;
        m_unk_48 = 0;
    }
    if (m_unk_50) {
        delete m_unk_50;
        m_unk_50 = 0;
    }
    if (m_unk_58) {
        delete m_unk_58;
        m_unk_58 = 0;
    }
    if (m_unk_5C) {
        delete m_unk_5C;
        m_unk_5C = 0;
    }
    if (m_unk_60) {
        delete m_unk_60;
        m_unk_60 = 0;
    }

    m_unk_48 = new char[0x20];
    m_unk_50 = new char[0x20];
    m_unk_58 = new char[0x100];
    m_unk_5C = new char[0x100];
    m_unk_60 = new char[0x100];
    XP_API_MEMSET(m_unk_48, 0, 0x20);
    XP_API_MEMSET(m_unk_58, 0, 0x100);
    XP_API_MEMSET(m_unk_5C, 0, 0x100);
    XP_API_MEMSET(m_unk_60, 0, 0x100);

    char value[16];
    XP_API_MEMSET(value, 0, 0x10);
    getValue(response, m_unk_48, 0, '|');
    getValue(response, value, 1, '|');
    m_unk_4C = XP_API_ATOI(value);
    getValue(response, m_unk_50, 2, '|');
    XP_API_MEMSET(value, 0, 0x10);
    getValue(response, value, 3, '|');
    m_unk_54 = XP_API_ATOI(value);
    getValue(response, m_unk_58, 4, '|');
    getValue(response, m_unk_5C, 5, '|');
    getValue(response, m_unk_60, 6, '|');
    return 0;
}

bool GLXPlayerLogin::sendRegister(char *a1, char *a2, char *a3, char *a4, bool a5,
                                  char *a6, bool a7, char *a8, bool a9)
{
    if (a1 == 0 || a2 == 0 || a3 == 0 || a4 == 0) {
        m_glxPlayerObserver->OnRequestFailure(0xb, -100);
        return false;
    }

    char buffer[4096];
    char part[128];
    XP_API_MEMSET(buffer, 0, 0x1000);
    sprintf(buffer, "f|%d|i|%d|u|%s|p|%s|e|%s|c|%s|ef|%d|o|%d|",
            0xb, m_ggi, a1, a2, a3, a4, (int)a5, (int)a7);
    if (a8) {
        memset(part, 0, 0x80);
        sprintf(part, "d|%s|", a8);
        XP_API_STRCAT(buffer, part);
    }
    if (a6) {
        memset(part, 0, 0x80);
        sprintf(part, "udid|%s|", a6);
        XP_API_STRCAT(buffer, part);
    }
    if (XP_API_STRLEN(GLXPlayerSereverConfig::GetGameVersion())) {
        memset(part, 0, 0x80);
        sprintf(part, "ver|%s|", GLXPlayerSereverConfig::GetGameVersion());
        XP_API_STRCAT(buffer, part);
    }
    memset(part, 0, 0x80);
    sprintf(part, "gllive|%d|", (int)a9);
    XP_API_STRCAT(buffer, part);
    XP_DEBUG_OUT("GLXPlayerUser::sendRegister before String2Blob -> buffer = %s\n", buffer);
    return SendByGet(buffer);
}

void GLXPlayerLogin::processGetProductInfo(char *response)
{
    if (response == 0 || XP_API_STRLEN(response) <= 0)
        return;

    clearProductInfo();
    m_unk_64++;
    for (int index = 0; index < XP_API_STRLEN(response); ++index) {
        if (response[index] == '|')
            m_unk_64++;
    }

    m_unk_6C = new int[m_unk_64];
    m_unk_70 = new char *[m_unk_64];
    for (int index = 0; index < m_unk_64; ++index) {
        char item[512];
        char value[16];
        XP_API_MEMSET(item, 0, 0x200);
        getValue(response, item, index, '|');
        XP_API_MEMSET(value, 0, 0x10);
        getValue(item, value, 0, '^');
        m_unk_68[index] = XP_API_ATOI(value);
        XP_API_MEMSET(value, 0, 0x10);
        getValue(item, value, 1, '^');
        m_unk_6C[index] = XP_API_ATOI(value);
        m_unk_70[index] = new char[0x100];
        XP_API_MEMSET(m_unk_70[index], 0, 0x100);
        getValue(item, m_unk_70[index], 2, '^');
    }
}

GLXPlayerLogin::~GLXPlayerLogin()
{
    m_unk_40 = false;
    m_unk_3C = 0;
    m_unk_44 = 0;
    if (m_unk_48) {
        delete m_unk_48;
        m_unk_48 = 0;
    }
    if (m_unk_50) {
        delete m_unk_50;
        m_unk_50 = 0;
    }
    if (m_unk_58) {
        delete m_unk_58;
        m_unk_58 = 0;
    }
    if (m_unk_5C) {
        delete m_unk_5C;
        m_unk_5C = 0;
    }
    if (m_unk_60) {
        delete m_unk_60;
        m_unk_60 = 0;
    }
    if (m_unk_78) {
        delete m_unk_78;
        m_unk_78 = 0;
    }
    if (m_unk_74) {
        delete m_unk_74;
        m_unk_74 = 0;
    }
    if (m_unk_7C) {
        delete m_unk_7C;
        m_unk_7C = 0;
    }
    if (m_unk_80) {
        delete m_unk_80;
        m_unk_80 = 0;
    }
    if (m_unk_84) {
        delete[] m_unk_84;
        m_unk_84 = 0;
    }
    if (m_unk_88) {
        delete m_unk_88;
        m_unk_88 = 0;
    }
    m_unk_8C = 0;
    m_unk_4C = 0;
    m_unk_54 = 0;
    clearProductInfo();
}
