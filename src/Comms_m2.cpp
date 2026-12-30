#include "game/Comms.h"
#include "game/CLobbySkin.h"
#include "game/DeviceDetails.h"
#include "game/MpManager.h"
#include "game/XPlayerManager.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

struct MacSockAddrIn
{
    unsigned char sin_len;
    unsigned char sin_family;
    unsigned short sin_port;
    unsigned int sin_addr;
    unsigned int sin_zero[2];
};

struct MacHostent
{
    char *h_name;
    char **h_aliases;
    int h_addrtype;
    int h_length;
    char **h_addr_list;
};

struct MacTimeval
{
    int tv_sec;
    int tv_usec;
};

struct MacFdSet
{
    unsigned int bits[32];
};

extern "C" int socket(int domain, int type, int protocol);
extern "C" int bind(int fd, const void *addr, unsigned int addrlen);
extern "C" int getsockname(int fd, void *addr, unsigned int *addrlen);
extern "C" int select(int nfds, void *readfds, void *writefds, void *exceptfds, void *timeout);
extern "C" int recvfrom(int fd, void *buf, unsigned int len, int flags, void *src_addr, unsigned int *addrlen);
extern "C" int sendto(int fd, const void *buf, unsigned int len, int flags, const void *dest_addr, unsigned int addrlen);
extern "C" unsigned int inet_addr(const char *cp);
extern "C" MacHostent *gethostbyname(const char *name);
extern "C" int *__error();
extern "C" int __maskrune(int c, unsigned long f);
extern "C" void XP_API_ITOA(unsigned int value, char *buf, int base);
extern int S_GetTime();

struct DarwinRuneLocale
{
    char pad_0[0x34];
    unsigned int __runetype[256];
};
extern DarwinRuneLocale *g_0051456c;

struct XPlayerData;
static inline unsigned short bswap16(unsigned short v)
{
    return static_cast<unsigned short>((v << 8) | (v >> 8));
}

bool Comms::SendDiscoverPacket_WiFi()
{
    MacSockAddrIn addr;
    addr.sin_len = 0;
    addr.sin_family = 2;
    addr.sin_port = bswap16(static_cast<unsigned short>(atoi(reinterpret_cast<const char *>(m_unk_30))));
    addr.sin_addr = 0;
    reinterpret_cast<unsigned int *>(addr.sin_zero)[0] = 0;
    reinterpret_cast<unsigned int *>(addr.sin_zero)[1] = 0;

    if (IsLocal())
    {
        addr.sin_addr = 0xffffffffu;
    }
    else
    {
        const char *host = reinterpret_cast<const char *>(m_unk_2C);
        int ch = *host;
        int isAlpha;
        if ((ch & ~0x7f) == 0)
            isAlpha = (g_0051456c->__runetype[ch] >> 8) & 1;
        else
            isAlpha = (__maskrune(ch, 0x100) != 0);

        if (isAlpha)
        {
            CommsLog(1, "DiscoverServers gethostbyname with %s\n", host);
            MacHostent *he = gethostbyname(host);
            if (!he)
            {
                if (m_unk_14 == 0)
                    m_unk_14 = 4;
                m_unk_10 = 4;
                ++m_unk_18;
                CommsLog(3, "ERROR code: %d, m_errorNb: %d\n", 4, m_unk_18);
                return false;
            }
            memcpy(&addr.sin_addr, he->h_addr_list[0], static_cast<unsigned int>(he->h_length));
        }
        else
        {
            CommsLog(1, "DiscoverServers inet_addr with %s\n", host);
            addr.sin_addr = inet_addr(host);
        }
    }

    if (sendto(static_cast<int>(m_unk_B30), &m_unk_20, 4, 0, &addr, sizeof(addr)) == -1)
    {
        if (m_unk_14 == 0)
            m_unk_14 = 5;
        m_unk_10 = 5;
        ++m_unk_18;
        CommsLog(3, "ERROR code: %d, m_errorNb: %d\n", 5, m_unk_18);
        CommsLog(3, "Comms: Broadcast sendto failed err %d\n", *__error());
        return false;
    }

    CommsLog(1, "Comms: Broadcast discover packet\n");
    return true;
}

