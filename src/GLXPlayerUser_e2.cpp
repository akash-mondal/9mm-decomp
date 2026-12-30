// game/GLXPlayerUser_e2.cpp
#include "game/GLXPlayerUser.h"

#include <cstdio>
#include <cstring>

extern "C" {
int getValue(char *, char *, int, int);
int XP_API_STRLEN(char *);
int XP_API_ATOI(char *);
int XP_API_STRCMP(char *, char *);
void XP_API_MEMSET(void *, int, unsigned int);
void XP_DEBUG_OUT(const char *, ...);
char *XP_API_STRCAT(char *, char *);
}

void GLXPlayerUser::processUserBestScore(char *data)
{
    char value[256];

    if (data != NULL && XP_API_STRLEN(data) > 0)
    {
        memset(value, 0, sizeof(value));
        getValue(data, value, 0, 124);

        int offset = 0;
        if (XP_API_STRCMP(value, "n") == 0)
        {
            m_unk_C0 = new char[16];
            getValue(data, m_unk_C0, 1, 124);
            offset = 2;
        }

        getValue(data, value, offset, 124);
        m_unk_A0 = XP_API_ATOI(value);
    }
}

bool GLXPlayerUser::sendSetUserState(int state)
{
    char buffer[4096];

    if (static_cast<unsigned int>(state - 2) > 1)
    {
        (*(void (**)(GLXPlayerObserver *, unsigned int, unsigned int))
            (*(int *)m_glxPlayerObserver + 0xc))(m_glxPlayerObserver, 0x61, 0xffffff9c);
        return false;
    }

    XP_API_MEMSET(buffer, 0, sizeof(buffer));
    sprintf(buffer, "f|%d|i|%d|u|%s|a|%d|", 0x61, m_ggi, m_uid, state);
    XP_DEBUG_OUT("GLXPlayerUser::sendSetUserState -> buffer = %s\n", buffer);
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

bool GLXPlayerUser::sendGetUserAvatar(char *avatar, bool includeName)
{
    char buffer[4096];
    char avatarPart[128];

    XP_API_MEMSET(buffer, 0, sizeof(buffer));
    sprintf(buffer, "f|%d|i|%d|u|%s|", 0x46, m_ggi, m_uid);
    if (avatar)
    {
        memset(avatarPart, 0, sizeof(avatarPart));
        sprintf(avatarPart, includeName ? "un|%s|" : "n|%s|", avatar);
        XP_API_STRCAT(buffer, avatarPart);
    }
    XP_DEBUG_OUT("GLXPlayerUser::sendGetUserAvatar before String2Blob -> buffer = %s\n", buffer);
    return SendByGet(buffer);
}
