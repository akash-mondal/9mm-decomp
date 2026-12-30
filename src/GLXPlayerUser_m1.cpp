#include "game/GLXPlayerUser.h"
#include <cstring>

extern "C" int getValue(const char *src, char *dst, int index, char delim);
extern "C" int XP_API_STRLEN(const char *s);
extern "C" int XP_API_ATOI(const char *s);
extern "C" double XP_API_ATOF(const char *s);
extern "C" int XP_API_STRCMP(const char *a, const char *b);
extern "C" void XP_API_MEMSET(void *p, int val, unsigned int size);
extern "C" char *XP_API_STRNEW(const char *s);

int GLXPlayerUser::processUserAvatarList(char *data)
{
    clearAvatarList();
    if (!data || XP_API_STRLEN(data) <= 0)
        return 0;

    m_unk_110 = 1;
    for (int i = 0; i < XP_API_STRLEN(data); ++i)
    {
        if (data[i] == '|')
            ++m_unk_110;
    }

    char **names = new char *[m_unk_110];
    char **urls = new char *[m_unk_110];
    int *ids = new int[m_unk_110];
    m_unk_104 = reinterpret_cast<glitch::core::stringw *>(names);
    m_unk_108 = reinterpret_cast<glitch::core::stringw *>(urls);
    m_unk_10C = reinterpret_cast<glitch::core::stringw *>(ids);

    char itemBuf[128];
    char idBuf[32];
    memset(itemBuf, 0, sizeof(itemBuf));
    memset(idBuf, 0, sizeof(idBuf));

    for (int i = 0; i < m_unk_110; ++i)
    {
        XP_API_MEMSET(itemBuf, 0, sizeof(itemBuf));
        getValue(data, itemBuf, i, '|');
        reinterpret_cast<char **>(m_unk_104)[i] = new char[32];
        reinterpret_cast<char **>(m_unk_108)[i] = new char[32];
        reinterpret_cast<int *>(m_unk_10C)[i] = 0;
        getValue(itemBuf, reinterpret_cast<char **>(m_unk_104)[i], 0, '^');
        getValue(itemBuf, reinterpret_cast<char **>(m_unk_108)[i], 1, '^');
        XP_API_MEMSET(idBuf, 0, sizeof(idBuf));
        getValue(itemBuf, idBuf, 2, '^');
        reinterpret_cast<int *>(m_unk_10C)[i] = XP_API_ATOI(idBuf);
    }

    return 0;
}

void GLXPlayerUser::processUserData(char *data)
{
    if (m_unk_BC)
    {
        operator delete(m_unk_BC);
        m_unk_BC = 0;
    }

    if (!data || XP_API_STRLEN(data) <= 0)
        return;

    unsigned int bufLen = static_cast<unsigned int>(XP_API_STRLEN(data) + 1);
    char *tmp = new char[bufLen];
    XP_API_MEMSET(tmp, 0, bufLen);
    getValue(data, tmp, 0, '|');

    int valueIdx = 0;
    if (XP_API_STRCMP(tmp, "n") == 0)
    {
        char *errBuf = new char[16];
        m_unk_C0 = reinterpret_cast<glitch::core::stringw *>(errBuf);
        getValue(data, errBuf, 1, '|');
        valueIdx = 2;
    }

    char *out = new char[bufLen];
    m_unk_BC = reinterpret_cast<glitch::core::stringw *>(out);
    XP_API_MEMSET(out, 0, bufLen);
    getValue(data, out, valueIdx, '|');

    if (tmp)
        operator delete(tmp);
}

