// GLXPlayerLogin.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "game/GLXPlayerLogin.h"
#include "game/GLXPlayerHttp.h"
#include "game/GLXPlayerObserver.h"
#include "game/GLXPlayerSereverConfig.h"
#include "functions.h"
#include <cstdio>
#include <cstring>
#include <map>
#include <string>

extern "C" {
int getValue(const char *text, char *value, int index, int separator);
int XP_API_ATOI(const char *text);
int XP_API_GET_TIME();
int XP_API_STRLEN(const char *text);
char *XP_API_STRCAT(char *destination, const char *source);
void XP_API_STRCPY(char *destination, const char *source);
char *XP_API_STRNEW(const char *text);
void *XP_API_MEMCPY(void *destination, const void *source, unsigned int count);
void XP_API_MEMSET(void *destination, int value, unsigned int count);
void XP_DEBUG_OUT(const char *format, ...);
}

bool GLXPlayerLogin::OnUpdateSuccess(int request)
{
    if (request == 0xf) {
        std::map<std::string, std::string> values;
        char token[4096];
        char key[4096];
        while (XP_API_STRLEN(GetNextResponseToken(token)) != 0) {
            XP_API_MEMSET(key, 0, sizeof(key));
            XP_API_MEMCPY(key, token, sizeof(key));
            GetNextResponseToken(token);
            if (XP_API_STRLEN(token) != 0)
                values.insert(std::make_pair(key, token));
        }

        std::map<std::string, std::string>::iterator it;
        it = values.find("u");
        if (it == values.end()) {
            m_glxPlayerObserver->OnRequestFailure(0xf, 0x28);
            return true;
        }
        XP_API_MEMSET(token, 0, 256);
        if (m_uid) {
            delete m_uid;
            m_uid = 0;
        }
        m_uid = XP_API_STRNEW(it->second.c_str());

        it = values.find("t");
        if (it == values.end()) {
            m_glxPlayerObserver->OnRequestFailure(0xf, 0x28);
            return true;
        }
        XP_API_MEMSET(token, 0, 256);
        m_unk_3C = XP_API_ATOI(it->second.c_str());

        it = values.find("un");
        if (it != values.end())
            m_unk_78 = XP_API_STRNEW(it->second.c_str());
        it = values.find("n");
        if (it != values.end())
            m_unk_74 = XP_API_STRNEW(it->second.c_str());
        it = values.find("gct");
        if (it != values.end())
            m_unk_80 = XP_API_STRNEW(it->second.c_str());
        it = values.find("tk");
        if (it != values.end())
            m_unk_88 = XP_API_STRNEW(it->second.c_str());
        it = values.find("tke");
        if (it != values.end())
            m_unk_8C = XP_API_ATOI(it->second.c_str()) * 60;
        it = values.find("sid");
        if (it != values.end())
            XP_API_STRCPY(m_unk_90, it->second.c_str());

        m_unk_40 = true;
        m_glxPlayerObserver->OnRequestSuccess(0xf, m_unk_24, XP_API_STRLEN(m_unk_24));
    } else if (request == 0x11) {
        m_unk_40 = false;
        m_glxPlayerObserver->OnRequestSuccess(0x11, m_unk_24, XP_API_STRLEN(m_unk_24));
    } else if (request == 0x10) {
        char token[4096];
        GetNextResponseToken(token);
        m_unk_3C = XP_API_ATOI(GetNextResponseToken(token));
        return GLXPlayerWebComponent::OnUpdateSuccess(request);
    } else if (request == 0x53) {
        processApplePushServer(m_unk_24);
        return GLXPlayerWebComponent::OnUpdateSuccess(request);
    } else if (request == 0x5f) {
        processGetProductInfo(m_unk_24);
        return GLXPlayerWebComponent::OnUpdateSuccess(request);
    } else {
        return GLXPlayerWebComponent::OnUpdateSuccess(request);
    }
    return true;
}

void GLXPlayerLogin::Update()
{
    KeepAlive();
    GLXPlayerWebComponent::Update();
}

void GLXPlayerLogin::KeepAlive()
{
    if (m_unk_40 && XP_API_GET_TIME() - m_unk_44 > 90000)
        SendKeepAlive();
}

