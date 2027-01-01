#include "game/GLXPlayerHttp.h"
#include "game/CIPhoneSocket.h"
#include "game/GLXPlayerSocketFactory.h"
#include <cstdio>
#include <cstring>

extern "C" {
int XP_API_PARSE_DATA(char *text, char *part, int index, char separator);
}
extern "C" {
int XP_API_STRLEN(const char *text);
}
extern "C" {
char *XP_API_STRNEW(const char *text);
}
extern "C" {
void XP_API_STRCAT(char *destination, const char *text);
}
extern "C" {
void XP_API_STRCPY(char *destination, const char *text);
}
extern "C" {
void XP_API_MEMSET(void *destination, int value, unsigned int count);
}
extern "C" {
void XP_API_MEMCPY(void *destination, const void *source, unsigned int count);
}
extern "C" {
void XP_API_ITOA(unsigned int number, char *text, int base);
}
extern "C" {
void XP_DEBUG_OUT(const char *format, ...);
}

unsigned int GLXPlayerHttp::GetSendPercentage()
{
    if (!m_ciPhoneSocket)
        return 0;

    return m_ciPhoneSocket->GetSendPercentage();
}

char *GLXPlayerHttp::GetServerAddress()
{
    return m_serverAddress;
}

void GLXPlayerHttp::Start()
{
    m_ciPhoneSocket->Start();
}

bool GLXPlayerHttp::IsSendByPost()
{
    return m_isSendByPost;
}

GLXPlayerHttp::GLXPlayerHttp(char *serverAddress, char *config, char *version)
{
    if (serverAddress)
        m_serverAddress = XP_API_STRNEW(serverAddress);
    else
        m_serverAddress = 0;

    if (config)
        m_unk_414 = XP_API_STRNEW(config);
    else
        m_unk_414 = 0;

    if (version)
        m_unk_418 = XP_API_STRNEW(version);
    else
        m_unk_418 = 0;

    m_ciPhoneSocket = GLXPlayerSocketFactory::GetSocket(serverAddress, 80, this);
    m_unk_41C = 0;
    m_unk_420 = 0;
    m_response = 0;
    m_responseLen = 0;
}

void GLXPlayerHttp::sendByGetWithNoVer(char *url, char *data)
{
    XP_DEBUG_OUT("GLXPlayerHttp::sendByGet()\n");
    if (!url || !data) {
        XP_DEBUG_OUT("GLXPlayerHttp::sendByGet() invalid parameters\n");
        return;
    }

    char path[256];
    char host[256];
    memset(path, 0, sizeof(path));
    memset(host, 0, sizeof(host));
    XP_API_MEMSET(path, 0, 0x100);
    XP_API_MEMSET(host, 0, 0x100);

    int slash = XP_API_PARSE_DATA(url, path, 2, '/');
    XP_API_MEMSET(path, 0, 0x100);
    XP_API_MEMCPY(path, url + slash, XP_API_STRLEN(url) - slash);
    XP_API_PARSE_DATA(path, host, 0, '/');
    XP_API_STRLEN(path);
    int hostLen = XP_API_STRLEN(host);
    char * hostCopy = new char[hostLen + 1];
    XP_API_MEMSET(hostCopy, 0, hostLen + 1);
    XP_API_MEMCPY(hostCopy, host, hostLen);

    XP_API_MEMSET(pad_8, 0, 0x400);
    if (m_response) {
        delete m_response;
        m_response = 0;
    }

    XP_API_STRCPY(pad_8, "GET ");
    XP_API_STRCAT(pad_8, url);
    XP_API_STRCAT(pad_8, "?");
    XP_API_STRCAT(pad_8, data);
    XP_API_STRCAT(pad_8, " HTTP/1.1\r\n");
    XP_API_STRCAT(pad_8, "Host: ");
    XP_API_STRCAT(pad_8, hostCopy);
    XP_API_STRCAT(pad_8, "\r\n\r\n");

    if (hostCopy)
        delete hostCopy;

    m_isSendByPost = false;
    Start();

    if (m_response) {
        delete m_response;
        m_response = 0;
    }
    m_responseLen = 0;
}

