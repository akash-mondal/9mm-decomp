// GLXPlayerSocket.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "game/GLXPlayerSocket.h"
#include "game/GLXPlayerSocketObserver.h"
#include <cstdlib>
#include <cstring>
#include <string>

extern "C" {
int XP_API_ATOI(const char *text);
int XP_API_GET_TIME();
int XP_API_STRLEN(const char *text);
char *XP_API_STRNEW(const char *text);
void XP_API_MEMSET(void *destination, int value, unsigned int count);
void XP_API_MEMCPY(void *destination, const void *source, unsigned int count);
void XP_DEBUG_OUT(const char *format, ...);
}
void XP_API_TOLOWER(const char *text, char *lower);

namespace {

enum SocketState {
    STATE_IDLE,
    STATE_RESOLVE,
    STATE_CONNECT,
    STATE_SEND,
    STATE_RECEIVE,
    STATE_COMPLETE,
    STATE_FINISHED,
    STATE_ERROR,
    STATE_CANCELLED
};

const int BUFFER_SIZE = 2048;
const int RESOLVE_TIMEOUT = 9999;

}

void GLXPlayerSocket::Run()
{
    if (m_unk_4 == STATE_IDLE || m_unk_4 == STATE_ERROR || m_unk_4 == STATE_CANCELLED) {
        XP_DEBUG_OUT("GLXPlayerSocket::Run(): m_state is %d, quit Run()!!\n", m_unk_4);
        return;
    }

    switch (m_unk_4) {
    case STATE_RESOLVE:
        if (!m_unk_C) {
            m_unk_C = GetHostByName(m_unk_14);
            if (!m_unk_C) {
                if (XP_API_GET_TIME() - m_unk_854 > RESOLVE_TIMEOUT) {
                    XP_DEBUG_OUT("XSocket::Run() err = %d \n", GetLastError());
                    m_unk_84C = 0;
                    m_unk_4 = STATE_ERROR;
                }
                break;
            }
        }
        if (!CreateSocket()) {
            XP_DEBUG_OUT("XSocket::Run() err = %d \n", GetLastError());
            break;
        }
        m_unk_4 = STATE_CONNECT;
        break;

    case STATE_CONNECT:
        if (!Connect()) {
            if (m_unk_848 == 1) {
                XP_DEBUG_OUT("XSocket::Run(): Connecting... \n");
                return;
            }
            XP_DEBUG_OUT("XSocket::Run() err = %d \n", GetLastError());
            CloseSocket();
            m_unk_4 = STATE_ERROR;
            m_unk_848 = 0;
            break;
        }
        XP_DEBUG_OUT("XSocket::Run(): Connected \n");
        m_unk_838 = 0;
        m_unk_83C = 0;
        m_unk_840 = XP_API_GET_TIME();
        m_unk_848 = 0;
        m_unk_4 = STATE_SEND;
        break;

    case STATE_SEND: {
        int ready = Select(XSOCKET_SELECT_FLAG_1);
        if (ready < 0) {
            XP_DEBUG_OUT("XSocket::Run() err = %d \n", GetLastError());
            CloseSocket();
            m_unk_4 = STATE_ERROR;
            break;
        }
        if (ready == 0)
            break;
        int total = m_glxPlayerSocketObserver->GetRequestLength();
        char *data = m_glxPlayerSocketObserver->GetRequestData();
        int sent;
        if (total - m_unk_838 > BUFFER_SIZE)
            sent = Send(data + m_unk_838, BUFFER_SIZE);
        else
            sent = Send(data + m_unk_838, total - m_unk_838);
        if (sent < 0) {
            XP_DEBUG_OUT("XSocket::Run() err = %d \n", GetLastError());
            CloseSocket();
            m_unk_4 = STATE_ERROR;
            break;
        }
        m_unk_838 += sent;
        if (total > 0)
            m_unk_83C = m_unk_838 * 100 / total;
        if (total == m_unk_838) {
            XP_DEBUG_OUT("XSocket::Run(): Send successful. \n");
            m_unk_81C = 0;
            m_unk_82C = "";
            m_unk_830 = false;
            m_unk_831 = true;
            m_unk_832 = false;
            XP_DEBUG_OUT("XSocket::Run(): The amount of sent is: %d\n", total);
            XP_DEBUG_OUT("XSocket::Run(): The time of sent is: %d\n", XP_API_GET_TIME() - m_unk_840);
            m_unk_844 = XP_API_GET_TIME();
            m_unk_4 = STATE_RECEIVE;
        }
        break;
    }

    case STATE_RECEIVE: {
        if (Select(XSOCKET_SELECT_FLAG_0) <= 0)
            break;
        XP_DEBUG_OUT("XSocket::Run(): Have someting to receive. \n");
        XP_API_MEMSET(pad_1C, 0, BUFFER_SIZE);
        int received = Recv(pad_1C, BUFFER_SIZE);
        if (received < 0) {
            XP_DEBUG_OUT("XSocket::Run() err = %d \n", GetLastError());
            CloseSocket();
            m_unk_4 = STATE_ERROR;
            m_glxPlayerSocketObserver->SetResponseLen(0);
            break;
        }
        if (received == 0) {
            XP_DEBUG_OUT("XSocket::Run(): Close connection \n");
            if (!m_unk_832)
                ParseChunkedContent();
            m_glxPlayerSocketObserver->SetResponseData(const_cast<char *>(m_unk_82C.c_str()), m_unk_82C.length());
            m_unk_82C = "";
            m_unk_4 = STATE_FINISHED;
            break;
        }
        m_unk_82C.append(pad_1C, received);
        if (m_unk_831) {
            int headerEnd = m_unk_82C.find("\r\n\r\n", 0);
            if (headerEnd <= 0)
                break;
            headerEnd = m_unk_82C.find("\r\n\r\n", 0);
            if (ParseHttpHeader("Content-Length") >= 0) {
                m_unk_834 = CalculateTotalLength();
                m_unk_832 = true;
            }
            RemoveHttpHeader();
            m_unk_831 = false;
        }
        unsigned int length = m_unk_82C.length();
        m_glxPlayerSocketObserver->SetResponseLen(length);
        if (m_unk_832 && length == m_unk_834) {
            m_unk_4 = STATE_COMPLETE;
            XP_DEBUG_OUT("XSocket::Run(): The amount of recv is: %d\n", length);
            XP_DEBUG_OUT("XSocket::Run(): The time of recv is: %d\n", XP_API_GET_TIME() - m_unk_844);
        }
        break;
    }

    case STATE_COMPLETE:
        XP_DEBUG_OUT("XSocket::Run(): Close connection \n");
        CloseSocket();
        m_glxPlayerSocketObserver->SetResponseData(const_cast<char *>(m_unk_82C.c_str()), m_unk_82C.length());
        m_unk_82C = "";
        m_unk_4 = STATE_FINISHED;
        break;
    }
}