GLXPlayerLogin::GLXPlayerLogin() : GLXPlayerWebComponent()
{
    LoadConfig();
    m_glxPlayerHttp = new GLXPlayerHttp(m_unk_10, m_unk_18, m_unk_14);
    m_unk_40 = false;
    m_unk_3C = 0;
    m_unk_44 = 0;
    m_unk_48 = 0;
    m_unk_4C = 0;
    m_unk_50 = 0;
    m_unk_54 = 0;
    m_unk_58 = 0;
    m_unk_5C = 0;
    m_unk_60 = 0;
    m_unk_68 = 0;
    m_unk_6C = 0;
    m_unk_70 = 0;
    m_unk_64 = 0;
    m_unk_78 = 0;
    m_unk_74 = 0;
    m_unk_7C = 0;
    m_unk_80 = 0;
    m_unk_84 = 0;
    m_unk_88 = 0;
    m_unk_8C = 0;
    XP_API_MEMSET(m_unk_90, 0, sizeof(m_unk_90));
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

void GLXPlayerLogin::clearProductInfo()
{
    if (m_unk_68) {
        delete m_unk_68;
        m_unk_68 = 0;
    }
    if (m_unk_6C) {
        delete m_unk_6C;
        m_unk_6C = 0;
    }
    if (m_unk_70) {
        for (int index = 0; index < m_unk_64; ++index) {
            if (m_unk_70[index]) {
                delete[] m_unk_70[index];
                m_unk_70[index] = 0;
            }
        }
        delete[] m_unk_70;
        m_unk_70 = 0;
    }
    m_unk_64 = 0;
}

bool GLXPlayerLogin::OnUpdateFailure(int errorCode)
{
    int status = GetNextResponseIntToken();
    if (errorCode == 0xb && status == 0x30 && IsNextResponseStringToken("u")) {
        m_unk_84 = new char[16];
        XP_API_MEMSET(m_unk_84, 0, 16);
        char buffer[4096];
        char *token = GetNextResponseToken(buffer);
        XP_API_STRCPY(m_unk_84, token);
    }

    m_glxPlayerObserver->OnRequestFailure(errorCode, status);
    return true;
}

bool GLXPlayerLogin::SendLogin(char *user, char *password, char *udid, int option, char *device, char *language, bool gllive, char *session)
{
    if (!user || XP_API_STRLEN(user) == 0) {
        m_glxPlayerObserver->OnRequestFailure(0xf, 0x2e);
        return false;
    }
    if (!password || XP_API_STRLEN(password) == 0) {
        m_glxPlayerObserver->OnRequestFailure(0xf, 0x2f);
        return false;
    }

    char buffer[4096];
    XP_API_MEMSET(buffer, 0, sizeof(buffer));
    sprintf(buffer, "f|%d|i|%d|u|%s|p|%s|", 0xf, m_ggi, user, password);

    char part[128];
    memset(part, 0, sizeof(part));
    if (option > 0) {
        sprintf(part, "o|%d|", option);
        XP_API_STRCAT(buffer, part);
    }
    if (device) {
        XP_API_MEMSET(part, 0, sizeof(part));
        sprintf(part, "d|%s|", device);
        XP_API_STRCAT(buffer, part);
    }
    XP_API_MEMSET(part, 0, sizeof(part));
    sprintf(part, "un|%d|", 1);
    XP_API_STRCAT(buffer, part);
    XP_API_MEMSET(part, 0, sizeof(part));
    sprintf(part, "n|%d|", 1);
    XP_API_STRCAT(buffer, part);
    if (language) {
        XP_API_MEMSET(part, 0, sizeof(part));
        sprintf(part, "l|%s|", language);
        XP_API_STRCAT(buffer, part);
        m_unk_7C = XP_API_STRNEW(language);
    }
    if (m_unk_3C > 0) {
        XP_API_MEMSET(part, 0, sizeof(part));
        sprintf(part, "t|%d|", m_unk_3C);
        XP_API_STRCAT(buffer, part);
    }
    if (udid) {
        XP_API_MEMSET(part, 0, sizeof(part));
        sprintf(part, "udid|%s|", udid);
        XP_API_STRCAT(buffer, part);
    }
    XP_API_MEMSET(part, 0, sizeof(part));
    sprintf(part, "gllive|%d|", gllive);
    XP_API_STRCAT(buffer, part);
    if (XP_API_STRLEN(GLXPlayerSereverConfig::GetGameVersion())) {
        char version[128];
        memset(version, 0, sizeof(version));
        sprintf(version, "ver|%s|", GLXPlayerSereverConfig::GetGameVersion());
        XP_API_STRCAT(buffer, version);
    }
    if (session) {
        char sessionPart[128];
        memset(sessionPart, 0, sizeof(sessionPart));
        sprintf(sessionPart, "sid|%s|", session);
        XP_API_STRCAT(buffer, sessionPart);
    }

    char *deviceName = 0;
    char *systemName = 0;
    GetSystemInfo(&deviceName, &systemName);
    XP_DEBUG_OUT("the device name is %s,the system name is %s\n", deviceName, systemName);
    if (deviceName) {
        delete deviceName;
        deviceName = 0;
    }
    if (systemName) {
        delete systemName;
        systemName = 0;
    }
    XP_DEBUG_OUT("[Login] %s\n", buffer);
    return SendByGet(buffer);
}

bool GLXPlayerLogin::sendRegister(char *user, char *password, char *email, char *country, bool emailFlag, char *udid, bool option, char *device, bool gllive)
{
    if (!user || !password || !email || !country) {
        m_glxPlayerObserver->OnRequestFailure(0xb, -100);
        return false;
    }

    char buffer[4096];
    XP_API_MEMSET(buffer, 0, sizeof(buffer));
    sprintf(buffer, "f|%d|i|%d|u|%s|p|%s|e|%s|c|%s|ef|%d|o|%d|", 0xb, m_ggi, user, password, email, country, emailFlag, option);
    if (device) {
        char part[128];
        memset(part, 0, sizeof(part));
        sprintf(part, "d|%s|", device);
        XP_API_STRCAT(buffer, part);
    }
    if (udid) {
        char part[128];
        memset(part, 0, sizeof(part));
        sprintf(part, "udid|%s|", udid);
        XP_API_STRCAT(buffer, part);
    }
    if (XP_API_STRLEN(GLXPlayerSereverConfig::GetGameVersion())) {
        char part[128];
        memset(part, 0, sizeof(part));
        sprintf(part, "ver|%s|", GLXPlayerSereverConfig::GetGameVersion());
        XP_API_STRCAT(buffer, part);
    }
    char part[128];
    memset(part, 0, sizeof(part));
    sprintf(part, "gllive|%d|", gllive);
    XP_API_STRCAT(buffer, part);
    XP_DEBUG_OUT("GLXPlayerUser::sendRegister before String2Blob -> buffer = %s\n", buffer);
    return SendByGet(buffer);
}

void GLXPlayerLogin::processApplePushServer(char *response)
{
    if (!response || XP_API_STRLEN(response) <= 0)
        return;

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

    m_unk_48 = new char[32];
    m_unk_50 = new char[32];
    m_unk_58 = new char[256];
    m_unk_5C = new char[256];
    m_unk_60 = new char[256];
    XP_API_MEMSET(m_unk_48, 0, 32);
    XP_API_MEMSET(m_unk_58, 0, 256);
    XP_API_MEMSET(m_unk_5C, 0, 256);
    XP_API_MEMSET(m_unk_60, 0, 256);

    char value[16] = {0};
    XP_API_MEMSET(value, 0, sizeof(value));
    getValue(response, m_unk_48, 0, '|');
    getValue(response, value, 1, '|');
    m_unk_4C = XP_API_ATOI(value);
    getValue(response, m_unk_50, 2, '|');
    XP_API_MEMSET(value, 0, sizeof(value));
    getValue(response, value, 3, '|');
    m_unk_54 = XP_API_ATOI(value);
    getValue(response, m_unk_58, 4, '|');
    getValue(response, m_unk_5C, 5, '|');
    getValue(response, m_unk_60, 6, '|');
}

bool GLXPlayerLogin::SendKeepAlive()
{
    char buffer[4096];
    XP_API_MEMSET(buffer, 0, sizeof(buffer));
    sprintf(buffer, "f|%d|i|%d|u|%s|", 0x10, m_ggi, m_uid);
    m_unk_44 = XP_API_GET_TIME();
    XP_DEBUG_OUT("SendKeepAlive -> buffer = %s\n", buffer);
    return SendByGet(buffer);
}

bool GLXPlayerLogin::SendGetLobbyServer()
{
    char buffer[4096];
    memset(buffer, 0, sizeof(buffer));
    sprintf(buffer, "f|%d|i|%d|u|%s|", 0x6b, m_ggi, m_uid);
    m_unk_44 = XP_API_GET_TIME();
    XP_DEBUG_OUT("SendGetLobbyServer -> buffer = %s\n", buffer);
    return SendByGet(buffer);
}
