#include "game/Application.h"
#include "game/Comms.h"
#include "game/DeviceDetails.h"
#include "game/GamePacket.h"
#include "game/MpManager.h"
#include "game/PacketData.h"
#include "game/UDPPacket.h"
#include "game/gxStateStack.h"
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

struct MacHostent
{
    char *h_name;
    char **h_aliases;
    int h_addrtype;
    int h_length;
    char **h_addr_list;
};

struct DarwinRuneLocale
{
    char pad_0[0x34];
    unsigned int __runetype[256];
};

extern DarwinRuneLocale *g_0051456c;
extern "C" int socket(int domain, int type, int protocol);
extern "C" int connect(int fd, const void *addr, unsigned int addrlen);
extern "C" unsigned int inet_addr(const char *cp);
extern "C" MacHostent *gethostbyname(const char *name);
extern "C" int *__error();
extern "C" int __maskrune(int c, unsigned long f);
extern int S_GetTime();

struct CommsVecPair
{
    int begin;
    int end;
    int cap;
};

static inline unsigned short bswap16(unsigned short v)
{
    return static_cast<unsigned short>((v << 8) | (v >> 8));
}

static inline int *commsIntAt(Comms *self, int offset)
{
    return reinterpret_cast<int *>(reinterpret_cast<char *>(self) + offset);
}

static inline std::vector<PacketData> *commsPacketVecAt(Comms *self, int offset)
{
    return reinterpret_cast<std::vector<PacketData> *>(reinterpret_cast<char *>(self) + offset);
}

bool Comms::SendPingPachet(unsigned char deviceId)
{
    typedef bool (*IsStateFn)(void *, int);
    void *curState = Application::GetInstance()->m_gxStateStack.CurrentState();
    if ((*reinterpret_cast<IsStateFn **>(curState))[8 / 4](curState, 7))
        return true;

    unsigned char *buf = reinterpret_cast<unsigned char *>(this) + 0x2b8;
    memset(buf, 0, 0x800);

    UDPPacket *pkt = new UDPPacket(buf, 0x16);
    pkt->addByte(0xb);
    pkt->addInt(m_unk_1C4[30]);
    pkt->addInt(m_unk_14C[deviceId]);
    pkt->packMessage();

    if (pkt->isPacketError())
        CommsLog(3, "Comms: SendPingPacket memory overflow\n");

    m_unk_1C4[deviceId] = S_GetTime();
    unsigned int len = static_cast<unsigned int>(reinterpret_cast<unsigned long>(pkt->getMessageLen()));
    if (PutMessageInQueue(reinterpret_cast<unsigned char *>(pkt->m_messageBody), len,
                          deviceId, false, false, false) < 0)
    {
        CommsLog(2, "Comms: SendPingPacket failed for %d\n", static_cast<unsigned int>(deviceId));
        delete pkt;
        return false;
    }

    delete pkt;
    return true;
}

int Comms::HandlePing(unsigned char *data, int deviceId)
{
    GamePacket *pkt = new GamePacket(data, 9);
    pkt->getByte();
    int pingId = pkt->getInt();
    int pingVal = pkt->getInt();
    if (pkt->isPacketError())
        CommsLog(3, "Comms: HandlePing memory overflow\n");
    delete pkt;

    if (m_unk_3C)
    {
        int expectedId = m_unk_1C4[30] - 1;
        if (pingId == expectedId)
        {
            int rtt = S_GetTime() - m_unk_1C4[deviceId];
            m_unk_14C[deviceId] = rtt;
            if (static_cast<unsigned int>(deviceId) < 30 && m_unk_D4[deviceId] == 2)
            {
                int *avg = commsIntAt(this, 0xab8 + deviceId * 4);
                if (*avg != 1000)
                    *avg = (*avg * 90 + rtt * 10) / 100;
            }
        }
        else
        {
            CommsLog(1, "Comms: incorrect ping ID from client %d recvId: %d, wantedId: %d\n",
                     deviceId, pingId, expectedId);
        }
    }
    else if (m_unk_D4[0] == 2)
    {
        m_unk_14C[0] = pingVal;
        if (m_unk_AB8 != 1000)
            m_unk_AB8 = (m_unk_AB8 * 90 + pingVal * 10) / 100;
        if (!AnswerPingPachet(0, pingId))
            return -1;
    }
    return 1;
}