// Position of the named field in the received header, without regard to case.
int GLXPlayerSocket::ParseHttpHeader(char *name)
{
    int nameSize = XP_API_STRLEN(name) + 1;
    char *lowerName = new char[nameSize];
    XP_API_MEMSET(lowerName, 0, nameSize);
    XP_API_TOLOWER(name, lowerName);

    int headerEnd = m_unk_82C.find("\r\n\r\n", 0);
    char *header = new char[headerEnd + 1];
    char *lowerHeader = new char[headerEnd + 1];
    XP_API_MEMSET(header, 0, headerEnd + 1);
    XP_API_MEMSET(lowerHeader, 0, headerEnd + 1);
    XP_API_MEMCPY(header, m_unk_82C.c_str(), headerEnd);
    XP_API_TOLOWER(header, lowerHeader);

    std::string text(lowerHeader);
    int position = text.find(lowerName, 0);
    if (lowerName)
        delete[] lowerName;
    if (header)
        delete[] header;
    if (lowerHeader)
        delete[] lowerHeader;
    return position;
}

bool GLXPlayerSocket::ParseChunkedContent()
{
    std::string content = m_unk_82C;
    m_unk_82C = "";
    std::string chunkSizeText = "";
    std::string chunkData = "";
    XP_DEBUG_OUT("The http content is:\n%s\n", content.c_str());

    int position = 0;
    int lineEnd = content.find("\r\n", 0);
    XP_DEBUG_OUT("The posChunkSize is: %d", lineEnd);
    if (lineEnd <= 0)
        return false;
    chunkSizeText = content.substr(0, lineEnd);
    for (int i = 0; i < lineEnd; ++i)
        XP_DEBUG_OUT("The charactor is:\n%d\n", chunkSizeText.at(i));

    int sizeEnd = chunkSizeText.find(" ", 0);
    XP_DEBUG_OUT("The tmpPosChunkSize is: %d", sizeEnd);
    if (sizeEnd > 0) {
        chunkSizeText = chunkSizeText.substr(0, sizeEnd);
        for (int i = 0; i < sizeEnd; ++i)
            XP_DEBUG_OUT("The charactor is:\n%d\n", chunkSizeText.at(i));
    }
    int chunkSize = strtol(chunkSizeText.c_str(), 0, 16);
    XP_DEBUG_OUT("The chunk size is: %d\n", chunkSize);
    position = lineEnd + 2;
    XP_DEBUG_OUT("current pos is: %d\n", position);

    while (chunkSize > 0) {
        chunkData = content.substr(position, chunkSize);
        XP_DEBUG_OUT("chunkDataBuf is:\n%s\n", chunkData.c_str());
        m_unk_82C.append(chunkData);
        XP_DEBUG_OUT("current whole content is:\n%s\n", m_unk_82C.c_str());
        position = chunkSize + position + 2;
        XP_DEBUG_OUT("current pos is: %d\n", position);

        lineEnd = content.find("\r\n", position);
        XP_DEBUG_OUT("The posChunkSize is: %d\n", lineEnd);
        if (lineEnd <= 0)
            return false;
        // The original passes the end position as the length here.
        chunkSizeText = content.substr(position, lineEnd);
        XP_DEBUG_OUT("The chunkSizeBuf is: %s\n", chunkSizeText.c_str());
        for (int i = position, k = 0; i < lineEnd; ++i, ++k)
            XP_DEBUG_OUT("The charactor is:\n%d\n", chunkSizeText.at(k));

        sizeEnd = chunkSizeText.find(" ", 0);
        XP_DEBUG_OUT("The tmpPosChunkSize is: %d\n", sizeEnd);
        if (sizeEnd > 0) {
            chunkSizeText = chunkSizeText.substr(0, sizeEnd);
            for (int i = 0; i < sizeEnd; ++i)
                XP_DEBUG_OUT("The charactor is:\n%d\n", chunkSizeText.at(i));
        }
        chunkSize = strtol(chunkSizeText.c_str(), 0, 16);
        XP_DEBUG_OUT("The chunk size is: %d\n", chunkSize);
        position = position + lineEnd + 2;
        XP_DEBUG_OUT("current pos is: %d\n", position);
    }
    return true;
}