void GLXPlayerHttp::sendByGet(char *url, char *data)
{
    XP_DEBUG_OUT("GLXPlayerHttp::sendByGet()\n");
    if (!url || !data) {
        XP_DEBUG_OUT("GLXPlayerHttp::sendByGet() invalid parameters\n");
        return;
    }

    char path[256];
    char host[256];
    memset(path, 0, sizeof(path));
    memset(host, 0, sizeof(host));
    XP_API_MEMSET(path, 0, 0x100);
    XP_API_MEMSET(host, 0, 0x100);

    int slash = XP_API_PARSE_DATA(url, path, 2, '/');
    XP_API_MEMSET(path, 0, 0x100);
    XP_API_MEMCPY(path, url + slash, XP_API_STRLEN(url) - slash);
    XP_API_PARSE_DATA(path, host, 0, '/');
    XP_API_STRLEN(path);
    int hostLen = XP_API_STRLEN(host);
    char * hostCopy = new char[hostLen + 1];
    XP_API_MEMSET(hostCopy, 0, hostLen + 1);
    XP_API_MEMCPY(hostCopy, host, hostLen);

    XP_API_MEMSET(pad_8, 0, 0x400);
    if (m_response) {
        delete m_response;
        m_response = 0;
    }

    XP_API_STRCPY(pad_8, "GET ");
    XP_API_STRCAT(pad_8, url);
    XP_API_STRCAT(pad_8, "?");
    XP_API_STRCAT(pad_8, data);
    XP_API_STRCAT(pad_8, "&v=");
    XP_API_STRCAT(pad_8, m_unk_414);
    XP_API_STRCAT(pad_8, " HTTP/1.1\r\n");
    XP_API_STRCAT(pad_8, "Host: ");
    XP_API_STRCAT(pad_8, hostCopy);
    XP_API_STRCAT(pad_8, "\r\n\r\n");

    if (hostCopy)
        delete hostCopy;

    m_isSendByPost = false;
    Start();

    if (m_response) {
        delete m_response;
        m_response = 0;
    }
    m_responseLen = 0;
}

void GLXPlayerHttp::sendVideoByPost(char *url, char *query, char *videoData, int &videoLength,
                                   char *filename)
{
    char path[256];
    char host[256];
    memset(path, 0, sizeof(path));
    memset(host, 0, sizeof(host));
    XP_API_MEMSET(path, 0, 0x100);
    XP_API_MEMSET(host, 0, 0x100);

    int slash = XP_API_PARSE_DATA(url, path, 2, '/');
    XP_API_MEMSET(path, 0, 0x100);
    XP_API_MEMCPY(path, url + slash, XP_API_STRLEN(url) - slash);
    XP_API_PARSE_DATA(path, host, 0, '/');
    XP_API_STRLEN(path);
    int hostLen = XP_API_STRLEN(host);
    char * hostCopy = new char[hostLen + 1];
    XP_API_MEMSET(hostCopy, 0, hostLen + 1);
    XP_API_MEMCPY(hostCopy, host, hostLen);

    if (m_unk_41C) {
        delete[] m_unk_41C;
        m_unk_41C = 0;
    }
    m_unk_41C = new char[videoLength + 0x400];
    XP_API_MEMSET(m_unk_41C, 0, videoLength + 0x400);
    char * payload = new char[videoLength + 0x400];
    XP_API_MEMSET(payload, 0, videoLength + 0x400);

    XP_API_STRCAT(query, "&v=");
    XP_API_STRCAT(query, m_unk_414);
    int multipartHeaderLen = sprintf(payload, "------GL_HTTP_POST_AVI\r\nContent-Disposition: form-data; name=\"file\"; filename=\"%s\"\r\nContent-Type: video/avi\r\n\r\n", filename);
    XP_API_MEMCPY(payload + multipartHeaderLen, videoData, videoLength);
    XP_API_MEMCPY(payload + multipartHeaderLen + videoLength, "\r\n------GL_HTTP_POST_AVI--\r\n", 0x1c);
    int payloadLength = videoLength + multipartHeaderLen + XP_API_STRLEN("\r\n------GL_HTTP_POST_AVI--\r\n");
    int requestHeaderLen = sprintf(m_unk_41C, "POST %s?%s HTTP/1.1\r\nHost: %s\r\nAccept: */*\r\nContent-Type: multipart/form-data; boundary=----GL_HTTP_POST_AVI\r\nContent-length: %d\r\nProxy-Connection: Keep-Alive\r\nPragma: no-cache\r\n\r\n", url, query, hostCopy, payloadLength);
    videoLength = requestHeaderLen;
    XP_API_MEMCPY(m_unk_41C + requestHeaderLen, payload, payloadLength);
    videoLength = payloadLength + videoLength;
    m_unk_420 = videoLength;

    if (payload)
        delete[] payload;
    if (hostCopy)
        delete hostCopy;

    m_isSendByPost = true;
    Start();

    if (m_response) {
        delete m_response;
        m_response = 0;
    }
    m_responseLen = 0;
}

