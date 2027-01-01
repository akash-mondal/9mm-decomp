#include "game/CIPhoneSocket.h"
#include "game/SockUtility.h"
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <pthread.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>

extern "C" {
int XP_API_GET_TIME();
int XP_API_STRLEN(const char *);
int XP_API_STRCMP(const char *, const char *);
char *XP_API_STRNEW(const char *);
void XP_API_MEMSET(void *, int, unsigned int);
void XP_API_MEMCPY(void *, const void *, unsigned int);
void XP_DEBUG_OUT(const char *, ...);
}

struct SockHostEntry
{
    char *m_name;
    char *m_aliases;
    int m_addrType;
    int m_addressLength;
    char **m_addresses;
};

static inline in_port_t SwapPort(in_port_t port)
{
    return static_cast<in_port_t>((port << 8) | (port >> 8));
}

SockHostEntry *SockUtility::m_hostTable[10];
volatile int SockUtility::m_hostTableLen;
volatile int SockUtility::m_gethostbynameState;

void SockUtility::threadGetHostByNameProcess(void *param)
{
    pthread_setcanceltype(0, NULL);
    m_gethostbynameState = 1;
    pthread_testcancel();
    struct hostent *host = gethostbyname(static_cast<char *>(param));
    pthread_testcancel();

    if (host != NULL)
    {
        const int len = m_hostTableLen;
        if (len < 10)
        {
            SockHostEntry **table = m_hostTable;
            table[len] = new SockHostEntry;
            XP_API_MEMSET(table[m_hostTableLen], 0, sizeof(SockHostEntry));
            table[m_hostTableLen]->m_addressLength = host->h_length;
            table[m_hostTableLen]->m_name = XP_API_STRNEW(static_cast<char *>(param));
            table[m_hostTableLen]->m_addresses = new char *[1];
            table[m_hostTableLen]->m_addresses[0] = new char[host->h_length];
            XP_API_MEMCPY(
                table[m_hostTableLen]->m_addresses[0],
                host->h_addr_list[0],
                host->h_length);
            m_hostTableLen = m_hostTableLen + 1;
        }
    }

    m_gethostbynameState = 0;
}

SockHostEntry *SockUtility::GetHostByName(char *name)
{
    if (name == NULL || XP_API_STRLEN(name) > 1024)
    {
        XP_DEBUG_OUT("SockUtility::GetHostByName server name invalid:%s.", name);
        return NULL;
    }

    if (m_gethostbynameState == 1)
    {
        XP_DEBUG_OUT("SockUtility::GetHostByName he gethostbyname thread is running.");
        return NULL;
    }

    for (int i = 0; i < m_hostTableLen; ++i)
    {
        if (m_hostTable[i] != NULL &&
            m_hostTable[i]->m_name != NULL &&
            XP_API_STRCMP(name, m_hostTable[i]->m_name) == 0)
        {
            XP_DEBUG_OUT("SockUtility::GetHostByName The gethostbyname thread is running.");
            return m_hostTable[i];
        }
    }

    if (m_gethostbynameState != 0)
        return NULL;

    XP_DEBUG_OUT("SockUtility::GetHostByName start get server:%s.", name);
    int now = XP_API_GET_TIME();
    m_gethostbynametimeStart.m_low = now;
    m_gethostbynametimeStart.m_high = now >> 31;
    m_gethostbynameState = 1;

    int err = pthread_create(
        &m_threadId,
        NULL,
        reinterpret_cast<void *(*)(void *)>(threadGetHostByNameProcess),
        name);
    if (err != 0)
    {
        XP_DEBUG_OUT("SockUtility::GetHostByName pthread_create failed:%d.", err);
        m_gethostbynameState = 0;
    }

    return NULL;
}

int CIPhoneSocket::Send(char *buffer, int length)
{
    char loggedBuffer[4096];
    int timestamp = XP_API_GET_TIME();
    int sent = send(m_socket, buffer, length, 0);

    if (sent < 0x1000)
    {
        XP_API_MEMSET(loggedBuffer, 0, sizeof(loggedBuffer));
        XP_API_MEMCPY(loggedBuffer, buffer, length);
        XP_DEBUG_OUT("CIPhoneSocket::Send() [time:%d]\n[%d] %s\n", timestamp, sent, loggedBuffer);
    }
    else
    {
        XP_DEBUG_OUT("CIPhoneSocket::Send() [time:%d]\n[%d]\n", timestamp, sent);
    }

    return sent;
}

int CIPhoneSocket::Select(XSocketSelectFlag flag)
{
    timeval timeout;
    timeout.tv_sec = 0;
    timeout.tv_usec = 0;
    int ret = -1;
    if (m_socket < 0)
        return ret;

    memset(&m_fdSet, 0, sizeof(m_fdSet));
    m_fdSet.fds_bits[static_cast<unsigned int>(m_socket) >> 5] |= 1 << (m_socket & 0x1f);

    if (flag == XSOCKET_SELECT_FLAG_0)
        ret = select(m_socket + 1, &m_fdSet, NULL, NULL, &timeout);
    else if (flag == XSOCKET_SELECT_FLAG_1)
        ret = select(m_socket + 1, NULL, &m_fdSet, NULL, &timeout);
    return ret;
}