bool Comms::ConnectToLobbyServer()
{
    char *lobbyIp = reinterpret_cast<char *>(Comms::LOBBY_IP);
    if (lobbyIp == 0)
    {
        CommsLog(2, "No lobby in direct connection !\n");
        return true;
    }

    CommsLog(1, "ConnectToLobbyServer\n");
    MacSockAddrIn addr;
    addr.sin_len = 0;
    addr.sin_family = 2;
    unsigned short lobbyPort = *reinterpret_cast<unsigned short *>(Comms::LOBBY_PORT);
    addr.sin_port = bswap16(lobbyPort);
    addr.sin_addr = 0;
    reinterpret_cast<unsigned int *>(addr.sin_zero)[0] = 0;
    reinterpret_cast<unsigned int *>(addr.sin_zero)[1] = 0;

    int ch = *lobbyIp;
    int isAlpha;
    if ((ch & ~0x7f) == 0)
        isAlpha = (g_0051456c->__runetype[ch] >> 8) & 1;
    else
        isAlpha = (__maskrune(ch, 0x100) != 0);

    if (isAlpha)
    {
        CommsLog(1, "ConnectToLobbyServer gethostbyname with %s\n", lobbyIp);
        MacHostent *he = gethostbyname(lobbyIp);
        if (!he)
        {
            CommsLog(2, "ConnectToLobbyServer gethostbyname ERROR!!!! %s\n", lobbyIp);
            return false;
        }
        memcpy(&addr.sin_addr, he->h_addr_list[0], static_cast<unsigned int>(he->h_length));
    }
    else
    {
        CommsLog(1, "ConnectToLobbyServer inet_addr with %s\n", lobbyIp);
        addr.sin_addr = inet_addr(lobbyIp);
    }

    m_unk_34 = socket(addr.sin_family, 1, 6);
    if (m_unk_34 == -1)
    {
        CommsLog(3, "StartHost Error at socket LobbySocket: %ld\n", *__error());
        CleanUp(false);
        return false;
    }

    if (connect(m_unk_34, &addr, sizeof(addr)) == -1)
    {
        CommsLog(3, "Connect Error connect LobbyServer: %d, ip %s, port %d\n",
                 *__error(), lobbyIp, *reinterpret_cast<int *>(Comms::LOBBY_PORT));
        CleanUp(false);
        return false;
    }

    return true;
}

Comms::Comms()
{
    CommsVecPair *v1 = reinterpret_cast<CommsVecPair *>(reinterpret_cast<char *>(this) + 0x43d24);
    for (int i = 0; i < 30; ++i)
    {
        v1[i].begin = 0;
        v1[i].end = 0;
        v1[i].cap = 0;
    }
    CommsVecPair *v2 = reinterpret_cast<CommsVecPair *>(reinterpret_cast<char *>(this) + 0x43e8c);
    for (int i = 0; i < 30; ++i)
    {
        v2[i].begin = 0;
        v2[i].end = 0;
        v2[i].cap = 0;
    }

    CommsLog(1, "Comms: Constructor...\n");
    m_unk_1C = 1;
    m_unk_10 = 0;
    m_unk_14 = 0;
    m_unk_18 = 0;
    m_unk_20 = 0xab27155;
    m_unk_3C = false;
    m_unk_C = 0;
    commsIntAt(this, 0x43b38)[0] = 0;
    commsIntAt(this, 0x43b34)[0] = 0;

    unsigned int *nameBuf = reinterpret_cast<unsigned int *>(new char[0x14]);
    m_unk_58 = reinterpret_cast<glitch::core::stringw *>(nameBuf);
    nameBuf[0] = 0;
    nameBuf[1] = 0;
    nameBuf[2] = 0;
    nameBuf[3] = 0;
    nameBuf[4] = 0;

    m_unk_8 = 0;
    for (int i = 0; i < 30; ++i)
    {
        m_unk_5C[i] = 0;
        m_unk_D4[i] = 0;
        m_unk_14C[i] = 0;
        m_unk_1C4[i] = 0;
        m_unk_1C4[30] = 0;
        commsIntAt(this, 0xab8 + i * 4)[0] = 1000;
    }

    commsIntAt(this, 0x43d20)[0] = 0;
    for (int i = 0; i < 30; ++i)
    {
        commsIntAt(this, 0x43bb8 + i * 4)[0] = 0;
        commsIntAt(this, 0x43c30 + i * 4)[0] = 0;
        v1[i].end = v1[i].begin;
        v2[i].end = v2[i].begin;
        commsIntAt(this, 0x43ca8 + i * 4)[0] = 0;
        commsIntAt(this, 0x43b40 + i * 4)[0] = 0;
    }

    commsIntAt(this, 0x43b3c)[0] = 0;
    for (int i = 0; i < 30; ++i)
        m_unk_240[i] = 0;

    m_unk_24 = false;
    m_unk_25 = false;
    m_unk_26 = false;
    reinterpret_cast<unsigned char *>(&m_unk_26)[1] = 0;
    m_unk_28 = 0;
    m_unk_2A = false;
    m_unk_B30 = 0xffffffffu;
    m_unk_34 = -1;
    m_unk_4 = 0;
    m_unk_2C = 0;
    m_unk_30 = 0;
    m_unk_50 = false;
    m_unk_54 = 0;
}
