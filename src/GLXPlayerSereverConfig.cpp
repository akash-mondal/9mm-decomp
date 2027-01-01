// GLXPlayerSereverConfig.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "game/GLXPlayerSereverConfig.h"
#include "game/GLXPlayerHttp.h"
#include "game/GLXPlayerObserver.h"
#include "game/GameDate.h"
#include <cctype>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <map>
#include <string>
#include <utility>

extern "C" {
int getValue(const char *text, char *value, int index, int separator);
int XP_API_PARSE_DATA(char *text, char *part, int index, char separator);
int XP_API_ATOI(const char *text);
int XP_API_GET_TIME();
int XP_API_STRCMP(const char *left, const char *right);
void XP_API_STRCPY(char *destination, const char *text);
int XP_API_STRLEN(const char *text);
char *XP_API_STRNEW(const char *text);
void XP_API_STRTRIM(char *text);
void XP_API_MEMCPY(void *destination, const void *source, unsigned int count);
void XP_API_MEMSET(void *destination, int value, unsigned int count);
int XP_API_FILE_OPEN(const char *path, const char *mode);
int XP_API_FILE_GET_LENGTH(int file);
void XP_API_FILE_READ(void *data, unsigned int size, unsigned int count, int file);
void XP_API_FILE_WRITE(const void *data, unsigned int size, unsigned int count, int file);
void XP_API_FILE_CLOSE(int file);
void XP_DEBUG_OUT(const char *format, ...);
}
char *SSEncDec_String2Blob(char *text);
void GetSaveFilePath(char *path, const char *fileName);

namespace {
const int REQUEST_TIMEOUT = 18000;
}

bool GLXPlayerSereverConfig::s_isLoadConfig = false;
bool GLXPlayerSereverConfig::m_isConfigured = false;
char GLXPlayerSereverConfig::s_emptyUrl[30] = {0};
char GLXPlayerSereverConfig::s_GameVersion[50] = {0};
unsigned long GLXPlayerSereverConfig::m_webConfig_ggi = 0;
std::map<std::string, std::string> GLXPlayerSereverConfig::s_urlMap;

bool GLXPlayerSereverConfig::OnUpdateSuccess(int updateCode)
{
    if (updateCode == 1) {
        char token[4096];
        while (XP_API_STRLEN(GetNextResponseToken(token))) {
            char key[4096];
            XP_API_MEMSET(key, 0, sizeof(key));
            XP_API_MEMCPY(key, token, sizeof(key));
            GetNextResponseToken(token);
            if (XP_API_STRCMP(key, "configured") == 0) {
                if (XP_API_STRLEN(token))
                    m_isConfigured = XP_API_ATOI(token) == 1;
            } else if (XP_API_STRLEN(token)) {
                s_urlMap.insert(std::make_pair(key, token));
            }
        }
        if (s_urlMap.find("XplayerURL") == s_urlMap.end() || s_urlMap.find("type") == s_urlMap.end()
            || s_urlMap.find("XPPHPVerNo") == s_urlMap.end()) {
            m_glxPlayerObserver->OnRequestFailure(1, 40);
        } else {
            s_isLoadConfig = true;
            SaveServerConfig();
            m_glxPlayerObserver->OnRequestSuccess(1, m_unk_24, XP_API_STRLEN(m_unk_24));
        }
        return true;
    }
    return GLXPlayerWebComponent::OnUpdateSuccess(updateCode);
}