bool Comms::HandleConnectServerMessages()
{
    MacTimeval tv = {0, 0};
    MacFdSet readfds;
    memset(&readfds, 0, sizeof(readfds));
    readfds.bits[m_unk_B30 >> 5] |= 1u << (m_unk_B30 & 31);

    while (select(static_cast<int>(m_unk_B30) + 1, &readfds, 0, 0, &tv) > 0)
    {
        unsigned int fromLen = 16;
        char fromAddr[16];
        int received = recvfrom(static_cast<int>(m_unk_B30), &m_unk_B34, 0x2800, 0, fromAddr, &fromLen);
        if (received == -1 || fromLen != 16)
        {
            if (m_unk_14 == 0)
                m_unk_14 = 0xe;
            m_unk_10 = 0xe;
            ++m_unk_18;
            CommsLog(3, "ERROR code: %d, m_errorNb: %d\n", 0xe, m_unk_18);
            CommsLog(3, "Comms: HandleConnectServerMessages recvfrom failed\n");

            for (int i = 0; i < 30; ++i)
            {
                if (m_unk_D4[i] != 0 && memcmp(m_unk_5C[i]->m_unk_1C, fromAddr, 16) == 0)
                {
                    if (MpManager::Singleton == 0)
                        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                               "../../src/MultiplayerManager/MpManager.h");
                    MpManager::Singleton->MP_RemovePlayer(i);
                    break;
                }
            }
            return true;
        }

        int devIdx = -1;
        for (int i = 0; i < 30; ++i)
        {
            if (m_unk_D4[i] != 0 && memcmp(m_unk_5C[i]->m_unk_1C, fromAddr, 16) == 0)
            {
                devIdx = i;
                break;
            }
        }
        if (devIdx == -1)
        {
            CommsLog(2, "Comms: Receive data from unknown peer...\n");
            return true;
        }

        CommsLog(1, "Comms: Received connect response from server: %d\n", static_cast<unsigned int>(m_unk_B41));
        m_unk_43B40[(0x43ca8 - 0x43b40) / 4 + devIdx] = S_GetTime();
        if (OnDataRecv(&m_unk_B34, static_cast<unsigned int>(received), devIdx, 0) < 0)
        {
            CommsLog(3, "Comms: Receive Queue error !\n");
            return false;
        }
    }
    return true;
}

bool Comms::UpdateDiscoverServers_WIFI()
{
    bool shouldSend = false;
    if (!IsLocal())
    {
        shouldSend = true;
    }
    else if (m_unk_8 != 2 && m_unk_44 > 0 && m_unk_40 < S_GetTime())
    {
        m_unk_40 = S_GetTime() + 1;
        --m_unk_44;
        shouldSend = true;
    }

    if (shouldSend && !SendDiscoverPacket_WiFi())
        return 0;

    MacTimeval tv = {0, 0};
    MacFdSet readfds;
    memset(&readfds, 0, sizeof(readfds));
    readfds.bits[m_unk_B30 >> 5] |= 1u << (m_unk_B30 & 31);

    while (select(static_cast<int>(m_unk_B30) + 1, &readfds, 0, 0, &tv) > 0)
    {
        unsigned int fromLen = 16;
        char fromAddr[16];
        int received = recvfrom(static_cast<int>(m_unk_B30), &m_unk_B34, 0x2800, 0, fromAddr, &fromLen);
        if (received == -1 || fromLen != 16)
        {
            if (m_unk_14 == 0)
                m_unk_14 = 3;
            m_unk_10 = 3;
            ++m_unk_18;
            CommsLog(3, "ERROR code: %d, m_errorNb: %d\n", 3, m_unk_18);
            CommsLog(3, "Comms: UpdateDiscoverServers recvfrom failed err: %d\n", *__error());

            for (int i = 0; i < 30; ++i)
            {
                if (m_unk_D4[i] != 0 && memcmp(m_unk_5C[i]->m_unk_1C, fromAddr, 16) == 0)
                {
                    if (MpManager::Singleton == 0)
                        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                               "../../src/MultiplayerManager/MpManager.h");
                    MpManager::Singleton->MP_RemovePlayer(i);
                    break;
                }
            }
            return 1;
        }

        int devIdx = -1;
        for (int i = 0; i < 30; ++i)
        {
            if (m_unk_D4[i] != 0 && memcmp(m_unk_5C[i]->m_unk_1C, fromAddr, 16) == 0)
            {
                devIdx = i;
                break;
            }
        }
        if (OnDataRecv(&m_unk_B34, static_cast<unsigned int>(received), devIdx, reinterpret_cast<const sockaddr *>(fromAddr)) < 0)
        {
            CommsLog(3, "Comms: In Game Receive Queue error !\n");
            return 0;
        }
    }
    return 1;
}

