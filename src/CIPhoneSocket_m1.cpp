#include "game/CIPhoneSocket.h"
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <unistd.h>

extern "C" int XP_API_GET_TIME();
extern "C" void XP_API_MEMSET(void *memory, int value, unsigned int size);
extern "C" void XP_API_MEMCPY(void *destination, const void *source, unsigned int size);
extern "C" char *XP_API_STRCHR(char *string, int character, int count);
extern "C" char *XP_API_STRCPY(char *destination, const char *source);
extern "C" int XP_API_STRCMP(const char *left, const char *right);
extern "C" void XP_DEBUG_OUT(const char *format, ...);

struct SockHostEntry
{
    char *m_name;
    char *m_1;
    int m_2;
    int m_addressLength;
    char **m_addresses;
};

struct SockIfreq
{
    char m_name[16];
    union
    {
        struct sockaddr m_address;
        short m_flags;
    } m_data;
};

struct SockIfconf
{
    int m_length;
    char *m_buffer;
};

static const unsigned long kIoctlGetInterfaceList = 0xc0086924UL;
static const unsigned long kIoctlGetInterfaceFlags = 0xc0206911UL;
static const int kInterfaceUp = 1;

static inline in_port_t SwapPort(in_port_t port)
{
    return static_cast<in_port_t>((port << 8) | (port >> 8));
}

bool CIPhoneSocket::Connect()
{
    if (m_unk_848 == 0)
    {
        sockaddr_in address;
        XP_API_MEMSET(&address, 0, sizeof(address));
        address.sin_family = AF_INET;

        SockHostEntry *host = reinterpret_cast<SockHostEntry *>(m_unk_C);
        XP_API_MEMCPY(&address.sin_addr, host->m_addresses[0], host->m_addressLength);
        address.sin_port = SwapPort(m_unk_10);

        if (!SetNonBlocking())
        {
            XP_DEBUG_OUT("CIPhoneSocket::Connect() err : can not set unblock!!!\n");
            CloseSocket();
            m_unk_4 = 7;
            m_unk_848 = 3;
            return 0;
        }

        if (connect(m_socket, reinterpret_cast<sockaddr *>(&address), sizeof(address)) < 0 &&
            GetLastError() != EINPROGRESS)
        {
            XP_DEBUG_OUT("CIPhoneSocket::Connect() err = %d \n", GetLastError());
            CloseSocket();
            m_unk_4 = 7;
            m_unk_848 = 3;
            return 0;
        }

        m_unk_848 = 1;
        m_unk_850 = XP_API_GET_TIME();
        return 0;
    }

    if (m_unk_848 != 1)
        return 0;

    int selected = Select(XSOCKET_SELECT_FLAG_1);
    if (selected < 0)
    {
        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return 0;
    }
    if (selected == 0)
    {
        if (XP_API_GET_TIME() - m_unk_850 <= 30000)
            return 0;

        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return 0;
    }

    int socketError;
    socklen_t errorLength = sizeof(socketError);
    if (getsockopt(m_socket, SOL_SOCKET, SO_ERROR, &socketError, &errorLength) < 0 || socketError != 0)
    {
        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return 0;
    }

    int flags = fcntl(m_socket, F_GETFL, 0);
    if (flags < 0)
    {
        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return 0;
    }
    if (fcntl(m_socket, F_SETFL, flags & ~O_NONBLOCK) < 0)
    {
        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return 0;
    }

    m_unk_848 = 2;
    return 1;
}

int CIPhoneSocket::GetLocalIP(char *localIp)
{
    char buffer[4000];
    SockIfconf config;
    config.m_length = sizeof(buffer);
    config.m_buffer = buffer;

    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd == -1 || ioctl(fd, kIoctlGetInterfaceList, &config) < 0)
        return 0;

    char *current = buffer;
    while (current < buffer + config.m_length)
    {
        SockIfreq *request = reinterpret_cast<SockIfreq *>(current);
        char *address = inet_ntoa(reinterpret_cast<struct sockaddr_in *>(&request->m_data.m_address)->sin_addr);

        unsigned int stride = sizeof(SockIfreq);
        if (request->m_data.m_address.sa_len >= sizeof(struct sockaddr_in))
            stride = request->m_data.m_address.sa_len + sizeof(request->m_name);

        if (request->m_data.m_address.sa_family == AF_INET)
        {
            char *colon = XP_API_STRCHR(request->m_name, ':', 1);
            if (colon)
                *colon = '\0';

            ioctl(fd, kIoctlGetInterfaceFlags, request);
            if ((request->m_data.m_flags & kInterfaceUp) && XP_API_STRCMP(address, "127.0.0.1") != 0)
                XP_API_STRCPY(localIp, address);
        }

        current += stride;
    }

    close(fd);
    return 1;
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
        XP_API_MEMSET(&address, 0, sizeof(address));
        address.sin_family = AF_INET;

        SockHostEntry *host = reinterpret_cast<SockHostEntry *>(m_unk_C);
        XP_API_MEMCPY(&address.sin_addr, host->m_addresses[0], host->m_addressLength);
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

        if (connect(m_socket, reinterpret_cast<sockaddr *>(&address), sizeof(address)) < 0 &&
            GetLastError() != EINPROGRESS)
        {
            XP_DEBUG_OUT("CIPhoneSocket::ConnectByName: connect() err = %d \n", GetLastError());
            CloseSocket();
            m_unk_4 = 7;
            m_unk_848 = 3;
            return false;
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
    if (getsockopt(m_socket, SOL_SOCKET, SO_ERROR, &socketError, &errorLength) < 0 || socketError != 0)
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

int CIPhoneSocket::ConnectTo(char *ip, int port)
{
    if (m_unk_848 == 0)
    {
        sockaddr_in address;
        XP_API_MEMSET(&address, 0, sizeof(address));
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = inet_addr(ip);
        address.sin_port = SwapPort(port);

        if (!SetNonBlocking())
        {
            XP_DEBUG_OUT("CIPhoneSocket::ConnectTo() err : can not set unblock!!!\n");
            CloseSocket();
            m_unk_4 = 7;
            m_unk_848 = 3;
            return 0;
        }

        if (connect(m_socket, reinterpret_cast<sockaddr *>(&address), sizeof(address)) < 0 &&
            GetLastError() != EINPROGRESS)
        {
            XP_DEBUG_OUT("CIPhoneSocket::Connect() err = %d \n", GetLastError());
            CloseSocket();
            m_unk_4 = 7;
            m_unk_848 = 3;
            return 0;
        }

        m_unk_848 = 1;
        return 0;
    }

    if (m_unk_848 != 1)
        return 0;

    int selected = Select(XSOCKET_SELECT_FLAG_1);
    if (selected < 0)
    {
        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return 0;
    }
    if (selected == 0)
        return 0;

    int socketError;
    socklen_t errorLength = sizeof(socketError);
    if (getsockopt(m_socket, SOL_SOCKET, SO_ERROR, &socketError, &errorLength) < 0 || socketError != 0)
    {
        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return 0;
    }

    int flags = fcntl(m_socket, F_GETFL, 0);
    if (flags < 0)
    {
        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return 0;
    }
    if (fcntl(m_socket, F_SETFL, flags & ~O_NONBLOCK) < 0)
    {
        CloseSocket();
        m_unk_4 = 7;
        m_unk_848 = 3;
        return 0;
    }

    m_unk_848 = 2;
    return 1;
}