bool GLXPlayerSereverConfig::SendGetServerConfig(int &status)
{
    if (!m_ggi) {
        status = -1;
        return false;
    }
    int versionValue;
    if (!XP_API_STRLEN(s_GameVersion) || !VerNumber2Int(versionValue, s_GameVersion)) {
        XP_DEBUG_OUT("[GetWebConfig] format of GameVersion is incorrect.\n");
        status = -2;
        return false;
    }
    if (s_isLoadConfig) {
        status = 1;
        return true;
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
        delete blob;

    char requestId[8] = {0};
    getValue(request, requestId, 1, '|');
    m_unk_38 = XP_API_ATOI(requestId);
    m_unk_34 = XP_API_GET_TIME();

    XP_DEBUG_OUT("SendByGet %s\n", body);
    m_glxPlayerHttp->sendByGetWithNoVer(m_unk_1C, body);
    status = 0;
    return true;
}

void GLXPlayerSereverConfig::Update()
{
    if (m_unk_2C) {
        m_glxPlayerHttp->UpdateRequest();
        if (m_glxPlayerHttp->IsInProgress()) {
            if (!m_glxPlayerHttp->IsSendByPost() && XP_API_GET_TIME() - m_unk_34 > REQUEST_TIMEOUT) {
                int requestId = m_unk_38;
                Cancel();
                switch (requestId) {
                case 1:
                    if (loadConfigFromLocal()) {
                        m_glxPlayerObserver->OnRequestSuccess(1, 0, 0);
                        break;
                    }
                default:
                    m_glxPlayerObserver->OnRequestTimeout(requestId);
                }
            }
        } else {
            m_unk_2C = false;
            if (m_glxPlayerHttp->IsErrorOccurred()) {
                int requestId = m_unk_38;
                Cancel();
                switch (requestId) {
                case 1:
                    if (loadConfigFromLocal()) {
                        m_glxPlayerObserver->OnRequestSuccess(1, 0, 0);
                        break;
                    }
                default:
                    m_glxPlayerObserver->OnNetworkError();
                    break;
                }
            } else {
                OnUpdateParse();
            }
        }
    }
}

bool GLXPlayerSereverConfig::loadConfigFromLocal()
{
    if (s_isLoadConfig)
        return true;
    XP_DEBUG_OUT("[GLXPlayerSereverConfig] loadConfigFromLocal - %s\n", "serverConfig.sav");
    char path[1024];
    XP_API_MEMSET(path, 0, sizeof(path));
    GetSaveFilePath(path, "serverConfig.sav");
    int file = XP_API_FILE_OPEN(path, "r");
    if (!file) {
        XP_DEBUG_OUT("[GLXPlayerSereverConfig] loadConfigFromLocal - %s not found \n", "serverConfig.sav");
        return false;
    }
    int length = XP_API_FILE_GET_LENGTH(file);
    char *data = new char[length + 1];
    XP_API_MEMSET(data, 0, length + 1);
    XP_API_FILE_READ(data, length, 1, file);
    int lineIndex = 0;
    char *line = new char[length + 1];
    XP_API_MEMSET(line, 0, length + 1);
    XP_API_PARSE_DATA(data, line, lineIndex++, '\n');
    int lineLength = XP_API_STRLEN(line);
    if (lineLength > 0 && line[lineLength - 1] == '\r')
        line[lineLength - 1] = '\0';
    while (lineLength > 0) {
        char name[32] = {0};
        char value[256] = {0};
        XP_API_PARSE_DATA(line, name, 0, ':');
        int valueStart = XP_API_PARSE_DATA(line, value, 1, ':');
        XP_API_MEMSET(value, 0, sizeof(value));
        XP_API_MEMCPY(value, line + valueStart, XP_API_STRLEN(line) - valueStart);
        XP_API_STRTRIM(name);
        XP_API_STRTRIM(value);
        if (XP_API_STRCMP(name, "GGI") == 0) {
            XP_API_ATOI(value);
        } else if (XP_API_STRCMP(name, "Date") == 0) {
            char part[8] = {0};
            XP_API_PARSE_DATA(value, part, 0, '-');
            m_unk_3C->m_unk_0 = XP_API_ATOI(part);
            memset(part, 0, sizeof(part));
            XP_API_PARSE_DATA(value, part, 1, '-');
            m_unk_3C->m_unk_4 = XP_API_ATOI(part);
        } else if (XP_API_STRLEN(value)) {
            s_urlMap.insert(std::make_pair(name, value));
        }

        XP_API_MEMSET(line, 0, length + 1);
        XP_API_PARSE_DATA(data, line, lineIndex++, '\n');
        lineLength = XP_API_STRLEN(line);
        if (lineLength > 0 && line[lineLength - 1] == '\r')
            line[lineLength - 1] = '\0';
    }
    if (line)
        delete line;
    if (data)
        delete data;
    XP_API_FILE_CLOSE(file);
    if (s_urlMap.find("XplayerURL") == s_urlMap.end() || s_urlMap.find("type") == s_urlMap.end()
        || s_urlMap.find("XPPHPVerNo") == s_urlMap.end())
        return false;
    s_isLoadConfig = true;
    return true;
}

bool GLXPlayerSereverConfig::OnUpdateFailure(int updateCode)
{
    int errorCode = GetNextResponseIntToken();
    if (updateCode == 1 && errorCode == 1) {
        char token[4096];
        while (XP_API_STRLEN(GetNextResponseToken(token))) {
            char key[4096];
            XP_API_MEMSET(key, 0, sizeof(key));
            XP_API_MEMCPY(key, token, sizeof(key));
            if (XP_API_STRLEN(GetNextResponseToken(token)))
                s_urlMap.insert(std::make_pair(key, token));
        }
    }
    m_glxPlayerObserver->OnRequestFailure(updateCode, errorCode);
    return true;
}

const char *GLXPlayerSereverConfig::GetXPlayerURL()
{
    return GetValue("XplayerURL");
}

const char *GLXPlayerSereverConfig::GetPhpVer()
{
    return GetValue("XPPHPVerNo");
}

const char *GLXPlayerSereverConfig::GetGameLatestVersion()
{
    return GetValue("latest");
}

const char *GLXPlayerSereverConfig::GetGameMinVersion()
{
    return GetValue("min");
}

const char *GLXPlayerSereverConfig::GetValue(const char *name)
{
    std::map<std::string, std::string>::iterator entry = s_urlMap.find(name);
    if (entry == s_urlMap.end())
        return s_emptyUrl;
    return entry->second.c_str();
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

    std::map<std::string, std::string>::reverse_iterator it;
    for (it = s_urlMap.rbegin(); it != s_urlMap.rend(); ++it) {
        XP_API_MEMSET(line, 0, sizeof(line));
        sprintf(line, "%s: %s\r\n", it->first.c_str(), it->second.c_str());
        XP_API_FILE_WRITE(line, 1, XP_API_STRLEN(line), file);
    }

    XP_API_FILE_CLOSE(file);
    return 1;
}

// "a.b.c" with one or two digits each and an optional letter at the end becomes aabbcc * 100 + letter.
char GLXPlayerSereverConfig::VerNumber2Int(int &result, std::string version)
{
    const char *text = version.c_str();
    int length = strlen(text);
    if (length < 5 || length > 9)
        return 0;

    int position = 0;
    int number = 0;
    int groups = 0;
    while (position < length && groups <= 1) {
        if (!isdigit(text[position]))
            return 0;
        if (text[position + 1] == '.') {
            number = number * 100 + text[position] - '0';
            position += 2;
        } else {
            if (!isdigit(text[position + 1]) || text[position + 2] != '.')
                return 0;
            number = number * 100 + (text[position] - '0') * 10 + text[position + 1] - '0';
            position += 3;
        }
        ++groups;
    }
    if (length == position || !isdigit(text[position]))
        return 0;

    if (text[position + 1] == '\0') {
        number = number * 100 + text[position] - '0';
        number = number * 100;
    } else if (isdigit(text[position + 1])) {
        number = number * 100 + (text[position] - '0') * 10 + text[position + 1] - '0';
        if (text[position + 2] == '\0') {
            number = number * 100;
        } else {
            if (!isalpha(text[position + 2]) || text[position + 3] != '\0')
                return 0;
            number = number * 100 + text[position + 2] - '`';
        }
    } else {
        if (!isalpha(text[position + 1]) || text[position + 2] != '\0')
            return 0;
        number = number * 100 + text[position] - '0';
        number = number * 100 + text[position + 1] - '`';
    }
    result = number;
    return 1;
}

GLXPlayerSereverConfig::GLXPlayerSereverConfig(const char *gameVersion, unsigned long ggi)
{
    XP_API_MEMSET(s_GameVersion, 0, sizeof(s_GameVersion));
    if (gameVersion)
        XP_API_STRCPY(s_GameVersion, gameVersion);
    m_unk_3C = new GameDate;
    m_unk_40 = new GameDate;
    GetCurTimeDate(m_unk_40);
    SetGGI(ggi);
    m_webConfig_ggi = ggi;
    LoadConfig();
    m_glxPlayerHttp = new GLXPlayerHttp(m_unk_10, m_unk_18, m_unk_14);
}

GLXPlayerSereverConfig::~GLXPlayerSereverConfig()
{
    if (m_unk_3C) {
        delete m_unk_3C;
        m_unk_3C = 0;
    }
    if (m_unk_40) {
        delete m_unk_40;
        m_unk_40 = 0;
    }
}

int GLXPlayerSereverConfig::LoadConfig()
{
    int file = XP_API_FILE_OPEN("oconf.bar", "r");
    XP_DEBUG_OUT("[GLXPlayerSereverConfig] load config - %s\n", "oconf.bar");
    if (!file) {
        XP_DEBUG_OUT("[GLXPlayerSereverConfig] load config - %s not found \n", "oconf.bar");
        return 0;
    }
    int length = XP_API_FILE_GET_LENGTH(file);
    char *data = new char[length + 1];
    XP_API_MEMSET(data, 0, length + 1);
    XP_API_FILE_READ(data, length, 1, file);
    int lineIndex = 0;
    char *line = new char[length + 1];
    XP_API_MEMSET(line, 0, length + 1);
    XP_API_PARSE_DATA(data, line, lineIndex++, '\n');
    int lineLength = XP_API_STRLEN(line);
    if (lineLength > 0 && line[lineLength - 1] == '\r')
        line[lineLength - 1] = '\0';

    {
        char path[256];
        char host[256];
        memset(path, 0, sizeof(path));
        memset(host, 0, sizeof(host));
        m_unk_1C = XP_API_STRNEW("http://gllive.gameloft.com/ope/ServerConfig.php");
        XP_API_MEMSET(path, 0, sizeof(path));
        XP_API_MEMSET(host, 0, sizeof(host));
        int slash = XP_API_PARSE_DATA(m_unk_1C, path, 2, '/');
        XP_API_MEMSET(path, 0, sizeof(path));
        XP_API_MEMCPY(path, m_unk_1C + slash, XP_API_STRLEN(m_unk_1C) - slash);
        XP_API_PARSE_DATA(path, host, 0, '/');
        int pathLength = XP_API_STRLEN(path);
        int hostLength = XP_API_STRLEN(host);
        m_unk_10 = new char[hostLength + 1];
        XP_API_MEMSET(m_unk_10, 0, hostLength + 1);
        XP_API_MEMCPY(m_unk_10, host, hostLength);
        int restLength = pathLength - hostLength;
        m_unk_14 = new char[restLength + 1];
        XP_API_MEMSET(m_unk_14, 0, restLength + 1);
        XP_API_MEMCPY(m_unk_14, path + hostLength, restLength);
    }

    while (lineLength > 0) {
        char name[32] = {0};
        char value[256] = {0};
        XP_API_PARSE_DATA(line, name, 0, ':');
        int valueStart = XP_API_PARSE_DATA(line, value, 1, ':');
        XP_API_MEMSET(value, 0, sizeof(value));
        XP_API_MEMCPY(value, line + valueStart, XP_API_STRLEN(line) - valueStart);
        XP_API_STRTRIM(name);
        XP_API_STRTRIM(value);
        XP_DEBUG_OUT("[GLXPlayerSereverConfig] name - %s\n", name);
        XP_DEBUG_OUT("[GLXPlayerSereverConfig] value - %s\n", value);
        if (XP_API_STRCMP(name, "GGI") == 0) {
            if (!m_ggi)
                m_ggi = XP_API_ATOI(value);
            m_webConfig_ggi = m_ggi;
        }

        XP_API_MEMSET(line, 0, length + 1);
        XP_API_PARSE_DATA(data, line, lineIndex++, '\n');
        lineLength = XP_API_STRLEN(line);
        if (lineLength > 0 && line[lineLength - 1] == '\r')
            line[lineLength - 1] = '\0';
    }
    if (line)
        delete line;
    if (data)
        delete data;
    XP_API_FILE_CLOSE(file);
    return 1;
}

void GLXPlayerSereverConfig::GetCurTimeDate(GameDate *date)
{
    time_t now;
    tm local;
    time(&now);
    localtime_r(&now, &local);
    date->m_unk_0 = local.tm_year;
    date->m_unk_4 = local.tm_yday;
}

char *GLXPlayerSereverConfig::GetGameVersion()
{
    return s_GameVersion;
}

unsigned long GLXPlayerSereverConfig::GetGgi()
{
    return m_webConfig_ggi;
}