bool CIPhoneSocket::Connect()
{
    if (m_unk_848 == 0)
    {
        sockaddr_in address;
        sockaddr *addr = reinterpret_cast<sockaddr *>(&address);
        XP_API_MEMSET(addr, 0, sizeof(address));
        address.sin_family = AF_INET;

        SockHostEntry *host = reinterpret_cast<SockHostEntry *>(m_unk_C);
        char *dst = reinterpret_cast<char *>(&address.sin_addr);
        XP_API_MEMCPY(dst, host->m_addresses[0], host->m_addressLength);
        address.sin_port = SwapPort(m_unk_10);

        if (!SetNonBlocking())
        {
            XP_DEBUG_OUT("CIPhoneSocket::Connect() err : can not set unblock!!!\n");
            CloseSocket();
            m_unk_4 = 7;
            m_unk_848 = 3;
            return false;
        }

        if (connect(m_socket, addr, sizeof(address)) < 0)
        {
            if (GetLastError() != EINPROGRESS)
            {
                XP_DEBUG_OUT("CIPhoneSocket::Connect() err = %d \n", GetLastError());
                CloseSocket();
                m_unk_4 = 7;
                m_unk_848 = 3;
                return false;
            }
        }

        m_unk_848 = 1;
        m_unk_850 = XP_API_GET_TIME();
        return false;
    }

    if (m_unk_848 != 1)
        return false;

    int selected = Select(XSOCKET_SELECT_FLAG_1);
    if (selected < 0)
    {
        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return false;
    }
    if (selected == 0)
    {
        if (XP_API_GET_TIME() - m_unk_850 <= 30000)
            return false;

        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return false;
    }

    int socketError;
    socklen_t errorLength = sizeof(socketError);
    if (getsockopt(m_socket, SOL_SOCKET, SO_ERROR, &socketError, &errorLength) < 0)
    {
        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return false;
    }
    if (socketError != 0)
    {
        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return false;
    }

    int flags = fcntl(m_socket, F_GETFL, 0);
    if (flags < 0)
    {
        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return false;
    }
    if (fcntl(m_socket, F_SETFL, flags & ~O_NONBLOCK) < 0)
    {
        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return false;
    }

    m_unk_848 = 2;
    return true;
}

CIPhoneSocket::~CIPhoneSocket()
{
    CloseSocket();
}

bool CIPhoneSocket::ConnectByName(char *name, unsigned short port)
{
    if (m_unk_848 == 0)
    {
        m_unk_C = GetHostByName(name);
        if (m_unk_C == 0)
        {
            if (m_unk_854 == 0)
                m_unk_854 = XP_API_GET_TIME();

            if (XP_API_GET_TIME() - m_unk_854 >= 10000)
            {
                XP_DEBUG_OUT("CIPhoneSocket::ConnectByName(): GetHostByName() err = %d \n", GetLastError());
                CloseSocket();
                m_unk_4 = 7;
                m_unk_848 = 3;
                m_unk_84C = 0;
            }
            return false;
        }

        sockaddr_in address;
        sockaddr *addr = reinterpret_cast<sockaddr *>(&address);
        XP_API_MEMSET(addr, 0, sizeof(address));
        address.sin_family = AF_INET;

        SockHostEntry *host = reinterpret_cast<SockHostEntry *>(m_unk_C);
        char *dst = reinterpret_cast<char *>(&address.sin_addr);
        XP_API_MEMCPY(dst, host->m_addresses[0], host->m_addressLength);
        if (port == 0)
            port = m_unk_10;
        address.sin_port = SwapPort(port);

        XP_DEBUG_OUT("CIPhoneSocket::ConnectByName(): Server name is: %s\n", name);
        XP_DEBUG_OUT("CIPhoneSocket::ConnectByName(): Server address is: %s\n", inet_ntoa(address.sin_addr));

        if (!SetNonBlocking())
        {
            XP_DEBUG_OUT("CIPhoneSocket::ConnectByName(): SetNonBlocking() err : can not set unblock!!!\n");
            CloseSocket();
            m_unk_4 = 7;
            m_unk_848 = 3;
            return false;
        }

        if (connect(m_socket, addr, sizeof(address)) < 0)
        {
            if (GetLastError() != EINPROGRESS)
            {
                XP_DEBUG_OUT("CIPhoneSocket::ConnectByName: connect() err = %d \n", GetLastError());
                CloseSocket();
                m_unk_4 = 7;
                m_unk_848 = 3;
                return false;
            }
        }

        m_unk_848 = 1;
        m_unk_850 = XP_API_GET_TIME();
        return false;
    }

    if (m_unk_848 != 1)
        return false;

    int selected = Select(XSOCKET_SELECT_FLAG_1);
    if (selected < 0)
    {
        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return false;
    }
    if (selected == 0)
    {
        if (XP_API_GET_TIME() - m_unk_850 <= 30000)
            return false;

        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return false;
    }

    int socketError;
    socklen_t errorLength = sizeof(socketError);
    if (getsockopt(m_socket, SOL_SOCKET, SO_ERROR, &socketError, &errorLength) < 0)
    {
        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return false;
    }
    if (socketError != 0)
    {
        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return false;
    }

    int flags = fcntl(m_socket, F_GETFL, 0);
    if (flags < 0)
    {
        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return false;
    }
    if (fcntl(m_socket, F_SETFL, flags & ~O_NONBLOCK) < 0)
    {
        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return false;
    }

    m_unk_848 = 2;
    return true;
}

