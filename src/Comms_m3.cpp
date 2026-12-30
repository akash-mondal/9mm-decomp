#include "game/Comms.h"
#include "game/DeviceDetails.h"
#include "game/MpManager.h"
#include "game/UDPPacket.h"
#include <cstdio>
#include <cstring>

struct MacSockAddrIn
{
    unsigned char sin_len;
    unsigned char sin_family;
    unsigned short sin_port;
    unsigned int sin_addr;
    char sin_zero[8];
};

struct MacAddrInfo
{
    int ai_flags;
    int ai_family;
    int ai_socktype;
    int ai_protocol;
    unsigned int ai_addrlen;
    char *ai_canonname;
    void *ai_addr;
    MacAddrInfo *ai_next;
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
extern "C" int select(int nfds, void *readfds, void *writefds, void *exceptfds, void *timeout);
extern "C" int recvfrom(int fd, void *buf, unsigned int len, int flags, void *src_addr, unsigned int *addrlen);
extern "C" int setsockopt(int fd, int level, int optname, const void *optval, unsigned int optlen);
extern "C" int getaddrinfo(const char *node, const char *service, const MacAddrInfo *hints, MacAddrInfo **res);
extern "C" void freeaddrinfo(MacAddrInfo *res);
extern "C" int *__error();
extern int S_GetTime();

int Comms::SendDeviceDetails(int deviceId)
{
    UDPPacket *pkt = new UDPPacket(0x2d);
    pkt->addByte(1);
    pkt->addInt(m_unk_20);
    pkt->addBytes(reinterpret_cast<unsigned char *>(&m_unk_24), 7);
    pkt->addBytes(reinterpret_cast<unsigned char *>(m_unk_58), 0x14);
    pkt->packMessage();

    if (pkt->isPacketError())
        CommsLog(3, "Comms: SendDeviceDetails memory overflow\n");

    unsigned int len = static_cast<unsigned int>(reinterpret_cast<unsigned long>(pkt->getMessageLen()));
    if (PutMessageInQueue(reinterpret_cast<unsigned char *>(pkt->m_messageBody), len,
                          static_cast<unsigned char>(deviceId), false, true, false) < 0)
    {
        CommsLog(3, "Comms: SendDeviceDetails error: %d\n", *__error());
        if (m_unk_14 == 0)
            m_unk_14 = 0xc;
        m_unk_10 = 0xc;
        ++m_unk_18;
        CommsLog(3, "ERROR code: %d, m_errorNb: %d\n", 0xc, m_unk_18);
        return -2;
    }

    delete pkt;
    return 1;
}

static bool equal4(const void *a, const void *b)
{
    const unsigned char *pa = static_cast<const unsigned char *>(a);
    const unsigned char *pb = static_cast<const unsigned char *>(b);
    return pa[0] == pb[0] && pa[1] == pb[1] && pa[2] == pb[2] && pa[3] == pb[3];
}

int Comms::UpdateAcceptConnection(const sockaddr_in &addr, unsigned char *data, int len, int deviceId)
{
    if (!m_unk_3C || (static_cast<unsigned int>(deviceId) < 30 && m_unk_D4[deviceId] == 2))
        return 1;

    if (deviceId != -1)
    {
        if (!equal4(&m_unk_20, data))
            return 1;
        CommsLog(1, "Comms: allready accepted client %d ...\n", deviceId);
        if (SendDeviceDetails(deviceId) < 0)
            return -2;
        return 2;
    }

    int known = 0;
    for (int i = 0; i < 30; ++i)
    {
        if (m_unk_D4[i] != 0)
            ++known;
    }

    if (known >= 30)
    {
        CommsLog(2, "Comms: OnNewConnection - too many connections\n");
        if (m_unk_14 == 0)
            m_unk_14 = 0xf;
        m_unk_10 = 0xf;
        ++m_unk_18;
        CommsLog(3, "ERROR code: %d, m_errorNb: %d\n", 0xf, m_unk_18);
        return -1;
    }

    if (!equal4(&m_unk_20, data))
    {
        CommsLog(1, "Comms:OnNewConnection: unknown packet type %d from unknown client\n",
                 static_cast<unsigned int>(data[0xd]));
        return -1;
    }

    int nbKnown = 0;
    int nbConnected = 0;
    for (int i = 0; i < 30; ++i)
    {
        if (m_unk_D4[i] != 0)
            ++nbKnown;
        if (m_unk_D4[i] == 2)
            ++nbConnected;
    }
    CommsLog(2, "Comms: New client accepted %d, nbConnected %d, nbKnown %d\n", -1, nbConnected, nbKnown);

    DeviceDetails *dev = new DeviceDetails();
    MacSockAddrIn *devAddr = new MacSockAddrIn();
    *devAddr = *reinterpret_cast<const MacSockAddrIn *>(&addr);
    dev->m_unk_1C = reinterpret_cast<glitch::core::stringw *>(devAddr);

    for (int i = 0; i < 30; ++i)
    {
        if (m_unk_D4[i] == 0)
        {
            if (m_unk_5C[i] != 0)
                printf("assert %s failed(%d) %s\n", "m_pDevices[iDeviceID] == NULL", 0x6c0,
                       "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Network/Comms.cpp");
            m_unk_5C[i] = dev;
            m_unk_D4[i] = 1;
            if (SendDeviceDetails(i) < 0)
                return -2;
            CommsLog(1, "Comms: OnNewConnection: new client on slot %d\n", i);
            return 2;
        }
    }

    delete devAddr;
    dev->m_unk_1C = 0;
    delete dev;

    CommsLog(2, "Comms: OnNewConnection: no free device slot\n");
    if (m_unk_14 == 0)
        m_unk_14 = 0xd;
    m_unk_10 = 0xd;
    ++m_unk_18;
    CommsLog(3, "ERROR code: %d, m_errorNb: %d\n", 0xd, m_unk_18);
    return -1;
}

bool Comms::UpdateInGameCommunication()
{
    if (m_unk_8 == 2)
        return true;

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
            int devIdx = -1;
            for (int i = 0; i < 30; ++i)
            {
                if (m_unk_D4[i] != 0 && memcmp(m_unk_5C[i]->m_unk_1C, fromAddr, 16) == 0)
                {
                    devIdx = i;
                    break;
                }
            }

            if (m_unk_14 == 0)
                m_unk_14 = 0x18;
            m_unk_10 = 0x18;
            ++m_unk_18;
            CommsLog(3, "ERROR code: %d, m_errorNb: %d\n", 0x18, m_unk_18);
            CommsLog(3, "Comms: UpdateInGameCommunication recvfrom failed iResult %d err %d, client %d\n",
                     received, *__error(), devIdx);

            if (devIdx >= 0)
            {
                if (MpManager::Singleton == 0)
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                           "../../src/MultiplayerManager/MpManager.h");
                if (MpManager::Singleton->MP_GetPlayerNameForDevice(devIdx) != 0)
                {
                    if (MpManager::Singleton == 0)
                        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                               "../../src/MultiplayerManager/MpManager.h");
                    const char *name = reinterpret_cast<const char *>(MpManager::Singleton->MP_GetPlayerNameForDevice(devIdx));
                    if (MpManager::Singleton == 0)
                        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                               "../../src/MultiplayerManager/MpManager.h");
                    MpManager::Singleton->AddNewConnectionMsg(name, 2);
                }
                if (MpManager::Singleton == 0)
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                           "../../src/MultiplayerManager/MpManager.h");
                MpManager::Singleton->MP_RemovePlayer(devIdx);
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

        int acceptRes = UpdateAcceptConnection(*reinterpret_cast<const sockaddr_in *>(fromAddr),
                                               &m_unk_B34, received, devIdx);
        if (acceptRes == -2)
            return false;
        if (acceptRes == -1 || acceptRes == 2)
            continue;

        if (devIdx == -1)
        {
            if (!m_unk_3C)
            {
                CommsLog(2, "Comms: Client received message from unknown peer INGAME ->ignored\n");
                continue;
            }
        }
        else
        {
            m_unk_43B40[(0x43ca8 - 0x43b40) / 4 + devIdx] = S_GetTime();
        }

        if (OnDataRecv(&m_unk_B34, static_cast<unsigned int>(received), devIdx, 0) < 0)
        {
            CommsLog(2, "Comms: In Game Receive Queue error !\n");
            return false;
        }
    }
    return true;
}