enum SendErrorCode
{
    SEND_ERROR_SELECT = 0x15,
    SEND_ERROR_NO_SOCKET = 0x16,
    SEND_ERROR_SEND = 0x17
};

bool Comms::InitDiscoverOnlineServer()
{
    m_unk_B30 = socket(2, 2, 0x11);
    if (m_unk_B30 == static_cast<unsigned int>(-1))
    {
        CommsLog(3, "InitDiscoverOnlineServer Error at socket(): %ld\n", *__error());
        CleanUp(false);
        return false;
    }

    MacSockAddrIn bindAddr;
    *reinterpret_cast<unsigned int *>(&bindAddr.sin_len) = 0;
    bindAddr.sin_zero[0] = 0;
    bindAddr.sin_zero[1] = 0;
    bindAddr.sin_family = 2;
    bindAddr.sin_addr = 0;
    bindAddr.sin_port = 0;
    if (bind(static_cast<int>(m_unk_B30), &bindAddr, sizeof(bindAddr)) == -1)
    {
        CommsLog(3, "InitDiscoverOnlineServer bind failed: %d\n", *__error());
        CleanUp(false);
        return false;
    }

    MacSockAddrIn boundAddr;
    *reinterpret_cast<unsigned int *>(&boundAddr.sin_len) = 0;
    *reinterpret_cast<unsigned int *>(&boundAddr.sin_addr) = 0;
    boundAddr.sin_zero[0] = 0;
    boundAddr.sin_zero[1] = 0;
    unsigned int boundAddrLen = 0x10;
    if (getsockname(static_cast<int>(m_unk_B30), &boundAddr, &boundAddrLen) == -1)
    {
        CommsLog(3, "InitDiscoverOnlineServer bind failed: %d\n", *__error());
        CleanUp(false);
        return false;
    }

    unsigned short port = bswap16(boundAddr.sin_port);
    m_unk_30 = new char[0x100];
    sprintf(m_unk_30, "%d", static_cast<unsigned int>(port));
    CommsLog(1, "InitDiscoverOnlineServer: Socket Bind'ed %s\n", m_unk_30);

    if (!ConnectToLobbyServer())
    {
        CommsLog(3, "CLinuxNetwork ERROR ! Failed to connect to lobby server\n");
        CleanUp(false);
        return false;
    }

    DeviceDetails *device = new DeviceDetails();
    MacSockAddrIn *deviceAddr = new MacSockAddrIn;
    *deviceAddr = bindAddr;
    device->m_unk_1C = deviceAddr;

    int i = 0;
    while (i < 30)
    {
        if (m_unk_D4[i] == 0)
            break;
        ++i;
    }
    if (i < 30)
    {
        if (m_unk_5C[i] != 0)
            printf("assert %s failed(%d) %s\n", "m_pDevices[iDeviceID] == NULL", 0x6c0,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Network/Comms.cpp");
        m_unk_5C[i] = device;
        m_unk_D4[i] = 1;
    }

    return true;
}

void Comms::InitServerAdress()
{
    CommsLog(1, "Comms: InitServerAdress\n");
    if (IsLocal())
    {
        m_unk_30 = new char[5];
        strcpy(m_unk_30, "7893");
        return;
    }

    if (XPlayerManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
               "../../src/IO/Network/XPlayerManager/XPlayerManager.h");

    if (XPlayerManager::Singleton->m_unk_4->m_unk_222 == 0)
        return;

    m_unk_30 = new char[10]();

    if (XPlayerManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
               "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    XP_API_ITOA(static_cast<unsigned int>(XPlayerManager::Singleton->m_unk_4->m_unk_222), m_unk_30, 10);

    if (XPlayerManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
               "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    const char *serverAddress = XPlayerManager::Singleton->m_unk_4->pad_1A0;
    unsigned int addressLength = 0;
    for (const char *p = serverAddress; *p != 0; ++p)
        ++addressLength;
    m_unk_2C = new char[addressLength + 1];

    if (XPlayerManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
               "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    strcpy(m_unk_2C, XPlayerManager::Singleton->m_unk_4->pad_1A0);

    CommsLog(1, "Dedicated server ip %s, port %s\n", m_unk_2C, m_unk_30);
}

int Comms::SendData(unsigned char *data, unsigned int length, unsigned char deviceId, bool broadcast)
{
    volatile unsigned char *broadcastByte = reinterpret_cast<volatile unsigned char *>(&broadcast);
    bool broadcastSet = *broadcastByte != 0;

    if (deviceId == 0xff)
    {
        for (int i = 0; i < 30; ++i)
        {
            int state = m_unk_D4[i];
            if (state == 2 || (broadcastSet && state > 0))
            {
                if (this->SendData(data, length, static_cast<unsigned char>(i), false) == -2)
                    return -2;
            }
        }
        return 1;
    }

    bool connected = false;
    if (deviceId <= 29)
    {
        if (broadcastSet)
            connected = m_unk_D4[deviceId] > 0;
        else
            connected = m_unk_D4[deviceId] == 2;
    }

    if (!connected)
    {
        CommsLog(2, "Comms: SendData to not connected device id: %d, broacast: %b\n",
                 static_cast<unsigned int>(deviceId), static_cast<unsigned int>(broadcastSet));
        return -1;
    }

    if (m_unk_8 == 2)
        return 1;

    MacTimeval timeout = {1, 0};
    MacFdSet writeFds;
    memset(&writeFds, 0, 0x80);
    writeFds.bits[m_unk_B30 >> 5] |= 1u << (m_unk_B30 & 0x1f);

    int ready = select(static_cast<int>(m_unk_B30) + 1, 0, &writeFds, 0, &timeout);
    if (ready == -1)
    {
        CommsLog(3, "Comms: Senddata select failed\n");
        if (m_unk_14 == 0)
            m_unk_14 = SEND_ERROR_SELECT;
        m_unk_10 = SEND_ERROR_SELECT;
        ++m_unk_18;
        CommsLog(3, "ERROR code: %d, m_errorNb: %d\n", SEND_ERROR_SELECT, m_unk_18);
        CleanUp(false);
        return -2;
    }

    if (ready == 0)
    {
        CommsLog(3, "Comms: Senddata no free socket found!! client: %d\n",
                 static_cast<unsigned int>(deviceId));
        if (m_unk_14 == 0)
            m_unk_14 = SEND_ERROR_NO_SOCKET;
        m_unk_10 = SEND_ERROR_NO_SOCKET;
        ++m_unk_18;
        CommsLog(3, "ERROR code: %d, m_errorNb: %d\n", SEND_ERROR_NO_SOCKET, m_unk_18);
        CleanUp(false);
        return -2;
    }

    if (sendto(static_cast<int>(m_unk_B30), data, length, 0, m_unk_5C[deviceId]->m_unk_1C, 0x10) != -1)
        return 1;

    if (*__error() != 0x20 && *__error() != 0x36 && *__error() != 0x41 &&
        *__error() != 0x32 && *__error() != 0x33)
        return 1;

    CommsLog(3, "Comms: Senddata sendto failed for client: %d\n", static_cast<unsigned int>(deviceId));
    if (m_unk_3C)
    {
        if (m_unk_14 == 0)
            m_unk_14 = SEND_ERROR_SEND;
        m_unk_10 = SEND_ERROR_SEND;
        ++m_unk_18;
        CommsLog(3, "ERROR code: %d, m_errorNb: %d\n", SEND_ERROR_SEND, m_unk_18);
        CommsLog(2, "Comms: Senddata error so remove client: %d\n", static_cast<unsigned int>(deviceId));
        if (MpManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                   "../../src/MultiplayerManager/MpManager.h");
        MpManager::Singleton->MP_RemovePlayer(deviceId);
        return -1;
    }

    if (m_unk_14 == 0)
        m_unk_14 = SEND_ERROR_SEND;
    m_unk_10 = SEND_ERROR_SEND;
    ++m_unk_18;
    CommsLog(3, "ERROR code: %d, m_errorNb: %d\n", SEND_ERROR_SEND, m_unk_18);
    if (MpManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    MpManager::Singleton->MP_RemovePlayer(deviceId);
    CleanUp(false);
    return -2;
}