int CIPhoneSocket::GetSocketPort()
{
    sockaddr_in address = {};
    int addressLength = sizeof(address);
    getsockname(m_socket, reinterpret_cast<sockaddr *>(&address), reinterpret_cast<socklen_t *>(&addressLength));
    return SwapPort(address.sin_port);
}

int CIPhoneSocket::RecvFromUnkownIP(char *buffer, int length, char **ipAddress, int *port)
{
    sockaddr_in sender = {};
    sender.sin_family = AF_INET;
    int senderLength = sizeof(sender);
    int received = recvfrom(m_socket, buffer, length, 0, reinterpret_cast<sockaddr *>(&sender), reinterpret_cast<socklen_t *>(&senderLength));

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
    sender.sin_family = AF_INET;
    int senderLength = sizeof(sender);
    int received = recvfrom(m_socket, buffer, length, 0, reinterpret_cast<sockaddr *>(&sender), reinterpret_cast<socklen_t *>(&senderLength));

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
    ++port;
    int portOffset = 0;
    while (result < 0)
    {
        ++portOffset;
        address.sin_port = SwapPort(port);
        result = bind(m_socket, reinterpret_cast<sockaddr *>(&address), sizeof(address));
        ++port;
    }
    return originalPort + static_cast<unsigned short>(portOffset);
}

int CIPhoneSocket::ConnectTo(char *ip, int port)
{
    int result = 0;
    if (m_unk_848 == 0)
    {
        sockaddr_in address;
        sockaddr *pAddress = reinterpret_cast<sockaddr *>(&address);
        XP_API_MEMSET(pAddress, 0, sizeof(address));
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = inet_addr(ip);
        address.sin_port = SwapPort(port);

        if (!SetNonBlocking())
        {
            XP_DEBUG_OUT("CIPhoneSocket::ConnectTo() err : can not set unblock!!!\n");
        }
        else if (connect(m_socket, pAddress, sizeof(address)) < 0)
        {
            if (GetLastError() != EINPROGRESS)
            {
                XP_DEBUG_OUT("CIPhoneSocket::Connect() err = %d \n", GetLastError());
            }
            else
            {
                m_unk_848 = 1;
                return 0;
            }
        }
        else
        {
            m_unk_848 = 1;
            return 0;
        }
    }
    else if (m_unk_848 == 1)
    {
        int selected = Select(XSOCKET_SELECT_FLAG_1);
        if (selected < 0)
        {
        }
        else if (selected == 0)
            return 0;
        else
        {
            int socketError;
            socklen_t errorLength = sizeof(socketError);
            if (getsockopt(m_socket, SOL_SOCKET, SO_ERROR, &socketError, &errorLength) >= 0 && socketError == 0)
            {
                int flags = fcntl(m_socket, F_GETFL, 0);
                if (flags >= 0 && fcntl(m_socket, F_SETFL, flags & ~O_NONBLOCK) >= 0)
                {
                    m_unk_848 = 2;
                    return 1;
                }
            }
        }
    }
    else
    {
        return 0;
    }
    CloseSocket();
    m_unk_4 = 7;
    m_unk_848 = 3;
    return result;
}

CIPhoneSocket::CIPhoneSocket(char *hostName, int port, GLXPlayerSocketObserver *observer)
    : GLXPlayerSocket(hostName, port, observer)
{
}

CIPhoneSocket *CIPhoneSocket::Accept()
{
    sockaddr_in clientAddress;
    clientAddress.sin_family = AF_INET;
    int clientAddressLength = sizeof(clientAddress);

    int acceptedSocket = accept(m_socket, reinterpret_cast<sockaddr *>(&clientAddress), reinterpret_cast<socklen_t *>(&clientAddressLength));
    char *ipAddress = inet_ntoa(clientAddress.sin_addr);
    int port = SwapPort(clientAddress.sin_port);

    CIPhoneSocket *socket = new CIPhoneSocket(NULL, 0, NULL);
    socket->SetSocket(acceptedSocket);
    socket->SetAcceptIP(ipAddress);
    socket->SetAcceptPort(port);
    socket->SetSocketType(1);
    return socket;
}