bool Comms::ConnectToServer_LocalWiFi(int deviceId)
{
    if (m_unk_4 != 1)
    {
        CommsLog(2, "Comms: Connect to server Bad STATE\n");
        return false;
    }

    CommsLog(1, "Comms: Connect to server(index = %d) @ Wifi\n", deviceId);
    if (SendDeviceDetails(deviceId) < 0)
        return false;

    m_unk_48 = S_GetTime();
    m_unk_4C = 0xf;

    DeviceDetails *dev = new DeviceDetails();
    MacSockAddrIn *addrCopy = reinterpret_cast<MacSockAddrIn *>(new char[16]);
    dev->m_unk_1C = reinterpret_cast<glitch::core::stringw *>(addrCopy);
    const DeviceDetails *src = m_unk_5C[deviceId];
    *addrCopy = *reinterpret_cast<const MacSockAddrIn *>(src->m_unk_1C);
    dev->m_unk_14 = src->m_unk_14;
    *reinterpret_cast<unsigned short *>(&dev->m_unk_18) = *reinterpret_cast<const unsigned short *>(&src->m_unk_18);
    reinterpret_cast<unsigned char *>(&dev->m_unk_18)[2] = reinterpret_cast<const unsigned char *>(&src->m_unk_18)[2];
    dev->m_unk_0 = src->m_unk_0;
    dev->m_unk_4 = src->m_unk_4;
    dev->m_unk_8 = src->m_unk_8;
    dev->m_unk_C = src->m_unk_C;
    dev->m_unk_10 = src->m_unk_10;

    ClearDevicesList();

    for (int i = 0; i < 30; ++i)
    {
        if (m_unk_D4[i] == 0)
        {
            if (m_unk_5C[i] != 0)
                printf("assert %s failed(%d) %s\n", "m_pDevices[iDeviceID] == NULL", 0x6c0,
                       "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Network/Comms.cpp");
            m_unk_5C[i] = dev;
            m_unk_D4[i] = 1;
            break;
        }
    }

    m_unk_D4[0] = 2;
    m_unk_4 = 2;
    return true;
}

