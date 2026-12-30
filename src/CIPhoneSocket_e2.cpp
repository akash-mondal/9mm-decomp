#include "game/CIPhoneSocket.h"
#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <signal.h>
#include <sys/socket.h>

extern "C" char *XP_API_STRNEW(const char *source);
extern "C" void XP_DEBUG_OUT(const char *format, ...);
extern "C" int *__error();

static inline in_port_t SwapPort(in_port_t port)
{
    return static_cast<in_port_t>((port << 8) | (port >> 8));
}

bool CIPhoneSocket::SetNonBlocking()
{
    int flags = fcntl(m_socket, F_GETFL, 0);
    if (flags >= 0 && fcntl(m_socket, F_SETFL, flags | O_NONBLOCK) >= 0)
        return true;

    XP_DEBUG_OUT("CIPhoneSocket::SetNonBlocking() err = %d \n", GetLastError());
    CloseSocket();
    m_unk_4 = 7;
    return false;
}

int CIPhoneSocket::GetLastError()
{
    return *__error();
}

void CIPhoneSocket::Startup()
{
    struct sigaction action;
    action.sa_handler = SIG_IGN;
    sigaction(SIGPIPE, &action, NULL);
}

__attribute__((used))
inline
CIPhoneSocket::~CIPhoneSocket()
{
    CloseSocket();
}

int CIPhoneSocket::SendBroadcast(const char *buffer, int length, int port)
{
    sockaddr_in destination = {};
    destination.sin_family = AF_INET;
    destination.sin_addr.s_addr = static_cast<in_addr_t>(-1);
    destination.sin_port = SwapPort(port);

    int sent = sendto(m_socket, buffer, length, 0, reinterpret_cast<sockaddr *>(&destination), sizeof(destination));
    if (sent > 0)
    {
        XP_DEBUG_OUT("CIPhoneSocket::SendBroadcast() [%d] [%d] %s\n", port, sent, buffer);
    }
    else
    {
        XP_DEBUG_OUT("CIPhoneSocket::SendBroadcast() [%d] last error = [%d]\n", port, GetLastError());
    }
    return sent;
}

int CIPhoneSocket::GetSocketPort()
{
    sockaddr_in address = {};
    socklen_t addressLength = sizeof(address);
    getsockname(m_socket, reinterpret_cast<sockaddr *>(&address), &addressLength);
    return SwapPort(address.sin_port);
}

int CIPhoneSocket::RecvFromUnkownIP(char *buffer, int length, char **ipAddress, int *port)
{
    sockaddr_in sender = {};
    socklen_t senderLength = sizeof(sender);
    int received = recvfrom(m_socket, buffer, length, 0, reinterpret_cast<sockaddr *>(&sender), &senderLength);

    if (received > 0)
    {
        char *newIp = XP_API_STRNEW(inet_ntoa(sender.sin_addr));
        *ipAddress = newIp;
        *port = SwapPort(sender.sin_port);
        XP_DEBUG_OUT("CIPhoneSocket::RecvFromUnkownIP()\n [%s:%d] [%d] %s\n", *ipAddress, *port, received, buffer);
    }
    else if (received != 0)
    {
        XP_DEBUG_OUT("CIPhoneSocket::RecvFromUnkownIP() last error = [%d]\n", GetLastError());
    }
    return received;
}

int CIPhoneSocket::RecvFrom(char *buffer, int length)
{
    sockaddr_in sender = {};
    socklen_t senderLength = sizeof(sender);
    int received = recvfrom(m_socket, buffer, length, 0, reinterpret_cast<sockaddr *>(&sender), &senderLength);

    if (received > 0)
    {
        char *senderIp = XP_API_STRNEW(inet_ntoa(sender.sin_addr));
        int senderPort = SwapPort(sender.sin_port);
        XP_DEBUG_OUT("CIPhoneSocket::RecvFrom()\n [%s:%d] [%d] %s\n", senderIp, senderPort, received, buffer);
        delete[] senderIp;
    }
    else if (received != 0)
    {
        XP_DEBUG_OUT("CIPhoneSocket::RecvFrom() last error = [%d]\n", GetLastError());
    }
    return received;
}

int CIPhoneSocket::SendTo(const char *buffer, int length, const char *ipAddress, int port)
{
    sockaddr_in destination = {};
    destination.sin_family = AF_INET;
    destination.sin_addr.s_addr = inet_addr(ipAddress);
    destination.sin_port = SwapPort(port);

    int sent = sendto(m_socket, buffer, length, 0, reinterpret_cast<sockaddr *>(&destination), sizeof(destination));
    XP_DEBUG_OUT("CIPhoneSocket::SendTo()\n [%s:%d] [%d] %s\n", ipAddress, port, sent, buffer);
    return sent;
}

int CIPhoneSocket::Bind(char *ipAddress, unsigned short port)
{
    sockaddr_in address = {};
    address.sin_family = AF_INET;
    if (ipAddress != NULL)
        inet_addr(ipAddress);

    unsigned short originalPort = port;
    address.sin_port = SwapPort(port);

    int enabled = 1;
    setsockopt(m_socket, SOL_SOCKET, SO_REUSEADDR, &enabled, sizeof(enabled));

    int result = bind(m_socket, reinterpret_cast<sockaddr *>(&address), sizeof(address));
    int portOffset = 0;
    while (result < 0)
    {
        ++portOffset;
        ++port;
        address.sin_port = SwapPort(port);
        result = bind(m_socket, reinterpret_cast<sockaddr *>(&address), sizeof(address));
    }
    return originalPort + portOffset;
}

__attribute__((always_inline))
CIPhoneSocket::CIPhoneSocket(char *hostName, int port, GLXPlayerSocketObserver *observer)
    : GLXPlayerSocket(hostName, port, observer)
{
}

CIPhoneSocket *CIPhoneSocket::Accept()
{
    sockaddr_in clientAddress;
    clientAddress.sin_family = AF_INET;
    socklen_t clientAddressLength = sizeof(clientAddress);

    int acceptedSocket = accept(m_socket, reinterpret_cast<sockaddr *>(&clientAddress), &clientAddressLength);
    char *ipAddress = inet_ntoa(clientAddress.sin_addr);
    int port = SwapPort(clientAddress.sin_port);

    CIPhoneSocket *socket = new CIPhoneSocket(NULL, 0, NULL);
    socket->SetSocket(acceptedSocket);
    socket->SetAcceptIP(ipAddress);
    socket->SetAcceptPort(port);
    socket->SetSocketType(1);
    return socket;
}