void GLXPlayerHttp::sendByPost(char *url, char *data)
{
    XP_DEBUG_OUT("GLXPlayerHttp::sendByPost()\n");
    if (!url || !data) {
        XP_DEBUG_OUT("GLXPlayerHttp::sendByPost() invalid parameters\n");
        return;
    }

    char path[256];
    char host[256];
    memset(path, 0, sizeof(path));
    memset(host, 0, sizeof(host));
    XP_API_MEMSET(path, 0, 0x100);
    XP_API_MEMSET(host, 0, 0x100);

    int slash = XP_API_PARSE_DATA(url, path, 2, '/');
    XP_API_MEMSET(path, 0, 0x100);
    XP_API_MEMCPY(path, url + slash, XP_API_STRLEN(url) - slash);
    XP_API_PARSE_DATA(path, host, 0, '/');
    XP_API_STRLEN(path);
    int hostLen = XP_API_STRLEN(host);
    char * hostCopy = new char[hostLen + 1];
    XP_API_MEMSET(hostCopy, 0, hostLen + 1);
    XP_API_MEMCPY(hostCopy, host, hostLen);

    XP_API_MEMSET(pad_8, 0, 0x400);
    if (m_response) {
        delete m_response;
        m_response = 0;
    }

    XP_API_STRCAT(data, "&v=");
    XP_API_STRCAT(data, m_unk_414);
    int dataLen = XP_API_STRLEN(data);
    sprintf(pad_8, "POST %s HTTP/1.1\r\nHost: %s\r\nContent-type: application/x-www-form-urlencoded\r\nContent-length: %d\r\n\r\n", url, hostCopy, dataLen);

    if (m_unk_41C) {
        delete m_unk_41C;
        m_unk_41C = 0;
    }
    int requestLen = XP_API_STRLEN(pad_8);
    requestLen += XP_API_STRLEN(data);
    unsigned int requestSize = static_cast<unsigned int>(requestLen + 1);
    m_unk_41C = new char[requestSize];
    XP_API_MEMSET(m_unk_41C, 0, requestSize);
    sprintf(m_unk_41C, "%s%s", pad_8, data);
    m_unk_420 = requestLen;

    if (hostCopy)
        delete hostCopy;

    m_isSendByPost = true;
    Start();

    if (m_response) {
        delete m_response;
        m_response = 0;
    }
    m_responseLen = 0;
}

GLXPlayerHttp::~GLXPlayerHttp()
{
    Cancel();

    if (m_serverAddress) {
        delete[] m_serverAddress;
        m_serverAddress = 0;
    }

    if (m_unk_414) {
        delete[] m_unk_414;
        m_unk_414 = 0;
    }

    if (m_unk_418) {
        delete[] m_unk_418;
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

int GLXPlayerHttp::GetRequestLength()
{
    if (!m_isSendByPost)
        return XP_API_STRLEN(pad_8);

    return m_unk_420;
}

void GLXPlayerHttp::downloadFile(char *host, char *path, char *cookie, char *referer,
                                 long rangeStart, long rangeEnd)
{
    XP_DEBUG_OUT("GLXPlayerHttp::downloadFile()\n");
    char range[20] = {0};

    XP_API_MEMSET(pad_8, 0, 0x400);
    XP_API_STRCAT(pad_8, "GET ");
    XP_API_STRCAT(pad_8, path);
    XP_API_STRCAT(pad_8, " HTTP/1.1");
    XP_API_STRCAT(pad_8, "\r\n");
    XP_API_STRCAT(pad_8, "Host:");
    XP_API_STRCAT(pad_8, host);
    XP_API_STRCAT(pad_8, "\r\n");
    if (referer) {
        XP_API_STRCAT(pad_8, "Referer:");
        XP_API_STRCAT(pad_8, referer);
        XP_API_STRCAT(pad_8, "\r\n");
    }
    XP_API_STRCAT(pad_8, "Accept:*/*");
    XP_API_STRCAT(pad_8, "\r\n");
    XP_API_STRCAT(pad_8, "User-Agent:Mozilla/4.0 (compatible; MSIE 5.00; Windows 98)");
    XP_API_STRCAT(pad_8, "\r\n");
    XP_API_STRCAT(pad_8, "Connection:Keep-Alive");
    XP_API_STRCAT(pad_8, "\r\n");
    if (cookie) {
        XP_API_STRCAT(pad_8, "Set Cookie:0");
        XP_API_STRCAT(pad_8, cookie);
        XP_API_STRCAT(pad_8, "\r\n");
    }
    if (rangeStart >= 0) {
        XP_API_STRCAT(pad_8, "Range: bytes=");
        XP_API_ITOA(rangeStart, range, 10);
        XP_API_STRCAT(pad_8, range);
        XP_API_STRCAT(pad_8, "-");
        if (rangeStart < rangeEnd) {
            XP_API_MEMSET(range, 0, 0x14);
            XP_API_ITOA(rangeEnd, range, 10);
            XP_API_STRCAT(pad_8, range);
        }
        XP_API_STRCAT(pad_8, "\r\n");
    }
    XP_API_STRCAT(pad_8, "\r\n");

    m_isSendByPost = false;
    Start();

    if (m_response) {
        delete m_response;
        m_response = 0;
    }
    m_responseLen = 0;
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

void GLXPlayerHttp::SetResponseLen(int responseLen)
{
    m_responseLen = responseLen;
}

int GLXPlayerHttp::GetResponseLen()
{
    return m_responseLen;
}

char *GLXPlayerHttp::GetResponse()
{
    return m_response;
}

bool GLXPlayerHttp::IsErrorOccurred()
{
    return m_ciPhoneSocket->IsErrorOccurred();
}

bool GLXPlayerHttp::IsInProgress()
{
    return m_ciPhoneSocket->IsInProgress();
}

void GLXPlayerHttp::UpdateRequest()
{
    m_ciPhoneSocket->Run();
}

char *GLXPlayerHttp::GetRequestData()
{
    if (m_isSendByPost)
        return m_unk_41C;

    return pad_8;
}