bool Comms::InitDiscover_WiFi(bool isServer)
{
    CommsLog(1, "Comms: InitDiscover_WiFi...\n");
    InitServerAdress();

    MacAddrInfo *result = 0;
    MacAddrInfo hints;
    hints.ai_flags = 1;
    hints.ai_family = 2;
    hints.ai_socktype = 2;
    hints.ai_protocol = 17;
    hints.ai_addrlen = 0;
    hints.ai_canonname = 0;
    hints.ai_addr = 0;
    hints.ai_next = 0;

    const char *portStr = isServer ? reinterpret_cast<const char *>(m_unk_30) : "7892";
    if (getaddrinfo(0, portStr, &hints, &result) != 0)
    {
        CommsLog(3, "Comms: InitDiscover_WiFi... getAddrinfo failed\n");
        if (m_unk_14 == 0)
            m_unk_14 = 6;
        m_unk_10 = 6;
        ++m_unk_18;
        CommsLog(3, "ERROR code: %d, m_errorNb: %d\n", 6, m_unk_18);
        CleanUp(false);
        return false;
    }

    m_unk_B30 = static_cast<unsigned int>(socket(result->ai_family, result->ai_socktype, result->ai_protocol));
    if (static_cast<int>(m_unk_B30) == -1)
    {
        CommsLog(3, "Comms: InitDiscover_WiFi... create socket failed\n");
        if (m_unk_14 == 0)
            m_unk_14 = 7;
        m_unk_10 = 7;
        ++m_unk_18;
        CommsLog(3, "ERROR code: %d, m_errorNb: %d\n", 7, m_unk_18);
        freeaddrinfo(result);
        CleanUp(false);
        return false;
    }

    int yes = 1;
    if (isServer)
    {
        if (bind(static_cast<int>(m_unk_B30), result->ai_addr, result->ai_addrlen) == -1)
        {
            CommsLog(3, "Comms: InitDiscover_WiFi... bind failed\n");
            if (m_unk_14 == 0)
                m_unk_14 = 9;
            m_unk_10 = 9;
            ++m_unk_18;
            CommsLog(3, "ERROR code: %d, m_errorNb: %d\n", 9, m_unk_18);
            freeaddrinfo(result);
            CleanUp(false);
            return false;
        }

        DeviceDetails *dev = new DeviceDetails();
        MacSockAddrIn *devAddr = new MacSockAddrIn();
        *devAddr = *reinterpret_cast<const MacSockAddrIn *>(result->ai_addr);
        dev->m_unk_1C = reinterpret_cast<glitch::core::stringw *>(devAddr);

        for (int i = 0; i < 30; ++i)
        {
            if (m_unk_D4[i] == 0)
            {
                if (m_unk_5C[i] != 0)
                    printf("assert %s failed(%d) %s\n", "m_pDevices[iDeviceID] == NULL", 0x6c0,
                           "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Network/Comms.cpp");
                m_unk_5C[i] = dev;
                m_unk_D4[i] = 1;
                break;
            }
        }
    }
    else if (IsLocal() && setsockopt(static_cast<int>(m_unk_B30), 0xffff, 0x20, &yes, sizeof(yes)) == -1)
    {
        CommsLog(3, "Comms: InitDiscover_WiFi... setsockopt failed\n");
        if (m_unk_14 == 0)
            m_unk_14 = 8;
        m_unk_10 = 8;
        ++m_unk_18;
        CommsLog(3, "ERROR code: %d, m_errorNb: %d\n", 8, m_unk_18);
        freeaddrinfo(result);
        CleanUp(false);
        return false;
    }

    freeaddrinfo(result);
    return true;
}
