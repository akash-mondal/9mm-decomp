// GLXPlayerWebComponent.cpp
#include "game/GLXPlayerWebComponent.h"
#include "game/GLXPlayerHttp.h"
#include "game/GLXPlayerObserver.h"
#include "game/GLXPlayerSereverConfig.h"
#include <cstdio>
#include <cstring>

extern "C" {
int getValue(const char *text, char *value, int index, int separator);
int XP_API_PARSE_DATA(char *text, char *part, int index, char separator);
int XP_API_ATOI(const char *text);
int XP_API_GET_TIME();
int XP_API_STRCMP(const char *left, const char *right);
int XP_API_STRLEN(const char *text);
char *XP_API_STRNCPY(char *destination, const char *text, unsigned int count);
char *XP_API_STRNEW(const char *text);
void XP_API_MEMCPY(void *destination, const void *source, unsigned int count);
void XP_API_MEMSET(void *destination, int value, unsigned int count);
void XP_DEBUG_OUT(const char *format, ...);
}
char *SSEncDec_String2Blob(char *text);

namespace {
const int REQUEST_TIMEOUT = 18000;
}

bool GLXPlayerWebComponent::OnUpdateParse()
{
    int responseLength = m_glxPlayerHttp->GetResponseLen();
    m_unk_24 = m_glxPlayerHttp->GetResponse();
    m_unk_28 = responseLength;
    if (!m_unk_24 || !responseLength) {
        m_glxPlayerObserver->OnNetworkError();
        return false;
    }

    char token[4096];
    XP_API_MEMSET(token, 0, sizeof(token));
    GetNextResponseToken(token);
    const bool isF = XP_API_STRCMP(token, "f") == 0;
    if (!isF) {
        if (XP_API_STRCMP(token, "g") != 0) {
            m_glxPlayerObserver->OnNetworkError();
            return true;
        }
    }
    int updateCode;
    if (isF) {
        XP_API_MEMSET(token, 0, sizeof(token));
        GetNextResponseToken(token);
        updateCode = XP_API_ATOI(token);
    } else {
        XP_API_MEMSET(token, 0, sizeof(token));
        GetNextResponseToken(token);
        updateCode = XP_API_ATOI(token) + 500;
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

GLXPlayerWebComponent::GLXPlayerWebComponent() : GLXPlayerComponent()
{
    m_unk_10 = 0;
    m_unk_14 = 0;
    m_unk_18 = 0;
    m_unk_1C = 0;
    m_unk_24 = 0;
    m_unk_28 = 0;
    m_unk_2C = false;
    m_glxPlayerHttp = 0;
    m_unk_34 = 0;
    m_unk_38 = -1;
}

GLXPlayerWebComponent::~GLXPlayerWebComponent()
{
    m_unk_24 = 0;

    if (m_unk_10) {
        delete[] m_unk_10;
        m_unk_10 = 0;
    }
    if (m_unk_14) {
        delete[] m_unk_14;
        m_unk_14 = 0;
    }
    if (m_unk_18) {
        delete[] m_unk_18;
        m_unk_18 = 0;
    }
    if (m_unk_1C) {
        delete[] m_unk_1C;
        m_unk_1C = 0;
    }
    if (m_glxPlayerHttp) {
        delete m_glxPlayerHttp;
        m_glxPlayerHttp = 0;
    }

    m_unk_34 = 0;
    m_unk_38 = -1;
}

void GLXPlayerWebComponent::Update()
{
    if (m_unk_2C) {
        m_glxPlayerHttp->UpdateRequest();
        if (m_glxPlayerHttp->IsInProgress()) {
            if (!m_glxPlayerHttp->IsSendByPost() && XP_API_GET_TIME() - m_unk_34 > REQUEST_TIMEOUT) {
                int requestId = m_unk_38;
                Cancel();
                m_glxPlayerObserver->OnRequestTimeout(requestId);
            }
        } else {
            m_unk_2C = false;
            if (m_glxPlayerHttp->IsErrorOccurred()) {
                Cancel();
                m_glxPlayerObserver->OnNetworkError();
            } else {
                OnUpdateParse();
            }
        }
    }
}

bool GLXPlayerWebComponent::SendByGet(char *data)
{
    m_unk_2C = true;

    char *blob = SSEncDec_String2Blob(data);
    char buffer[4096];
    XP_API_MEMSET(buffer, 0, sizeof(buffer));
    sprintf(buffer, "b=%s", blob);
    if (blob)
        delete blob;

    char requestId[8] = {0};
    getValue(data, requestId, 1, '|');
    m_unk_38 = XP_API_ATOI(requestId);
    m_unk_34 = XP_API_GET_TIME();

    XP_DEBUG_OUT("SendByGet %s\n", buffer);
    m_glxPlayerHttp->sendByGet(m_unk_1C, buffer);
    return true;
}

void GLXPlayerWebComponent::Cancel()
{
    m_unk_2C = false;
    XP_DEBUG_OUT("GLXPlayerWebComponent::Cancel()!!\n");
    m_unk_24 = 0;
    m_unk_28 = 0;
    m_glxPlayerHttp->Cancel();
    m_unk_34 = 0;
    m_unk_38 = -1;
}

bool GLXPlayerWebComponent::SendByPost(char *data)
{
    m_unk_2C = true;

    char *blob = SSEncDec_String2Blob(data);
    int bufferLength = XP_API_STRLEN(blob) + 32;
    char *buffer = new char[bufferLength];
    XP_API_MEMSET(buffer, 0, bufferLength);
    sprintf(buffer, "b=%s", blob);
    if (blob)
        delete blob;

    XP_DEBUG_OUT("SendByPost buffer length %d\n", XP_API_STRLEN(buffer));
    m_glxPlayerHttp->sendByPost(m_unk_1C, buffer);

    if (buffer)
        delete buffer;
    return true;
}

bool GLXPlayerWebComponent::OnUpdateFailure(int updateCode)
{
    int responseCode = GetNextResponseIntToken();
    m_glxPlayerObserver->OnRequestFailure(updateCode, responseCode);
    return true;
}

int GLXPlayerWebComponent::GetNextResponseIntToken()
{
    char responseToken[256];
    memset(responseToken, 0, sizeof(responseToken));
    XP_API_MEMSET(responseToken, 0, sizeof(responseToken));
    GetNextResponseToken(responseToken);
    return XP_API_ATOI(responseToken);
}

bool GLXPlayerWebComponent::IsNextResponseStringToken(const char *expectedToken)
{
    char responseToken[256];
    memset(responseToken, 0, sizeof(responseToken));
    XP_API_MEMSET(responseToken, 0, sizeof(responseToken));
    GetNextResponseToken(responseToken);
    return XP_API_STRCMP(expectedToken, responseToken) == 0;
}

char *GLXPlayerWebComponent::GetNextResponseToken(char *output)
{
    char *cursor = m_unk_24;
    int tokenLength = 0;

    while (*cursor != '\0') {
        if (*cursor == '|') {
            m_unk_24 = ++cursor;
            break;
        }
        m_unk_24 = ++cursor;
        ++tokenLength;
    }

    if (tokenLength == 0) {
        output[0] = '\0';
    } else {
        XP_API_STRNCPY(output, cursor, tokenLength);
        output[tokenLength] = '\0';
    }
    return output;
}

int GLXPlayerWebComponent::LoadConfig()
{
    char path[256];
    char host[256];
    memset(path, 0, sizeof(path));
    memset(host, 0, sizeof(host));

    m_unk_1C = XP_API_STRNEW(GLXPlayerSereverConfig::GetXPlayerURL());

    XP_API_MEMSET(path, 0, sizeof(path));
    XP_API_MEMSET(host, 0, sizeof(host));

    int slash = XP_API_PARSE_DATA(m_unk_1C, path, 2, '/');
    XP_API_MEMSET(path, 0, sizeof(path));
    XP_API_MEMCPY(path, m_unk_1C + slash, XP_API_STRLEN(m_unk_1C) - slash);
    XP_API_PARSE_DATA(path, host, 0, '/');

    int hostLength;
    int pathLength;
    pathLength = XP_API_STRLEN(path);
    hostLength = XP_API_STRLEN(host);

    m_unk_10 = new char[hostLength + 1];
    XP_API_MEMSET(m_unk_10, 0, hostLength + 1);
    XP_API_MEMCPY(m_unk_10, host, hostLength);

    int restLength = pathLength - hostLength;
    m_unk_14 = new char[restLength + 1];
    XP_API_MEMSET(m_unk_14, 0, restLength + 1);
    XP_API_MEMCPY(m_unk_14, path + hostLength, restLength);

    m_unk_18 = XP_API_STRNEW(GLXPlayerSereverConfig::GetPhpVer());
    m_ggi = GLXPlayerSereverConfig::GetGgi();
    return 1;
}

bool GLXPlayerWebComponent::OnUpdateSuccess(int updateCode)
{
    m_glxPlayerObserver->OnRequestSuccess(updateCode, m_unk_24, XP_API_STRLEN(m_unk_24));
    return true;
}