void GLXPlayerUser::processDownloadAvatar(char *data)
{
    if (m_userAvatarData)
    {
        operator delete(reinterpret_cast<void *>(m_userAvatarData));
        m_userAvatarData = 0;
    }

    if (!data || XP_API_STRLEN(data) <= 0)
        return;

    unsigned int bufLen = static_cast<unsigned int>(XP_API_STRLEN(data) + 1);
    char *tmp = new char[bufLen];
    XP_API_MEMSET(tmp, 0, bufLen);
    getValue(data, tmp, 0, '|');

    if (XP_API_STRCMP(tmp, "n") == 0)
    {
        char *errBuf = new char[16];
        m_unk_C0 = reinterpret_cast<glitch::core::stringw *>(errBuf);
        getValue(data, errBuf, 1, '|');

        char *urlBuf = new char[bufLen];
        m_unk_B8 = reinterpret_cast<glitch::core::stringw *>(urlBuf);
        XP_API_MEMSET(urlBuf, 0, bufLen);
        getValue(data, urlBuf, 2, '|');
    }
    else
    {
        m_userAvatarData = static_cast<int>(reinterpret_cast<unsigned long>(XP_API_STRNEW(tmp)));
    }

    if (tmp)
        operator delete(tmp);
}

void GLXPlayerUser::processUserAvatar(char *data)
{
    if (!data || XP_API_STRLEN(data) <= 0)
        return;

    char *tmp = new char[32];
    XP_API_MEMSET(tmp, 0, 32);
    getValue(data, tmp, 0, '|');

    if (XP_API_STRCMP(tmp, "n") == 0)
    {
        if (m_unk_C0)
        {
            delete[] reinterpret_cast<char *>(m_unk_C0);
            m_unk_C0 = 0;
        }
        char *errBuf = new char[16];
        m_unk_C0 = reinterpret_cast<glitch::core::stringw *>(errBuf);
        getValue(data, errBuf, 1, '|');

        XP_API_MEMSET(tmp, 0, 32);
        getValue(data, tmp, 2, '|');
        int idx = 3;
        if (XP_API_STRCMP(tmp, "d") == 0)
        {
            if (m_unk_A8)
            {
                delete[] reinterpret_cast<char *>(m_unk_A8);
                m_unk_A8 = 0;
            }
            char *dBuf = new char[32];
            m_unk_A8 = reinterpret_cast<glitch::core::stringw *>(dBuf);
            XP_API_MEMSET(dBuf, 0, 32);
            getValue(data, dBuf, 3, '|');
            idx = 4;
        }

        XP_API_MEMSET(tmp, 0, 32);
        getValue(data, tmp, idx, '|');
        if (XP_API_STRCMP(tmp, "t") == 0)
        {
            if (m_unk_B0)
            {
                delete[] reinterpret_cast<char *>(m_unk_B0);
                m_unk_B0 = 0;
            }
            char *tBuf = new char[32];
            m_unk_B0 = reinterpret_cast<glitch::core::stringw *>(tBuf);
            XP_API_MEMSET(tBuf, 0, 32);
            getValue(data, tBuf, idx + 1, '|');
        }
    }
    else
    {
        int idx = 1;
        if (XP_API_STRCMP(tmp, "d") == 0)
        {
            if (m_unk_A4)
            {
                delete[] reinterpret_cast<char *>(m_unk_A4);
                m_unk_A4 = 0;
            }
            char *dBuf = new char[32];
            m_unk_A4 = reinterpret_cast<glitch::core::stringw *>(dBuf);
            XP_API_MEMSET(dBuf, 0, 32);
            getValue(data, dBuf, 1, '|');
            idx = 2;
        }

        XP_API_MEMSET(tmp, 0, 32);
        getValue(data, tmp, idx, '|');
        if (XP_API_STRCMP(tmp, "t") == 0)
        {
            if (m_unk_AC)
            {
                delete[] reinterpret_cast<char *>(m_unk_AC);
                m_unk_AC = 0;
            }
            char *tBuf = new char[32];
            m_unk_AC = reinterpret_cast<glitch::core::stringw *>(tBuf);
            XP_API_MEMSET(tBuf, 0, 32);
            getValue(data, tBuf, idx + 1, '|');
        }
    }

    if (tmp)
        operator delete(tmp);
}

