#include "game/GLXPlayerWebComponent.h"
#include "game/GLXPlayerHttp.h"
#include "game/GLXPlayerObserver.h"

#include <cstdio>
#include <cstring>
#include <new>

extern "C" {
int XP_API_STRLEN(const char *);
char *XP_API_STRNCPY(char *, const char *, unsigned int);
int XP_API_STRCMP(const char *, const char *);
void XP_API_MEMSET(void *, int, unsigned int);
int XP_API_ATOI(const char *);
int XP_API_GET_TIME();
void XP_DEBUG_OUT(const char *, ...);
int getValue(const char *, char *, int, char);
}

char *SSEncDec_String2Blob(char *);

bool GLXPlayerWebComponent::OnUpdateSuccess(int updateCode)
{
    int responseLength = XP_API_STRLEN(m_unk_24);
    m_glxPlayerObserver->OnRequestSuccess(updateCode, m_unk_24, responseLength);
    return true;
}

char *GLXPlayerWebComponent::GetNextResponseToken(char *output)
{
    char *tokenStart = m_unk_24;
    char *cursor = tokenStart;
    int tokenLength = 0;

    while (*cursor != '\0') {
        if (*cursor == '|') {
            ++cursor;
            m_unk_24 = cursor;
            break;
        }
        ++cursor;
        m_unk_24 = cursor;
        ++tokenLength;
    }

    if (tokenLength != 0) {
        XP_API_STRNCPY(output, tokenStart, tokenLength);
        output[tokenLength] = '\0';
    } else {
        output[0] = '\0';
    }
    return output;
}

bool GLXPlayerWebComponent::IsNextResponseStringToken(const char *expectedToken)
{
    char responseToken[256];
    std::memset(responseToken, 0, sizeof(responseToken));
    XP_API_MEMSET(responseToken, 0, sizeof(responseToken));
    GetNextResponseToken(responseToken);
    return XP_API_STRCMP(expectedToken, responseToken) == 0;
}

int GLXPlayerWebComponent::GetNextResponseIntToken()
{
    char responseToken[256];
    std::memset(responseToken, 0, sizeof(responseToken));
    XP_API_MEMSET(responseToken, 0, sizeof(responseToken));
    GetNextResponseToken(responseToken);
    return XP_API_ATOI(responseToken);
}

bool GLXPlayerWebComponent::OnUpdateFailure(int updateCode)
{
    int responseCode = GetNextResponseIntToken();
    m_glxPlayerObserver->OnRequestFailure(updateCode, responseCode);
    return true;
}

bool GLXPlayerWebComponent::SendByPost(char *data)
{
    m_unk_2C = true;

    char *blob = SSEncDec_String2Blob(data);
    unsigned int bufferLength = static_cast<unsigned int>(XP_API_STRLEN(blob) + 32);
    char *buffer = static_cast<char *>(::operator new[](bufferLength));
    XP_API_MEMSET(buffer, 0, bufferLength);
    sprintf(buffer, "b=%s", blob);
    if (blob)
        ::operator delete(blob);

    XP_DEBUG_OUT("SendByPost buffer length %d\n", XP_API_STRLEN(buffer));
    m_glxPlayerHttp->sendByPost(m_unk_1C, buffer);

    if (buffer)
        ::operator delete(buffer);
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

bool GLXPlayerWebComponent::SendByGet(char *data)
{
    m_unk_2C = true;

    char *blob = SSEncDec_String2Blob(data);
    char buffer[4096];
    XP_API_MEMSET(buffer, 0, sizeof(buffer));
    sprintf(buffer, "b=%s", blob);
    if (blob)
        ::operator delete(blob);

    char requestId[8] = {};
    getValue(data, requestId, 1, '|');
    m_unk_38 = XP_API_ATOI(requestId);
    m_unk_34 = XP_API_GET_TIME();

    XP_DEBUG_OUT("SendByGet %s\n", buffer);
    m_glxPlayerHttp->sendByGet(m_unk_1C, buffer);
    return true;
}

void GLXPlayerWebComponent::Update()
{
    if (!m_unk_2C)
        return;

    m_glxPlayerHttp->UpdateRequest();
    if (!m_glxPlayerHttp->IsInProgress()) {
        m_unk_2C = false;
        if (m_glxPlayerHttp->IsErrorOccurred()) {
            Cancel();
            m_glxPlayerObserver->OnNetworkError();
            return;
        }

        OnUpdateParse();
        return;
    }

    if (m_glxPlayerHttp->IsSendByPost())
        return;

    int elapsedTime = XP_API_GET_TIME() - m_unk_34;
    if (elapsedTime > 18000) {
        int requestId = m_unk_38;
        Cancel();
        m_glxPlayerObserver->OnRequestTimeout(requestId);
    }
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

#pragma clang optimize off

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

#pragma clang optimize on
