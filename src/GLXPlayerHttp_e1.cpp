#include "game/GLXPlayerHttp.h"
#include "game/CIPhoneSocket.h"
#include "game/GLXPlayerSocketFactory.h"

extern "C" {
int XP_API_STRLEN(const char *);
char *XP_API_STRNEW(const char *);
void XP_API_MEMSET(void *, int, unsigned int);
void XP_API_MEMCPY(void *, const void *, unsigned int);
}

extern char vt_0052bae8[];

glitch::core::stringw *GLXPlayerHttp::GetRequestData()
{
    if (m_isSendByPost)
        return reinterpret_cast<glitch::core::stringw *>(m_unk_41C);

    return reinterpret_cast<glitch::core::stringw *>(pad_8);
}

void GLXPlayerHttp::UpdateRequest()
{
    m_ciPhoneSocket->Run();
}

bool GLXPlayerHttp::IsInProgress()
{
    return m_ciPhoneSocket->IsInProgress();
}

bool GLXPlayerHttp::IsErrorOccurred()
{
    return m_ciPhoneSocket->IsErrorOccurred();
}

glitch::core::stringw *GLXPlayerHttp::GetResponse()
{
    return reinterpret_cast<glitch::core::stringw *>(m_response);
}

int GLXPlayerHttp::GetResponseLen()
{
    return m_responseLen;
}

void GLXPlayerHttp::SetResponseLen(int responseLen)
{
    m_responseLen = responseLen;
}

void GLXPlayerHttp::Cancel()
{
    m_ciPhoneSocket->Cancel();

    if (m_unk_41C) {
        delete m_unk_41C;
        m_unk_41C = 0;
    }

    if (m_response) {
        delete m_response;
        m_response = 0;
    }

    m_responseLen = 0;
}

int GLXPlayerHttp::GetRequestLength()
{
    if (!m_isSendByPost)
        return XP_API_STRLEN(pad_8);

    return m_unk_420;
}

void GLXPlayerHttp::SetResponseData(char *data, int length)
{
    if (m_response) {
        delete m_response;
        m_response = 0;
    }

    unsigned int responseSize = static_cast<unsigned int>(length + 1);
    m_response = new char[responseSize];
    XP_API_MEMSET(m_response, 0, responseSize);
    XP_API_MEMCPY(m_response, data, static_cast<unsigned int>(length));
    m_responseLen = length;
}

GLXPlayerHttp::~GLXPlayerHttp()
{
    *reinterpret_cast<void **>(this) = vt_0052bae8;
    Cancel();

    if (m_serverAddress) {
        delete[] reinterpret_cast<char *>(m_serverAddress);
        m_serverAddress = 0;
    }

    if (m_unk_414) {
        delete[] m_unk_414;
        m_unk_414 = 0;
    }

    if (m_unk_418) {
        delete[] reinterpret_cast<char *>(m_unk_418);
        m_unk_418 = 0;
    }

    if (m_unk_41C) {
        delete m_unk_41C;
        m_unk_41C = 0;
    }

    if (m_response) {
        delete m_response;
        m_response = 0;
    }

    delete m_ciPhoneSocket;
}

GLXPlayerHttp::GLXPlayerHttp(char *serverAddress, char *config, char *version)
{
    *reinterpret_cast<void **>(this) = vt_0052bae8;

    if (serverAddress)
        m_serverAddress = reinterpret_cast<int>(XP_API_STRNEW(serverAddress));
    else
        m_serverAddress = 0;

    if (config)
        m_unk_414 = XP_API_STRNEW(config);
    else
        m_unk_414 = 0;

    if (version)
        m_unk_418 = reinterpret_cast<int>(XP_API_STRNEW(version));
    else
        m_unk_418 = 0;

    m_ciPhoneSocket = GLXPlayerSocketFactory::GetSocket(
        serverAddress, 0x50, reinterpret_cast<GLXPlayerSocketObserver *>(this));
    m_unk_41C = 0;
    m_unk_420 = 0;
    m_response = 0;
    m_responseLen = 0;
}
