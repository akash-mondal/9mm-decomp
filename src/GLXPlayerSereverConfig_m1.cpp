#include "game/GLXPlayerSereverConfig.h"
#include "game/GameDate.h"
#include "game/GLXPlayerHttp.h"
#include "game/GLXPlayerObserver.h"

#include <cstdio>
#include <cstring>
#include <new>
#include <utility>

extern "C" {
int XP_API_STRLEN(const char *);
void XP_API_MEMSET(void *, int, unsigned int);
void XP_API_MEMCPY(void *, const void *, unsigned int);
int XP_API_STRCMP(const char *, const char *);
int XP_API_ATOI(const char *);
int XP_API_GET_TIME();
void XP_DEBUG_OUT(const char *, ...);
int XP_API_FILE_OPEN(const char *, const char *);
void XP_API_FILE_WRITE(const void *, unsigned int, unsigned int, int);
void XP_API_FILE_CLOSE(int);
int getValue(const char *, char *, int, char);
}

char *SSEncDec_String2Blob(char *);
void GetSaveFilePath(char *, const char *);

int GLXPlayerSereverConfig::VerNumber2Int(int &result, std::string version)
{
    const char *text = version.c_str();
    unsigned int length = static_cast<unsigned int>(strlen(text));
    if (length < 5 || length > 9)
        return 0;

    int value = 0;
    unsigned int pos = 0;
    int segments = 0;

    while (pos < length && segments <= 1) {
        char first = text[pos];
        if (first < '0' || first > '9')
            return 0;

        if (text[pos + 1] == '.') {
            value = value * 100 + (first - '0');
            pos += 2;
        } else {
            char second = text[pos + 1];
            if (second < '0' || second > '9')
                return 0;
            if (text[pos + 2] != '.')
                return 0;
            value = value * 100 + (first - '0') * 10 + (second - '0');
            pos += 3;
        }
        ++segments;
    }

    if (pos == length)
        return 0;

    char first = text[pos];
    if (first < '0' || first > '9')
        return 0;

    int parsedValue;
    if (text[pos + 1] == '\0') {
        parsedValue = (value * 100 + (first - '0')) * 100;
    } else {
        char second = text[pos + 1];
        if (second >= '0' && second <= '9') {
            int twoDigitValue = value * 100 + (first - '0') * 10 + (second - '0');
            if (text[pos + 2] == '\0') {
                parsedValue = twoDigitValue * 100;
            } else {
                char suffix = text[pos + 2];
                if (!((suffix >= 'a' && suffix <= 'z') ||
                      (suffix >= 'A' && suffix <= 'Z')))
                    return 0;
                if (text[pos + 3] != '\0')
                    return 0;
                parsedValue = twoDigitValue * 100 + (suffix - 0x60);
            }
        } else {
            if (!((second >= 'a' && second <= 'z') ||
                  (second >= 'A' && second <= 'Z')))
                return 0;
            if (text[pos + 2] != '\0')
                return 0;
            parsedValue = (value * 100 + (first - '0')) * 100 + (second - 0x60);
        }
    }

    result = parsedValue;
    return 1;
}

int GLXPlayerSereverConfig::SaveServerConfig()
{
    char savePath[1024];
    const char *fileName = "serverConfig.sav";
    GetSaveFilePath(savePath, fileName);

    int file = XP_API_FILE_OPEN(savePath, "wb+");
    if (!file) {
        XP_DEBUG_OUT("SaveProfile(), Error creating file %s \n", fileName);
        return 0;
    }

    char line[255];
    XP_API_MEMSET(line, 0, sizeof(line));
    sprintf(line, "%s: %s\r\n%s: %d\r\n%s: %d-%d\r\n",
            "GameVer", s_GameVersion, "GGI", static_cast<int>(m_ggi),
            "Date", m_unk_40->m_unk_0, m_unk_40->m_unk_4);
    XP_API_FILE_WRITE(line, 1, XP_API_STRLEN(line), file);

    for (std::map<std::string, std::string>::reverse_iterator it = s_urlMap.rbegin();
         it != s_urlMap.rend(); ++it) {
        XP_API_MEMSET(line, 0, sizeof(line));
        sprintf(line, "%s: %s\r\n", it->first.c_str(), it->second.c_str());
        XP_API_FILE_WRITE(line, 1, XP_API_STRLEN(line), file);
    }

    XP_API_FILE_CLOSE(file);
    return 1;
}