void GLXPlayerUser::processUserGameList(char *data)
{
    clearUserGameList();
    if (!data || XP_API_STRLEN(data) <= 0)
        return;

    char itemBuf[256];
    char idBuf[8];
    memset(itemBuf, 0, sizeof(itemBuf));
    memset(idBuf, 0, sizeof(idBuf));

    getValue(data, itemBuf, 0, '|');
    int skip = 1;
    if (XP_API_STRCMP(itemBuf, "n") == 0)
    {
        char *errBuf = new char[16];
        m_unk_C0 = reinterpret_cast<glitch::core::stringw *>(errBuf);
        getValue(data, errBuf, 1, '|');
        skip = 2;
    }

    m_numberUserGameList = 1;
    for (int i = 0; i < XP_API_STRLEN(data); ++i)
    {
        if (data[i] == '|')
            ++m_numberUserGameList;
    }
    m_numberUserGameList -= (skip - 1);

    int startIdx = (skip >= 2) ? skip : 0;
    m_unk_70 = reinterpret_cast<glitch::core::stringw *>(new char *[m_numberUserGameList]);
    m_unk_74 = reinterpret_cast<glitch::core::stringw *>(new char *[m_numberUserGameList]);
    m_unk_78 = reinterpret_cast<glitch::core::stringw *>(new int[m_numberUserGameList]);

    for (int i = 0; i < m_numberUserGameList; ++i)
    {
        XP_API_MEMSET(itemBuf, 0, sizeof(itemBuf));
        getValue(data, itemBuf, i + startIdx, '|');
        char *nameBuf = new char[128];
        char *codeBuf = new char[128];
        reinterpret_cast<char **>(m_unk_70)[i] = nameBuf;
        reinterpret_cast<char **>(m_unk_74)[i] = codeBuf;
        XP_API_MEMSET(nameBuf, 0, 128);
        getValue(itemBuf, nameBuf, 0, '^');
        XP_API_MEMSET(codeBuf, 0, 128);
        getValue(itemBuf, codeBuf, 1, '^');
        XP_API_MEMSET(idBuf, 0, sizeof(idBuf));
        getValue(itemBuf, idBuf, 2, '^');
        reinterpret_cast<int *>(m_unk_78)[i] = XP_API_ATOI(idBuf);
    }
}

void GLXPlayerUser::processUserReputation(char *data)
{
    if (!data || XP_API_STRLEN(data) <= 0)
        return;

    char rowBuf[512];
    memset(rowBuf, 0, sizeof(rowBuf));
    getValue(data, rowBuf, 0, '|');

    int valueIdx = 0;
    if (XP_API_STRCMP(rowBuf, "n") == 0)
    {
        char *errBuf = new char[16];
        m_unk_C0 = reinterpret_cast<glitch::core::stringw *>(errBuf);
        getValue(data, errBuf, 1, '|');
        valueIdx = 2;
    }

    XP_API_MEMSET(rowBuf, 0, sizeof(rowBuf));
    getValue(data, rowBuf, valueIdx, '|');

    char fieldBuf[128];
    memset(fieldBuf, 0, sizeof(fieldBuf));

    XP_API_MEMSET(fieldBuf, 0, sizeof(fieldBuf));
    getValue(rowBuf, fieldBuf, 0, ',');
    m_unk_8C = XP_API_ATOF(fieldBuf);

    XP_API_MEMSET(fieldBuf, 0, sizeof(fieldBuf));
    getValue(rowBuf, fieldBuf, 1, ',');
    m_unk_94 = XP_API_ATOI(fieldBuf);

    XP_API_MEMSET(fieldBuf, 0, sizeof(fieldBuf));
    getValue(rowBuf, fieldBuf, 2, ',');
    m_unk_98 = XP_API_ATOI(fieldBuf);
}
