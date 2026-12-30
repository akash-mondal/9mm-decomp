#include "game/CIPhoneSocket.h"
#include "game/SockUtility.h"
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>

enum
{
    kSockRaw = 2,
    kIpProtoIcmp = 1,
    kSoBroadcast = 0x20
};

extern "C" void XP_API_MEMSET(void *memory, int value, unsigned int size);
extern "C" void XP_API_MEMCPY(void *destination, const void *source, unsigned int size);
extern "C" char *XP_API_STRNEW(const char *source);
extern "C" int XP_API_GET_TIME();
extern "C" void XP_DEBUG_OUT(const char *format, ...);

bool CIPhoneSocket::IsReadyForRW()
{
    const unsigned int socket = static_cast<unsigned int>(m_socket);
    const int mask = 1 << (socket & 0x1f);
    return (m_fdSet.fds_bits[socket >> 5] & mask) > 0;
}

int CIPhoneSocket::GetHostByName(char *hostName)
{
    return reinterpret_cast<int>(SockUtility::GetHostByName(hostName));
}

void CIPhoneSocket::SetBroadcast()
{
    int enabled = 1;
    if (setsockopt(m_socket, SOL_SOCKET, kSoBroadcast, &enabled, sizeof(enabled)) < 0)
    {
        int error = GetLastError();
        XP_DEBUG_OUT("CIPhoneSocket::SetBroadcast() last error = [%d]\n", error);
    }
}

void CIPhoneSocket::Listen(int backlog)
{
    if (listen(m_socket, backlog) < 0)
        XP_DEBUG_OUT("Listen failed!\n");
}

int CIPhoneSocket::GetSocketAddr()
{
    char hostName[256];
    XP_API_MEMSET(hostName, 0, sizeof(hostName));
    if (gethostname(hostName, sizeof(hostName)) != 0)
        return 0;

    hostent *host = gethostbyname(hostName);
    if (host == 0)
        return 0;

    in_addr address;
    address.s_addr = *reinterpret_cast<unsigned int *>(host->h_addr_list[0]);
    return reinterpret_cast<int>(inet_ntoa(address));
}

bool CIPhoneSocket::GetHostName(char **hostName)
{
    char name[255];
    gethostname(name, sizeof(name));
    *hostName = XP_API_STRNEW(name);
    return false;
}

bool CIPhoneSocket::CreateIcmpSocket()
{
    m_socket = socket(AF_INET, kSockRaw, kIpProtoIcmp);
    if (m_socket < 0)
        return false;

    m_socketType = 2;
    return true;
}

bool CIPhoneSocket::CreateUdpSocket()
{
    m_socket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (m_socket < 0)
        return false;

    m_socketType = 2;
    return true;
}

bool CIPhoneSocket::CreateTcpSocket()
{
    m_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (m_socket < 0)
        return false;

    m_socketType = 1;
    return true;
}

bool CIPhoneSocket::CreateSocket()
{
    m_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (m_socket >= 0)
        return true;

    int error = GetLastError();
    XP_DEBUG_OUT("CWin32Socket::CreateSocket() error [%d] \n", error);
    m_unk_4 = 7;
    return false;
}

int CIPhoneSocket::Recv(char *buffer, int length)
{
    int received = recv(m_socket, buffer, length, 0);
    XP_API_GET_TIME();
    return received;
}

int CIPhoneSocket::Send(char *buffer, int length)
{
    char loggedBuffer[4096];
    int timestamp = XP_API_GET_TIME();
    int sent = send(m_socket, buffer, length, 0);

    if (sent >= 0x1000)
    {
        XP_DEBUG_OUT("CIPhoneSocket::Send() [time:%d]\n[%d]\n", timestamp, sent);
    }
    else
    {
        XP_API_MEMSET(loggedBuffer, 0, sizeof(loggedBuffer));
        XP_API_MEMCPY(loggedBuffer, buffer, length);
        XP_DEBUG_OUT("CIPhoneSocket::Send() [time:%d]\n[%d] %s\n", timestamp, sent, loggedBuffer);
    }

    return sent;
}

int CIPhoneSocket::Select(XSocketSelectFlag flag)
{
    timeval timeout = {0, 0};
    if (m_socket < 0)
        return -1;

    memset(&m_fdSet, 0, sizeof(m_fdSet));
    m_fdSet.fds_bits[static_cast<unsigned int>(m_socket) >> 5] |= 1 << (m_socket & 0x1f);

    if (flag == XSOCKET_SELECT_FLAG_0)
        return select(m_socket + 1, &m_fdSet, 0, 0, &timeout);
    if (flag != XSOCKET_SELECT_FLAG_1)
        return -1;
    return select(m_socket + 1, 0, &m_fdSet, 0, &timeout);
}

bool CIPhoneSocket::CloseSocket()
{
    if (m_socket >= 0)
    {
        XP_DEBUG_OUT("CloseSocket() [%d]\n", m_socket);
        close(m_socket);
        m_socket = -1;
    }
    return true;
}