bool GLXPlayerSereverConfig::OnUpdateFailure(int updateCode)
{
    int responseCode = GetNextResponseIntToken();
    if (updateCode == 1 && responseCode == 1) {
        char token[4096];
        char key[4096];

        while (true) {
            char *firstToken = GetNextResponseToken(token);
            if (XP_API_STRLEN(firstToken) == 0)
                break;

            XP_API_MEMSET(key, 0, sizeof(key));
            XP_API_MEMCPY(key, token, sizeof(key));
            GetNextResponseToken(token);
            if (XP_API_STRLEN(token) != 0)
                s_urlMap.insert(std::make_pair(key, token));
        }
    }

    m_glxPlayerObserver->OnRequestFailure(updateCode, responseCode);
    return true;
}

int GLXPlayerSereverConfig::SendGetServerConfig(int &status)
{
    if (!m_ggi) {
        status = -1;
        return 0;
    }

    if (!XP_API_STRLEN(s_GameVersion)) {
        XP_DEBUG_OUT("[GetWebConfig] format of GameVersion is incorrect.\n");
        status = -2;
        return 0;
    }

    int versionValue;
    char versionValid = VerNumber2Int(versionValue, s_GameVersion);
    if (!versionValid) {
        XP_DEBUG_OUT("[GetWebConfig] format of GameVersion is incorrect.\n");
        status = -2;
        return 0;
    }

    if (s_isLoadConfig) {
        status = 1;
        return 1;
    }

    s_urlMap.clear();
    s_urlMap.clear();

    char request[4096];
    XP_API_MEMSET(request, 0, sizeof(request));
    sprintf(request, "f|%d|i|%d|v|%s|", 1, static_cast<int>(m_ggi), s_GameVersion);
    XP_DEBUG_OUT("[GetWebConfig] before String2Blob -> buffer = %s\n", request);

    m_unk_2C = true;
    char *blob = SSEncDec_String2Blob(request);

    char body[4096];
    XP_API_MEMSET(body, 0, sizeof(body));
    sprintf(body, "b=%s", blob);
    if (blob)
        ::operator delete(blob);

    char requestId[8] = {};
    getValue(request, requestId, 1, '|');
    m_unk_38 = XP_API_ATOI(requestId);
    m_unk_34 = XP_API_GET_TIME();

    XP_DEBUG_OUT("SendByGet %s\n", body);
    m_glxPlayerHttp->sendByGetWithNoVer(m_unk_1C, body);
    status = 0;
    return 1;
}

bool GLXPlayerSereverConfig::OnUpdateSuccess(int updateCode)
{
    if (updateCode != 1)
        return GLXPlayerWebComponent::OnUpdateSuccess(updateCode);

    char token[4096];
    char key[4096];

    while (true) {
        char *firstToken = GetNextResponseToken(token);
        if (XP_API_STRLEN(firstToken) == 0)
            break;

        XP_API_MEMSET(key, 0, sizeof(key));
        XP_API_MEMCPY(key, token, sizeof(key));
        GetNextResponseToken(token);

        if (XP_API_STRCMP(key, "configured") == 0) {
            if (XP_API_STRLEN(token) != 0)
                m_isConfigured = XP_API_ATOI(token) == 1;
        } else if (XP_API_STRLEN(token) != 0) {
            s_urlMap.insert(std::make_pair(key, token));
        }
    }

    if (s_urlMap.find("XplayerURL") != s_urlMap.end() &&
        s_urlMap.find("type") != s_urlMap.end() &&
        s_urlMap.find("XPPHPVerNo") != s_urlMap.end()) {
        s_isLoadConfig = true;
        SaveServerConfig();
        int urlLength = XP_API_STRLEN(m_unk_24);
        m_glxPlayerObserver->OnRequestSuccess(1, m_unk_24, urlLength);
    } else {
        m_glxPlayerObserver->OnRequestFailure(1, 40);
    }

    return true;
}
