#include "game/GLXPlayerWebComponent.h"
#include "game/GLXPlayerHttp.h"
#include "game/GLXPlayerObserver.h"
#include "game/GLXPlayerSereverConfig.h"

#include <cstring>

extern "C" {
int XP_API_PARSE_DATA(char *, char *, int, char);
int XP_API_STRLEN(const char *);
void XP_API_MEMCPY(void *, const void *, unsigned int);
void XP_API_MEMSET(void *, int, unsigned int);
char *XP_API_STRNEW(const char *);
int XP_API_STRCMP(const char *, const char *);
int XP_API_ATOI(const char *);
}

int GLXPlayerWebComponent::LoadConfig()
{
    int slash;
    int pathLength;
    int hostLength;
    int suffixLength;
    volatile int frame[4];
    frame[0] = 0;
    frame[1] = 0;
    frame[2] = 0;
    frame[3] = 0;
    char host[256];
    char path[256];
    memset(path, 0, sizeof(path));
    memset(host, 0, sizeof(host));

    m_unk_1C = XP_API_STRNEW(GLXPlayerSereverConfig::GetXPlayerURL());

    XP_API_MEMSET(path, 0, sizeof(path));
    XP_API_MEMSET(host, 0, sizeof(host));

    slash = XP_API_PARSE_DATA(m_unk_1C, path, 2, '/');
    XP_API_MEMSET(path, 0, sizeof(path));
    XP_API_MEMCPY(path, m_unk_1C + slash, XP_API_STRLEN(m_unk_1C) - slash);
    XP_API_PARSE_DATA(path, host, 0, '/');

    pathLength = XP_API_STRLEN(path);
    hostLength = XP_API_STRLEN(host);

    m_unk_10 = new char[hostLength + 1];
    XP_API_MEMSET(m_unk_10, 0, hostLength + 1);
    XP_API_MEMCPY(m_unk_10, host, hostLength);

    suffixLength = pathLength - hostLength;
    m_unk_14 = new char[suffixLength + 1];
    XP_API_MEMSET(m_unk_14, 0, suffixLength + 1);
    XP_API_MEMCPY(m_unk_14, path + hostLength, suffixLength);

    m_unk_18 = XP_API_STRNEW(GLXPlayerSereverConfig::GetPhpVer());
    m_ggi = GLXPlayerSereverConfig::GetGgi();
    return 1;
}

bool GLXPlayerWebComponent::OnUpdateParse()
{
    int responseLength = m_glxPlayerHttp->GetResponseLen();
    char *response = reinterpret_cast<char *>(m_glxPlayerHttp->GetResponse());
    m_unk_24 = response;
    m_unk_28 = responseLength;
    if (response == 0 || responseLength == 0) {
        m_glxPlayerObserver->OnNetworkError();
        return false;
    }

    char token[4096];
    XP_API_MEMSET(token, 0, sizeof(token));
    GetNextResponseToken(token);

    int updateCode;
    if (XP_API_STRCMP(token, "f") == 0) {
        XP_API_MEMSET(token, 0, sizeof(token));
        GetNextResponseToken(token);
        updateCode = XP_API_ATOI(token);
    } else if (XP_API_STRCMP(token, "g") == 0) {
        XP_API_MEMSET(token, 0, sizeof(token));
        GetNextResponseToken(token);
        updateCode = XP_API_ATOI(token) + 500;
    } else {
        m_glxPlayerObserver->OnNetworkError();
        return true;
    }

    if (!IsNextResponseStringToken("r")) {
        m_glxPlayerObserver->OnNetworkError();
        return true;
    }

    XP_API_MEMSET(token, 0, sizeof(token));
    GetNextResponseToken(token);
    if (XP_API_STRCMP(token, "s") == 0)
        return OnUpdateSuccess(updateCode);
    if (XP_API_STRCMP(token, "e") == 0)
        return OnUpdateFailure(updateCode);
    return true;
}