void GLXPlayerSocket::RemoveHttpHeader()
{
    int headerEnd = m_unk_82C.find("\r\n\r\n", 0);
    if (headerEnd > 0)
        m_unk_82C = m_unk_82C.substr(headerEnd + XP_API_STRLEN("\r\n\r\n"));
}

int GLXPlayerSocket::CalculateTotalLength()
{
    char fieldName[] = "\r\nContent-Length:";
    char otherFieldName[] = "\r\nContent-length:";
    int headerEnd = m_unk_82C.find("\r\n\r\n", 0);
    if (headerEnd < 0)
        return -1;

    std::string header = m_unk_82C.substr(0, headerEnd);
    int length = 0;
    int position = header.find(fieldName, 0);
    if (position < 0) {
        position = header.find(otherFieldName, 0);
        if (position >= 0) {
            std::string value = header.substr(position + XP_API_STRLEN(otherFieldName));
            int lineEnd = value.find("\r\n", 0);
            if (lineEnd < 0)
                return -1;
            value = value.substr(0, lineEnd);
            length = XP_API_ATOI(value.c_str());
        }
    } else {
        std::string value = header.substr(position + XP_API_STRLEN(fieldName));
        int lineEnd = value.find("\r\n", 0);
        if (lineEnd < 0)
            return -1;
        value = value.substr(0, lineEnd);
        length = XP_API_ATOI(value.c_str());
    }
    return length;
}

GLXPlayerSocket::GLXPlayerSocket(char *host, int port, GLXPlayerSocketObserver *observer)
    : m_unk_10(port), m_glxPlayerSocketObserver(observer)
{
    if (host)
        m_unk_14 = XP_API_STRNEW(host);
    else
        m_unk_14 = 0;
    m_unk_C = 0;
    m_socket = -1;
    m_unk_824 = 0;
    m_unk_848 = 0;
    m_unk_84C = 0;
    m_unk_850 = 0;
    m_unk_854 = 0;
    m_unk_838 = 0;
    m_unk_83C = 0;
    m_unk_840 = 0;
    m_unk_844 = 0;
}

void GLXPlayerSocket::SetAcceptIP(char *address)
{
    m_unk_824 = XP_API_STRNEW(address);
}

void GLXPlayerSocket::Start()
{
    m_unk_81C = 0;
    XP_API_MEMSET(pad_1C, 0, BUFFER_SIZE);
    m_unk_4 = STATE_RESOLVE;
    m_unk_854 = XP_API_GET_TIME();
    m_unk_C = 0;
    m_socket = -1;
}

GLXPlayerSocket::~GLXPlayerSocket()
{
    if (m_unk_824) {
        delete[] m_unk_824;
        m_unk_824 = 0;
    }
    if (m_unk_14) {
        delete[] m_unk_14;
        m_unk_14 = 0;
    }
}

bool GLXPlayerSocket::IsErrorOccurred()
{
    return m_unk_4 == STATE_ERROR;
}

bool GLXPlayerSocket::IsInProgress()
{
    if (m_unk_4 != STATE_IDLE && m_unk_4 != STATE_ERROR && m_unk_4 != STATE_CANCELLED)
        return m_unk_4 != STATE_FINISHED;
    return false;
}

void GLXPlayerSocket::Cancel()
{
    if (m_unk_4 != STATE_IDLE && m_unk_4 != STATE_ERROR && m_unk_4 != STATE_FINISHED) {
        m_unk_4 = STATE_CANCELLED;
        m_unk_848 = 0;
        CloseSocket();
    }
}

unsigned int GLXPlayerSocket::GetSendPercentage()
{
    if (m_unk_83C > 100)
        return 0;
    return m_unk_83C;
}

void GLXPlayerSocket::SetSocketType(int type)
{
    m_socketType = type;
}

void GLXPlayerSocket::SetSocket(int socket)
{
    m_socket = socket;
}

void GLXPlayerSocket::SetAcceptPort(int port)
{
    m_acceptPort = port;
}
