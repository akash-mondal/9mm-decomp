#include "game/Comms.h"
#include "glitch/ps/PSConstants.h"
// The original file was compiled with its absolute path, which only reaches the header next to it.
#define SOURCE_FILE "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Network/Comms.cpp"
#include "game/Application.h"
#include "game/CLobbySkin.h"
#include "game/DeviceDetails.h"
#include "game/GamePacket.h"
#include "game/MpManager.h"
#include "game/PacketData.h"
#include "game/PacketInfo.h"
#include "game/UDPPacket.h"
#include "game/XPlayerManager.h"
#include "game/gxGameState.h"
#include <arpa/inet.h>
#include <cctype>
#include <cerrno>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>

#define COMMS_ASSERT(condition, line)                                                             \
    if (!(condition))                                                                             \
    printf("assert %s failed(%d) %s\n", #condition, line, SOURCE_FILE)

int S_GetTime();

extern "C" {
void XP_API_ITOA(unsigned int value, char *text, int base);
int ReadUserInfoLive(char *name, int nameLength, char *password, int passwordLength);
}

static inline unsigned short NetSwap(unsigned short value)
{
    return static_cast<unsigned short>(value << 8 | value >> 8);
}

static inline void AddToSet(int fd, fd_set *set)
{
    set->fds_bits[static_cast<unsigned long>(fd) / 32] |= 1 << (static_cast<unsigned long>(fd) % 32);
}

#ifndef SO_BROADCAST
#define SO_BROADCAST 0x20
#endif
#ifndef AI_PASSIVE
#define AI_PASSIVE 1
#endif

enum
{
    COMMS_MAX_DEVICES = 30,
    COMMS_ALL_DEVICES = 0xff,
    COMMS_MAGIC = 0xab27155,
    COMMS_NAME_LENGTH = 20,
    COMMS_HEADER_SIZE = 13,
    COMMS_MESSAGE_SIZE = 0x800,
    COMMS_RECEIVE_SIZE = 0x2800,
    COMMS_QUEUE_SIZE = 256,
    COMMS_QUEUE_MESSAGE_SIZE = 0x402,
    COMMS_MAX_PENDING = 30,
    COMMS_MAX_RECEIVED = 256,
    COMMS_RTT_UNKNOWN = 1000,
    COMMS_RETRY_COUNT = 15,
    COMMS_LOST_CONNECTION = -2
};

enum CommsState
{
    COMMS_STATE_IDLE,
    COMMS_STATE_DISCOVER,
    COMMS_STATE_CONNECT,
    COMMS_STATE_IN_GAME
};

enum CommsConnection
{
    COMMS_CONNECTION_NONE,
    COMMS_CONNECTION_WIFI,
    COMMS_CONNECTION_BLUETOOTH,
    COMMS_CONNECTION_ONLINE
};

enum CommsDeviceState
{
    COMMS_DEVICE_FREE,
    COMMS_DEVICE_KNOWN,
    COMMS_DEVICE_CONNECTED,
    COMMS_DEVICE_RECONNECTING
};

enum CommsError
{
    COMMS_ERROR_DISCOVER_RECEIVE = 3,
    COMMS_ERROR_DISCOVER_HOST = 4,
    COMMS_ERROR_DISCOVER_SEND = 5,
    COMMS_ERROR_ADDRESS_INFO = 6,
    COMMS_ERROR_SOCKET = 7,
    COMMS_ERROR_SOCKET_OPTION = 8,
    COMMS_ERROR_BIND = 9,
    COMMS_ERROR_DEVICE_DETAILS = 12,
    COMMS_ERROR_NO_SLOT = 13,
    COMMS_ERROR_CONNECT_RECEIVE = 14,
    COMMS_ERROR_TOO_MANY = 15,
    COMMS_ERROR_CONNECTION_TYPE = 16,
    COMMS_ERROR_MESSAGE_TYPE = 17,
    COMMS_ERROR_MESSAGE_INCOMPLETE = 18,
    COMMS_ERROR_MESSAGE_EMPTY = 19,
    COMMS_ERROR_NO_ADDRESS = 20,
    COMMS_ERROR_SELECT = 21,
    COMMS_ERROR_NO_FREE_SOCKET = 22,
    COMMS_ERROR_SEND = 23,
    COMMS_ERROR_RECEIVE = 24,
    COMMS_ERROR_MESSAGE_TOO_LONG = 25
};

enum CommsMessage
{
    COMMS_MESSAGE_DEVICE_DETAILS = 1,
    COMMS_MESSAGE_SERVER_FULL = 2,
    COMMS_MESSAGE_TIME_SYNC = 4,
    COMMS_MESSAGE_BYE = 9,
    COMMS_MESSAGE_PING = 11,
    COMMS_MESSAGE_ACKNOWLEDGE = 13,
    COMMS_MESSAGE_COUNT = 44
};

enum GameStateKind
{
    GAME_STATE_7 = 7,
    GAME_STATE_12 = 12
};

static const int MP_MESSAGES_LENGTHS[COMMS_MESSAGE_COUNT] = {
    0, 32, 1, 602, 9, 2, 6, 2, 1, 1, 2,
    9, 26, 1, 10, 277, 183, 6, 11, 13, 26, 15,
    11, 3, 19, 9, 6, 7, 10, 6, 2, 2, 4,
    4, 12, 2, 3, 2, 3, 3, 2, 1, 5, 2
};

const char *Comms::LOBBY_IP;
int Comms::LOBBY_PORT;

FORCE_INLINE bool Comms::IsDeviceKnown(int device)
{
    if (static_cast<unsigned int>(device) < COMMS_MAX_DEVICES)
        return m_unk_D4[device] > COMMS_DEVICE_FREE;
    return false;
}

FORCE_INLINE int Comms::FindDevice(const sockaddr_in &address)
{
    for (int i = 0; i < COMMS_MAX_DEVICES; ++i) {
        if (m_unk_D4[i] && memcmp(m_unk_5C[i]->m_unk_1C, &address, sizeof(address)) == 0)
            return i;
    }
    return -1;
}

FORCE_INLINE int Comms::AddDevice(DeviceDetails *device)
{
    int id = -1;
    for (int i = 0; i < COMMS_MAX_DEVICES; ++i) {
        if (m_unk_D4[i] == COMMS_DEVICE_FREE) {
            id = i;
            break;
        }
    }
    if (id == -1)
        return -1;
    if (m_unk_5C[id] != 0)
        printf("assert %s failed(%d) %s\n", "m_pDevices[iDeviceID] == NULL", 1728, SOURCE_FILE);
    m_unk_5C[id] = device;
    m_unk_D4[id] = COMMS_DEVICE_KNOWN;
    return id;
}

FORCE_INLINE void Comms::SetError(int error)
{
    if (m_unk_14 == 0)
        m_unk_14 = error;
    m_unk_10 = error;
    ++m_unk_18;
    CommsLog(3, "ERROR code: %d, m_errorNb: %d\n", error, m_unk_18);
}

bool Comms::StartServer_WiFi(bool local)
{
    int type = local ? COMMS_CONNECTION_WIFI : COMMS_CONNECTION_ONLINE;
    if (type == COMMS_CONNECTION_WIFI) {
        CommsLog(1, "Comms: StartServer_WiFi %s\n", "local");
        m_unk_8 = COMMS_CONNECTION_WIFI;
        m_unk_20 = COMMS_MAGIC;
        m_unk_38 = MpManager::GetInstance()->m_unk_18 - 1;
        m_unk_3C = true;
        m_unk_4 = COMMS_STATE_IDLE;
        InitDiscover_WiFi(true);
        return true;
    }

    CommsLog(1, "Comms: StartServer_WiFi %s\n", "online");
    m_unk_8 = COMMS_CONNECTION_ONLINE;
    m_unk_20 = COMMS_MAGIC;
    m_unk_38 = MpManager::GetInstance()->m_unk_18;
    m_unk_3C = true;
    m_unk_4 = COMMS_STATE_IDLE;
    if (!InitDiscoverOnlineServer())
        return false;
    return true;
}

bool Comms::StartClient_WiFi(bool local)
{
    int connection;
    if (local) {
        CommsLog(1, "Comms: StartClient_WiFi %s\n", "local");
        connection = COMMS_CONNECTION_WIFI;
    } else {
        CommsLog(1, "Comms: StartClient_WiFi %s\n", "online");
        connection = COMMS_CONNECTION_ONLINE;
    }
    m_unk_8 = connection;
    m_unk_20 = COMMS_MAGIC;
    m_unk_38 = 11;
    m_unk_3C = false;
    m_unk_4 = COMMS_STATE_DISCOVER;
    InitDiscover_WiFi(false);
    m_unk_40 = S_GetTime();
    m_unk_44 = COMMS_RETRY_COUNT;
    return true;
}

bool Comms::InitDiscover_WiFi(bool server)
{
    CommsLog(1, "Comms: InitDiscover_WiFi...\n");
    InitServerAdress();

    addrinfo *info = 0;
    addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;
    hints.ai_protocol = IPPROTO_UDP;
    hints.ai_flags = AI_PASSIVE;

    int result;
    if (server)
        result = getaddrinfo(0, m_unk_30, &hints, &info);
    else
        result = getaddrinfo(0, "7892", &hints, &info);
    if (result != 0) {
        CommsLog(3, "Comms: InitDiscover_WiFi... getAddrinfo failed\n");
        SetError(COMMS_ERROR_ADDRESS_INFO);
        CleanUp(false);
        return false;
    }

    m_unk_B30 = socket(info->ai_family, info->ai_socktype, info->ai_protocol);
    if (m_unk_B30 == -1) {
        CommsLog(3, "Comms: InitDiscover_WiFi... create socket failed\n");
        SetError(COMMS_ERROR_SOCKET);
        freeaddrinfo(info);
        CleanUp(false);
        return false;
    }

    int broadcast = 1;
    bool bound = false;
    if (!server) {
        if (IsLocal() && setsockopt(m_unk_B30, SOL_SOCKET, SO_BROADCAST, &broadcast, sizeof(broadcast)) == -1) {
            CommsLog(3, "Comms: InitDiscover_WiFi... setsockopt failed\n");
            SetError(COMMS_ERROR_SOCKET_OPTION);
            freeaddrinfo(info);
            CleanUp(false);
            return false;
        }
    } else {
        bound = true;
    }
    if (bound) {
        if (bind(m_unk_B30, info->ai_addr, info->ai_addrlen) == -1) {
            CommsLog(3, "Comms: InitDiscover_WiFi... bind failed\n");
            SetError(COMMS_ERROR_BIND);
            freeaddrinfo(info);
            CleanUp(false);
            return false;
        }

        DeviceDetails *device = new DeviceDetails();
        device->m_unk_1C = new sockaddr_in(*reinterpret_cast<sockaddr_in *>(info->ai_addr));
        AddDevice(device);
    }

    freeaddrinfo(info);
    return true;
}

bool Comms::ConnectToServer_LocalWiFi(int server)
{
    if (m_unk_4 != COMMS_STATE_DISCOVER) {
        CommsLog(2, "Comms: Connect to server Bad STATE\n");
        return false;
    }

    CommsLog(1, "Comms: Connect to server(index = %d) @ Wifi\n", server);
    if (SendDeviceDetails(server) < 0)
        return false;

    m_unk_48 = S_GetTime();
    m_unk_4C = COMMS_RETRY_COUNT;

    DeviceDetails *device = new DeviceDetails();
    device->m_unk_1C = new char[sizeof(sockaddr_in)];
    memcpy(device->m_unk_1C, m_unk_5C[server]->m_unk_1C, sizeof(sockaddr_in));
    memcpy(&device->m_unk_14, &m_unk_5C[server]->m_unk_14, sizeof(device->m_unk_14));
    memcpy(device, m_unk_5C[server], COMMS_NAME_LENGTH);
    ClearDevicesList();
    AddDevice(device);
    m_unk_D4[0] = COMMS_DEVICE_CONNECTED;
    m_unk_4 = COMMS_STATE_CONNECT;
    return true;
}

bool Comms::update()
{
    switch (m_unk_4) {
    case COMMS_STATE_DISCOVER:
        if (!UpdateDiscoverServers_WIFI())
            return false;
        break;
    case COMMS_STATE_CONNECT:
        if (!UpdateConnectToServer_LocalWIFI(0))
            return false;
        break;
    case COMMS_STATE_IN_GAME:
        if ((m_unk_3C && Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_7))
            || (m_unk_3C && Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_12)))
            return false;
        if (!UpdateInGameCommunication())
            return false;
        break;
    }

    UpdateReliableManagement();
    UpdatePing();
    ManageAttemptReconnect();
    CheckAndRemoveIdleDevices();
    ++m_unk_C;
    return true;
}

bool Comms::UpdateConnectToServer_LocalWIFI(int server)
{
    if (m_unk_4C > 0 && m_unk_48 < S_GetTime()) {
        m_unk_48 = S_GetTime() + 1;
        --m_unk_4C;
        CommsLog(1, "Comms: Sending connect packet to server\n");
        if (SendDeviceDetails(server) < 0)
            return false;
        CommsLog(1, "Comms: UpdateConnectToServer sent connect packet\n");
    }
    if (!HandleConnectServerMessages())
        return false;
    return true;
}

bool Comms::UpdateInGameCommunication()
{
    if (m_unk_8 == COMMS_CONNECTION_BLUETOOTH)
        return true;

    timeval timeout = {0, 0};
    fd_set readSet;
    memset(&readSet, 0, sizeof(readSet));
    AddToSet(m_unk_B30, &readSet);

    while (select(m_unk_B30 + 1, &readSet, 0, 0, &timeout) > 0) {
        sockaddr_in address;
        socklen_t addressLength = sizeof(address);
        int received = recvfrom(m_unk_B30, m_unk_B34, COMMS_RECEIVE_SIZE, 0, reinterpret_cast<sockaddr *>(&address), &addressLength);
        if (received == -1 || addressLength != sizeof(address)) {
            int device = FindDevice(address);
            SetError(COMMS_ERROR_RECEIVE);
            CommsLog(3, "Comms: UpdateInGameCommunication recvfrom failed iResult %d err %d, client %d\n", received, errno, device);
            if (device >= 0) {
                if (MpManager::GetInstance()->MP_GetPlayerNameForDevice(device))
                    MpManager::GetInstance()->AddNewConnectionMsg(MpManager::GetInstance()->MP_GetPlayerNameForDevice(device), 2);
                MpManager::GetInstance()->MP_RemovePlayer(device);
            }
            return true;
        }

        int device = FindDevice(address);
        int accepted = UpdateAcceptConnection(address, m_unk_B34, received, device);
        if (accepted == COMMS_LOST_CONNECTION)
            return false;
        if (accepted == -1 || accepted == 2)
            continue;

        if (device == -1) {
            if (!m_unk_3C) {
                CommsLog(2, "Comms: Client received message from unknown peer INGAME ->ignored\n");
                continue;
            }
        } else {
            m_unk_43CA8[device] = S_GetTime();
        }

        if (OnDataRecv(m_unk_B34, received, device, 0) < 0) {
            CommsLog(2, "Comms: In Game Receive Queue error !\n");
            return false;
        }
    }
    return true;
}

int Comms::UpdateAcceptConnection(const sockaddr_in &address, unsigned char *data, int length, int device)
{
    if (m_unk_3C && !IsDeviceConnected(device)) {
    if (device == -1) {
        if (GetDevicesNo() >= COMMS_MAX_DEVICES) {
            CommsLog(2, "Comms: OnNewConnection - too many connections\n");
            SetError(COMMS_ERROR_TOO_MANY);
            return -1;
        }

        if (memcmp(&m_unk_20, data, sizeof(m_unk_20)) == 0) {
            CommsLog(2, "Comms: New client accepted %d, nbConnected %d, nbKnown %d\n", device, GetConnectedDevicesNo(), GetDevicesNo());
            DeviceDetails *details = new DeviceDetails();
            details->m_unk_1C = new sockaddr_in(address);
            int slot = AddDevice(details);
            if (slot == -1) {
                delete static_cast<sockaddr_in *>(details->m_unk_1C);
                details->m_unk_1C = 0;
                delete details;
                CommsLog(2, "Comms: OnNewConnection: no free device slot\n");
                SetError(COMMS_ERROR_NO_SLOT);
                return -1;
            }
            if (SendDeviceDetails(slot) < 0)
                return COMMS_LOST_CONNECTION;
            CommsLog(1, "Comms: OnNewConnection: new client on slot %d\n", slot);
            return 2;
        }

        CommsLog(1, "Comms:OnNewConnection: unknown packet type %d from unknown client\n", data[COMMS_HEADER_SIZE]);
        return -1;
    }

    if (memcmp(&m_unk_20, data, sizeof(m_unk_20)) == 0) {
        CommsLog(1, "Comms: allready accepted client %d ...\n", device);
        if (SendDeviceDetails(device) < 0)
            return COMMS_LOST_CONNECTION;
        return 2;
    }
    }
    return 1;
}

int Comms::SendDeviceDetails(int device)
{
    UDPPacket *packet = new UDPPacket(45);
    packet->addByte(COMMS_MESSAGE_DEVICE_DETAILS);
    packet->addInt(m_unk_20);
    packet->addBytes(m_info.m_bytes, sizeof(m_info));
    packet->addBytes(reinterpret_cast<unsigned char *>(m_unk_58), COMMS_NAME_LENGTH);
    packet->packMessage();
    if (packet->isPacketError())
        CommsLog(3, "Comms: SendDeviceDetails memory overflow\n");

    if (PutMessageInQueue(packet->m_messageBody, packet->getMessageLen(), device, false, true, false) < 0) {
        CommsLog(3, "Comms: SendDeviceDetails error: %d\n", errno);
        SetError(COMMS_ERROR_DEVICE_DETAILS);
        return COMMS_LOST_CONNECTION;
    }
    delete packet;
    return 1;
}

int Comms::SendData(unsigned char *data, unsigned int length, unsigned char device, bool broadcast)
{
    if (device == COMMS_ALL_DEVICES) {
        for (int i = 0; i < COMMS_MAX_DEVICES; ++i) {
            bool reachable = false;
            if (m_unk_D4[i] == COMMS_DEVICE_CONNECTED || (broadcast && m_unk_D4[i] > COMMS_DEVICE_FREE))
                reachable = true;
            if (reachable) {
                int result = SendData(data, length, i, false);
                if (result == COMMS_LOST_CONNECTION)
                    return result;
            }
        }
        return 1;
    }

    bool reachable = broadcast ? IsDeviceKnown(device) : IsDeviceConnected(device);
    if (!reachable) {
        CommsLog(2, "Comms: SendData to not connected device id: %d, broacast: %b\n", device, broadcast);
        return -1;
    }

    if (m_unk_8 == COMMS_CONNECTION_BLUETOOTH)
        return 1;

    timeval timeout = {1, 0};
    fd_set writeSet;
    memset(&writeSet, 0, sizeof(writeSet));
    AddToSet(m_unk_B30, &writeSet);

    int ready = select(m_unk_B30 + 1, 0, &writeSet, 0, &timeout);
    if (ready == -1) {
        CommsLog(3, "Comms: Senddata select failed\n");
        SetError(COMMS_ERROR_SELECT);
        CleanUp(false);
        return COMMS_LOST_CONNECTION;
    }
    if (ready == 0) {
        CommsLog(3, "Comms: Senddata no free socket found!! client: %d\n", device);
        SetError(COMMS_ERROR_NO_FREE_SOCKET);
        CleanUp(false);
        return COMMS_LOST_CONNECTION;
    }

    if (sendto(m_unk_B30, data, length, 0, static_cast<sockaddr *>(m_unk_5C[device]->m_unk_1C), sizeof(sockaddr_in)) == -1) {
        if (errno == EPIPE || errno == ECONNRESET || errno == EHOSTUNREACH
            || errno == ENETDOWN || errno == ENETUNREACH) {
            CommsLog(3, "Comms: Senddata sendto failed for client: %d\n", device);
            if (m_unk_3C) {
                SetError(COMMS_ERROR_SEND);
                CommsLog(2, "Comms: Senddata error so remove client: %d\n", device);
                MpManager::GetInstance()->MP_RemovePlayer(device);
                return -1;
            }
            SetError(COMMS_ERROR_SEND);
            MpManager::GetInstance()->MP_RemovePlayer(device);
            CleanUp(false);
            return COMMS_LOST_CONNECTION;
        }
    }
    return 1;
}

bool Comms::UpdateDiscoverServers_WIFI()
{
    if (IsLocal()) {
        if (m_unk_8 != COMMS_CONNECTION_BLUETOOTH && m_unk_44 > 0 && m_unk_40 < S_GetTime()) {
            m_unk_40 = S_GetTime() + 1;
            --m_unk_44;
            if (!SendDiscoverPacket_WiFi())
                return false;
        }
    } else {
        if (!SendDiscoverPacket_WiFi())
            return false;
    }

    timeval timeout = {0, 0};
    fd_set readSet;
    memset(&readSet, 0, sizeof(readSet));
    AddToSet(m_unk_B30, &readSet);

    while (select(m_unk_B30 + 1, &readSet, 0, 0, &timeout) > 0) {
        sockaddr_in address;
        socklen_t addressLength = sizeof(address);
        int received = recvfrom(m_unk_B30, m_unk_B34, COMMS_RECEIVE_SIZE, 0, reinterpret_cast<sockaddr *>(&address), &addressLength);
        if (received == -1 || addressLength != sizeof(address)) {
            SetError(COMMS_ERROR_DISCOVER_RECEIVE);
            CommsLog(3, "Comms: UpdateDiscoverServers recvfrom failed err: %d\n", errno);
            int device = FindDevice(address);
            if (device >= 0)
                MpManager::GetInstance()->MP_RemovePlayer(device);
            return true;
        }

        int device = FindDevice(address);
        if (OnDataRecv(m_unk_B34, received, device, reinterpret_cast<sockaddr *>(&address)) < 0) {
            CommsLog(3, "Comms: In Game Receive Queue error !\n");
            return false;
        }
    }
    return true;
}

bool Comms::HandleConnectServerMessages()
{
    timeval timeout = {0, 0};
    fd_set readSet;
    memset(&readSet, 0, sizeof(readSet));
    AddToSet(m_unk_B30, &readSet);

    while (select(m_unk_B30 + 1, &readSet, 0, 0, &timeout) > 0) {
        sockaddr_in address;
        socklen_t addressLength = sizeof(address);
        int received = recvfrom(m_unk_B30, m_unk_B34, COMMS_RECEIVE_SIZE, 0, reinterpret_cast<sockaddr *>(&address), &addressLength);
        if (received == -1 || addressLength != sizeof(address)) {
            SetError(COMMS_ERROR_CONNECT_RECEIVE);
            CommsLog(3, "Comms: HandleConnectServerMessages recvfrom failed\n");
            int device = FindDevice(address);
            if (device >= 0)
                MpManager::GetInstance()->MP_RemovePlayer(device);
            return true;
        }

        int device = FindDevice(address);
        if (device == -1) {
            CommsLog(2, "Comms: Receive data from unknown peer...\n");
            return true;
        }

        CommsLog(1, "Comms: Received connect response from server: %d\n", m_unk_B34[COMMS_HEADER_SIZE]);
        m_unk_43CA8[device] = S_GetTime();
        if (OnDataRecv(m_unk_B34, received, device, 0) < 0) {
            CommsLog(3, "Comms: Receive Queue error !\n");
            return false;
        }
    }
    return true;
}

static inline void RemoveAcknowledged(Comms *comms, int device, unsigned int last, unsigned int bits)
{
    for (int i = 0; i < 32; ++i) {
        if (bits >> i & 1)
            comms->remove(comms->m_unk_43D24[device], last - i);
    }
}

int Comms::OnDataRecv(unsigned char *data, unsigned int size, int device, const sockaddr *address)
{
    int reliable;
    unsigned int sequence;
    unsigned int acknowledged;
    unsigned int acknowledgedBits;
    ReadUDPHeader(data, 0, reliable, sequence, acknowledged, acknowledgedBits);

    if (reliable && device >= 0) {
        if (m_unk_43C30[device] < sequence)
            m_unk_43C30[device] = sequence;
        PacketInfo info;
        info.m_unk_0 = sequence;
        info.m_unk_4 = device;
        if (insertSorted(m_unk_43E8C[device], info) == -1)
            return 1;
        if (m_unk_43E8C[device].size() > COMMS_MAX_RECEIVED)
            m_unk_43E8C[device].erase(m_unk_43E8C[device].begin());
    }

    if (device >= 0) {
        RemoveAcknowledged(this, device, acknowledged, acknowledgedBits);
        m_unk_240[device] = S_GetTime();
    }

    unsigned int offset = COMMS_HEADER_SIZE;
    do {
        unsigned char *message = data + offset;
        unsigned char type = *message;
        if (type == 0 || type >= COMMS_MESSAGE_COUNT) {
            CommsLog(2, "Comms: OnDataRecv invalid message type %d\n", type);
            SetError(COMMS_ERROR_MESSAGE_TYPE);
            return -1;
        }

        unsigned int length = MP_MESSAGES_LENGTHS[type];
        if (length > size - offset) {
            CommsLog(2, "Comms: OnDataRecv incomplete message, type: %d, size %d, size left %d\n", type, length, size - offset);
            SetError(COMMS_ERROR_MESSAGE_INCOMPLETE);
            return -1;
        }
        if (length == 0) {
            CommsLog(2, "Comms: OnDataRecv null message\n");
            SetError(COMMS_ERROR_MESSAGE_EMPTY);
            return -1;
        }

        if (device == -1) {
            CommsLog(1, "Comms: received data from unknown peer\n");
            if (!address) {
                SetError(COMMS_ERROR_NO_ADDRESS);
                CommsLog(3, "Comms: OnDataRecv from new client, null adress\n");
                return -1;
            }
            if (*message == COMMS_MESSAGE_DEVICE_DETAILS) {
                if (m_unk_3C) {
                    CommsLog(2, "Comms: received device details from unknown device -> ignored\n");
                } else {
                    GamePacket *packet = new GamePacket(message, length);
                    packet->getByte();
                    int magic = packet->getInt();
                    CommsLog(1, "Comms: received data from unknown peer = MP_MESSAGE_DEVICE_DETAILS\n");
                    if (magic == m_unk_20) {
                        DeviceDetails *details = new DeviceDetails();
                        details->m_unk_1C = new char[sizeof(sockaddr_in)];
                        memcpy(details->m_unk_1C, address, sizeof(sockaddr_in));
                        packet->getBytes(details->m_unk_14.m_bytes, sizeof(details->m_unk_14));
                        packet->getBytes(reinterpret_cast<unsigned char *>(details), COMMS_NAME_LENGTH);
                        AddDevice(details);
                        CommsLog(1, "Comms: Discovered Server\n");
                    }
                    if (packet->isPacketError())
                        CommsLog(3, "Comms: deviceData memory overflow\n");
                    delete packet;
                }
            } else {
                CommsLog(2, "Comms: Received unknown message from unknown peer\n");
            }
        } else {
            int result = HandleLowLevelMsg(message, length, device);
            if (result < 0)
                return -1;
            if (result != 2 && !QueuePut(message, length, device)) {
                CommsLog(2, "Comms: OnDataRecv game queue full!\n");
                return -1;
            }
        }
        offset += length;
    } while (offset < size);
    return 1;
}

void Comms::UpdateDiscoverPacket()
{
    DeviceDetails::SAddress *info = &m_info;
    if (info)
        info->m_bytes[1] = GetConnectedDevicesNo() + IsLocal();
}

void Comms::InitServerAdress()
{
    CommsLog(1, "Comms: InitServerAdress\n");
    if (IsLocal()) {
        m_unk_30 = new char[5];
        strcpy(m_unk_30, "7893");
        return;
    }

    if (XPlayerManager::GetInstance()->m_unk_4->m_unk_222 == 0)
        return;

    m_unk_30 = new char[10];
    memset(m_unk_30, 0, 10);
    XP_API_ITOA(XPlayerManager::GetInstance()->m_unk_4->m_unk_222, m_unk_30, 10);
    short length = strlen(XPlayerManager::GetInstance()->m_unk_4->pad_1A0);
    m_unk_2C = new char[length + 1];
    strcpy(m_unk_2C, XPlayerManager::GetInstance()->m_unk_4->pad_1A0);
    CommsLog(1, "Dedicated server ip %s, port %s\n", m_unk_2C, m_unk_30);
}

bool Comms::SendDiscoverPacket_WiFi()
{
    sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = NetSwap(atoi(m_unk_30));

    if (IsLocal()) {
        address.sin_addr.s_addr = 0xffffffff;
    } else {
        const char *host = m_unk_2C;
        if (isalpha(*host)) {
            CommsLog(1, "DiscoverServers gethostbyname with %s\n", host);
            hostent *entry = gethostbyname(host);
            if (!entry) {
                SetError(COMMS_ERROR_DISCOVER_HOST);
                return false;
            }
            memcpy(&address.sin_addr, entry->h_addr_list[0], entry->h_length);
        } else {
            CommsLog(1, "DiscoverServers inet_addr with %s\n", host);
            address.sin_addr.s_addr = inet_addr(host);
        }
    }

    if (sendto(m_unk_B30, &m_unk_20, sizeof(m_unk_20), 0, reinterpret_cast<sockaddr *>(&address), sizeof(address)) == -1) {
        SetError(COMMS_ERROR_DISCOVER_SEND);
        CommsLog(3, "Comms: Broadcast sendto failed err %d\n", errno);
        return false;
    }

    CommsLog(1, "Comms: Broadcast discover packet\n");
    return true;
}

bool Comms::IsLocal()
{
    if (m_unk_8 == COMMS_CONNECTION_WIFI || m_unk_8 == COMMS_CONNECTION_BLUETOOTH)
        return true;
    if (m_unk_8 == COMMS_CONNECTION_NONE) {
        CommsLog(3, "Comms: Connection type invalid\n");
        SetError(COMMS_ERROR_CONNECTION_TYPE);
    }
    return false;
}

bool Comms::QueuePut(unsigned char *data, unsigned int length, unsigned char device)
{
    if ((m_unk_43B38 + 1) % COMMS_QUEUE_SIZE == m_unk_43B34) {
        CommsLog(2, "Comms: QueuePut QUEUE is FULL!\n");
        return false;
    }
    if (length > COMMS_QUEUE_MESSAGE_SIZE) {
        CommsLog(3, "Comms: Game message too long!\n");
        SetError(COMMS_ERROR_MESSAGE_TOO_LONG);
        length = COMMS_QUEUE_MESSAGE_SIZE;
    }
    m_unk_43534[m_unk_43B38] = device;
    memcpy(m_unk_3334[m_unk_43B38], data, length);
    m_unk_43634[m_unk_43B38] = length;
    m_unk_43B38 = (m_unk_43B38 + 1) % COMMS_QUEUE_SIZE;
    return true;
}

bool Comms::InitDiscoverOnlineServer()
{
    m_unk_B30 = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (m_unk_B30 == -1) {
        CommsLog(3, "InitDiscoverOnlineServer Error at socket(): %ld\n", errno);
        CleanUp(false);
        return false;
    }

    sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = 0;
    address.sin_port = 0;
    if (bind(m_unk_B30, reinterpret_cast<sockaddr *>(&address), sizeof(address)) == -1) {
        CommsLog(3, "InitDiscoverOnlineServer bind failed: %d\n", errno);
        CleanUp(false);
        return false;
    }

    sockaddr_in localAddress;
    memset(&localAddress, 0, sizeof(localAddress));
    socklen_t localAddressLength = sizeof(localAddress);
    if (getsockname(m_unk_B30, reinterpret_cast<sockaddr *>(&localAddress), &localAddressLength) == -1) {
        CommsLog(3, "InitDiscoverOnlineServer bind failed: %d\n", errno);
        CleanUp(false);
        return false;
    }

    unsigned short port = NetSwap(localAddress.sin_port);
    m_unk_30 = new char[256];
    sprintf(m_unk_30, "%d", port);
    CommsLog(1, "InitDiscoverOnlineServer: Socket Bind'ed %s\n", m_unk_30);

    if (!ConnectToLobbyServer()) {
        CommsLog(3, "CLinuxNetwork ERROR ! Failed to connect to lobby server\n");
        CleanUp(false);
        return false;
    }

    DeviceDetails *device = new DeviceDetails();
    device->m_unk_1C = new sockaddr_in(address);
    AddDevice(device);
    return true;
}

void Comms::StartServer_BT()
{
    CommsLog(1, "Comms: StartServer_BT...\n");
    m_unk_8 = COMMS_CONNECTION_BLUETOOTH;
    m_unk_3C = true;
    InitCommsForBTServer();
}

void Comms::InitCommsForBTServer()
{
    DeviceDetails *server = new DeviceDetails();
    server->m_unk_1C = 0;
    AddDevice(server);
    DeviceDetails *client = new DeviceDetails();
    client->m_unk_1C = 0;
    AddDevice(client);
    m_unk_D4[1] = COMMS_DEVICE_CONNECTED;
}

void Comms::StartClient_BT()
{
    CommsLog(1, "Comms: StartClient_BT...\n");
    m_unk_8 = COMMS_CONNECTION_BLUETOOTH;
    m_unk_3C = false;
    InitCommsForBTClient();
}

void Comms::InitCommsForBTClient()
{
    DeviceDetails *server = new DeviceDetails();
    server->m_unk_1C = 0;
    AddDevice(server);
    m_unk_D4[0] = COMMS_DEVICE_CONNECTED;
}

void Comms::UpdatePing()
{
    if (!m_unk_3C)
        return;
    if (S_GetTime() - m_unk_43B3C > 3000) {
        for (int i = 0; i < COMMS_MAX_DEVICES; ++i) {
            if (m_unk_D4[i] == COMMS_DEVICE_CONNECTED && SendPingPachet(i))
                MpManager::GetInstance()->MP_ServerSendPings(i);
        }
        m_unk_43B3C = S_GetTime();
        ++m_unk_23C;
    }
}

void Comms::CheckAndRemoveIdleDevices()
{
    if (m_unk_4 != COMMS_STATE_IN_GAME)
        return;
    for (int i = 0; i < COMMS_MAX_DEVICES; ++i) {
        if (m_unk_D4[i] == COMMS_DEVICE_CONNECTED && m_unk_240[i] != 0 && S_GetTime() - m_unk_240[i] > 30000) {
            CommsLog(1, "Removed idle deviceId %d\n", i);
            MpManager::GetInstance()->MP_RemovePlayer(i);
        }
    }
}

int Comms::HandleLowLevelMsg(unsigned char *data, int length, int device)
{
    unsigned char type = data[0];
    if (type == COMMS_MESSAGE_ACKNOWLEDGE)
        return 2;

    if (type == COMMS_MESSAGE_PING) {
        int result = HandlePing(data, device);
        if (result < 0)
            return result;
        return 2;
    }

    if (type == COMMS_MESSAGE_DEVICE_DETAILS) {
        if (m_unk_3C) {
            if (GetConnectedDevicesNo() == m_unk_38 && !IsDeviceConnected(device)) {
                CommsLog(1, "Comms: OnNewConnection: Server full for client %d\n", device);
                SendServerFull(device);
                return -1;
            }

            DeviceDetails *details = m_unk_5C[device];
            GamePacket *packet = new GamePacket(data, length);
            packet->getByte();
            packet->getInt();
            packet->getBytes(details->m_unk_14.m_bytes, sizeof(details->m_unk_14));
            packet->getBytes(reinterpret_cast<unsigned char *>(details), COMMS_NAME_LENGTH);
            if (packet->isPacketError())
                CommsLog(3, "Comms: deviceData memory overflow\n");
            delete packet;

            CommsLog(1, "Comms:OnNewConnection: client(%d) - %s has joined\n", device, details);
            m_unk_D4[device] = COMMS_DEVICE_CONNECTED;
            m_unk_43CA8[device] = S_GetTime();
            UpdateDiscoverPacket();
            if (m_unk_8 != COMMS_CONNECTION_BLUETOOTH && MpManager::GetInstance()->MP_GetPlayerIndexForDevice(device) == 0xff) {
                MpManager::GetInstance()->MP_ModifyPlayerDetailsWithDevice(reinterpret_cast<char *>(m_unk_5C[device]), device);
                MpManager::GetInstance()->MP_ServerSendGameInfo(device);
                MpManager::GetInstance()->MP_ServerSendPlayerInfo(device, false);
            }
        } else {
            DeviceDetails *details = m_unk_5C[device];
            GamePacket *packet = new GamePacket(data, length);
            packet->getByte();
            packet->getInt();
            packet->getBytes(details->m_unk_14.m_bytes, sizeof(details->m_unk_14));
            packet->getBytes(reinterpret_cast<unsigned char *>(details), COMMS_NAME_LENGTH);
            if (packet->isPacketError())
                CommsLog(3, "Comms: deviceData memory overflow\n");
            delete packet;

            m_unk_D4[device] = COMMS_DEVICE_CONNECTED;
            m_unk_43CA8[device] = S_GetTime();
            CommsLog(1, "Comms: Received MP_MESSAGE_DEVICE_DETAILS from added server %d\n", device);
        }
        return 2;
    }

    if (type != COMMS_MESSAGE_BYE)
        return 1;
    if (IsDeviceKnown(device) && !IsDeviceConnected(device)) {
        CommsLog(1, "Comms: Received BYE from %d\n", device);
        RemoveDevice(device);
        if (!m_unk_3C && GetDevicesNo() == 0) {
            m_unk_40 = S_GetTime();
            m_unk_44 = COMMS_RETRY_COUNT;
        }
        return 2;
    }
    return 1;
}

Comms::Comms()
{
    CommsLog(1, "Comms: Constructor...\n");
    m_unk_1C = 1;
    m_unk_10 = 0;
    m_unk_14 = 0;
    m_unk_18 = 0;
    m_unk_20 = COMMS_MAGIC;
    m_unk_3C = false;
    m_unk_C = 0;
    ResetQueue();
    m_unk_58 = new char[COMMS_NAME_LENGTH];
    memset(m_unk_58, 0, COMMS_NAME_LENGTH);
    m_unk_8 = COMMS_CONNECTION_NONE;
    for (int i = 0; i < COMMS_MAX_DEVICES; ++i) {
        m_unk_5C[i] = 0;
        m_unk_D4[i] = COMMS_DEVICE_FREE;
        m_unk_14C[i] = 0;
        m_unk_1C4[i] = 0;
        m_unk_23C = 0;
        m_unk_AB8[i] = COMMS_RTT_UNKNOWN;
    }
    m_unk_43D20 = 0;
    for (int i = 0; i < COMMS_MAX_DEVICES; ++i) {
        m_unk_43BB8[i] = 0;
        m_unk_43C30[i] = 0;
        m_unk_43D24[i].clear();
        m_unk_43E8C[i].clear();
        m_unk_43CA8[i] = 0;
        m_unk_43B40[i] = 0;
    }
    m_unk_43B3C = 0;
    for (int i = 0; i < COMMS_MAX_DEVICES; ++i)
        m_unk_240[i] = 0;
    memset(&m_info, 0, sizeof(m_info));
    m_unk_B30 = -1;
    m_unk_34 = -1;
    m_unk_4 = COMMS_STATE_IDLE;
    m_unk_2C = 0;
    m_unk_30 = 0;
    m_unk_50 = false;
    m_unk_54 = 0;
}

Comms::~Comms()
{
    CommsLog(1, "Comms: Destructor...\n");
    CleanUp(true);
    if (m_unk_58) {
        delete[] m_unk_58;
        m_unk_58 = 0;
    }
    if (m_unk_2C) {
        delete[] m_unk_2C;
        m_unk_2C = 0;
    }
    if (m_unk_30) {
        delete[] m_unk_30;
        m_unk_30 = 0;
    }
}

bool Comms::ConnectToLobbyServer()
{
    if (!LOBBY_IP) {
        CommsLog(2, "No lobby in direct connection !\n");
        return true;
    }

    CommsLog(1, "ConnectToLobbyServer\n");
    sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = NetSwap(LOBBY_PORT);
    const char *host = LOBBY_IP;
    if (isalpha(*host)) {
        CommsLog(1, "ConnectToLobbyServer gethostbyname with %s\n", host);
        hostent *entry = gethostbyname(host);
        if (!entry) {
            CommsLog(2, "ConnectToLobbyServer gethostbyname ERROR!!!! %s\n", host);
            return false;
        }
        memcpy(&address.sin_addr, entry->h_addr_list[0], entry->h_length);
    } else {
        CommsLog(1, "ConnectToLobbyServer inet_addr with %s\n", host);
        address.sin_addr.s_addr = inet_addr(host);
    }

    m_unk_34 = socket(address.sin_family, SOCK_STREAM, IPPROTO_TCP);
    if (m_unk_34 == -1) {
        CommsLog(3, "StartHost Error at socket LobbySocket: %ld\n", errno);
        CleanUp(false);
        return false;
    }
    if (connect(m_unk_34, reinterpret_cast<sockaddr *>(&address), sizeof(address)) == -1) {
        CommsLog(3, "Connect Error connect LobbyServer: %d, ip %s, port %d\n", errno, LOBBY_IP, LOBBY_PORT);
        CleanUp(false);
        return false;
    }
    return true;
}

static inline bool IsReconnectError(int error)
{
    if (error == COMMS_ERROR_NO_FREE_SOCKET)
        return true;
    return error == COMMS_ERROR_SEND;
}

void Comms::CleanUp(bool force)
{
    CommsLog(1, "Comms: Cleanup(), number of erors: %d \n", m_unk_18);
    const bool reconnect = m_unk_4 == COMMS_STATE_IN_GAME && IsReconnectError(m_unk_14) && !force;
    if (reconnect) {
        CommsLog(1, "Comms: Cleanup() skiped because we attempt reconnect\n");
        m_unk_50 = true;
        if (m_unk_54 == 0)
            m_unk_54 = S_GetTime();
        return;
    }

    if (m_unk_34 != -1) {
        close(m_unk_34);
        m_unk_34 = -1;
    }
    if (m_unk_B30 != -1) {
        close(m_unk_B30);
        m_unk_B30 = -1;
    }
    ClearDevicesList();
    m_unk_4 = COMMS_STATE_IDLE;
}

void Comms::ClearDevicesList()
{
    CommsLog(1, "Comms: ClearDevicesList()\n");
    for (int i = 0; i < COMMS_MAX_DEVICES; ++i)
        RemoveDevice(i);
}

void Comms::RemoveDevice(unsigned int device)
{
    if (m_unk_5C[device] && m_unk_5C[device]->m_unk_1C) {
        delete static_cast<sockaddr_in *>(m_unk_5C[device]->m_unk_1C);
        m_unk_5C[device]->m_unk_1C = 0;
    }
    if (m_unk_5C[device]) {
        delete m_unk_5C[device];
        m_unk_5C[device] = 0;
    }
    m_unk_43BB8[device] = 0;
    m_unk_43C30[device] = 0;
    m_unk_43D24[device].clear();
    m_unk_43E8C[device].clear();
    m_unk_43CA8[device] = 0;
    m_unk_43B40[device] = 0;
    m_unk_14C[device] = 0;
    m_unk_1C4[device] = 0;
    m_unk_240[device] = 0;
    m_unk_D4[device] = COMMS_DEVICE_FREE;
    UpdateDiscoverPacket();
}

int Comms::HandlePing(unsigned char *data, int device)
{
    GamePacket *packet = new GamePacket(data, 9);
    packet->getByte();
    int pingId = packet->getInt();
    int roundTrip = packet->getInt();
    if (packet->isPacketError())
        CommsLog(3, "Comms: pingPacket memory overflow\n");
    delete packet;

    if (m_unk_3C) {
        if (pingId == m_unk_23C - 1) {
            m_unk_14C[device] = S_GetTime() - m_unk_1C4[device];
            if (IsDeviceConnected(device) && m_unk_AB8[device] != COMMS_RTT_UNKNOWN)
                m_unk_AB8[device] = (m_unk_AB8[device] * 90 + m_unk_14C[device] * 10) / 100;
        } else {
            CommsLog(1, "Comms: incorrect ping ID from client %d recvId: %d, wantedId: %d\n", device, pingId, m_unk_23C - 1);
        }
    } else if (m_unk_D4[0] == COMMS_DEVICE_CONNECTED) {
        m_unk_14C[0] = roundTrip;
        if (m_unk_AB8[0] != COMMS_RTT_UNKNOWN)
            m_unk_AB8[0] = (m_unk_AB8[0] * 90 + roundTrip * 10) / 100;
        if (!AnswerPingPachet(0, pingId))
            return -1;
    }
    return 1;
}

char *Comms::GetLocalDeviceName()
{
    if (m_unk_58[0] == 0) {
        memset(m_unk_58, 0, COMMS_NAME_LENGTH);
        char password[20];
        ReadUserInfoLive(m_unk_58, 16, password, 16);
        XPlayerManager::GetInstance()->LoadProfile();
        strcpy(m_unk_58, XPlayerManager::GetInstance()->m_userName);
        CommsLog(1, "Comms: GetLocalDeviceName is %s\n", m_unk_58);
    }
    return m_unk_58;
}

int *Comms::RecvData(unsigned int &size, unsigned char &device)
{
    if (m_unk_43B34 == m_unk_43B38)
        return 0;
    device = m_unk_43534[m_unk_43B34];
    int index = m_unk_43B34;
    size = m_unk_43634[index];
    m_unk_43B34 = (m_unk_43B34 + 1) % COMMS_QUEUE_SIZE;
    return reinterpret_cast<int *>(m_unk_3334[index]);
}

bool Comms::IsConnected()
{
    return GetConnectedDevicesNo() > 0;
}

void Comms::ManageAttemptReconnect()
{
    for (int i = 0; i < COMMS_MAX_DEVICES; ++i) {
        if (m_unk_D4[i] == COMMS_DEVICE_RECONNECTING && S_GetTime() - m_unk_5C[i]->m_unk_20 > 59000)
            CommsLog(1, "Comms: Remove player because he did not reconnect in time\n");
    }
}

void Comms::ResetDiscover()
{
    CommsLog(1, "Comms: ResetDiscover counters\n");
    m_unk_44 = COMMS_RETRY_COUNT;
    m_unk_40 = S_GetTime();
}

void Comms::SendServerFull(int device)
{
    CommsLog(1, "Comms: send server full to client: %d\n", device);
    UDPPacket *packet = new UDPPacket(14);
    packet->addByte(COMMS_MESSAGE_SERVER_FULL);
    if (PutMessageInQueue(packet->getMessageBody(), 14, device, false, true, false) < 0)
        CommsLog(2, "Comms: SendServerFull send message failed\n");
}

void Comms::SetLocalDeviceName(char *name)
{
    memset(m_unk_58, 0, COMMS_NAME_LENGTH);
    memcpy(m_unk_58, name, COMMS_NAME_LENGTH);
    CommsLog(1, "Comms: SetLocalDeviceName %s\n", m_unk_58);
}

bool Comms::SendPingPachet(unsigned char device)
{
    if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(GAME_STATE_7))
        return true;

    memset(m_unk_2B8, 0, COMMS_MESSAGE_SIZE);
    UDPPacket *packet = new UDPPacket(m_unk_2B8, 22);
    packet->addByte(COMMS_MESSAGE_PING);
    packet->addInt(m_unk_23C);
    packet->addInt(m_unk_14C[device]);
    packet->packMessage();
    if (packet->isPacketError())
        CommsLog(3, "Comms: SendPingPachet memory overflow\n");

    m_unk_1C4[device] = S_GetTime();
    if (PutMessageInQueue(packet->m_messageBody, packet->getMessageLen(), device, false, false, false) < 0) {
        CommsLog(2, "Comms: SendPingPacket failed for %d\n", device);
        delete packet;
        return false;
    }
    delete packet;
    return true;
}

bool Comms::AnswerPingPachet(int device, int pingId)
{
    memset(m_unk_2B8, 0, COMMS_MESSAGE_SIZE);
    UDPPacket *packet = new UDPPacket(m_unk_2B8, 22);
    packet->addByte(COMMS_MESSAGE_PING);
    packet->addInt(pingId);
    packet->addInt(0);
    packet->packMessage();
    if (packet->isPacketError())
        CommsLog(3, "Comms: AnswerPingPachet memory overflow\n");

    if (PutMessageInQueue(packet->m_messageBody, packet->getMessageLen(), device, false, false, false) < 0) {
        CommsLog(2, "Comms: SendPingPacket failed for %d\n", device);
        delete packet;
        return false;
    }
    delete packet;
    return true;
}

void Comms::InitRtt(int device, int roundTrip)
{
    m_unk_AB8[device] = roundTrip;
    m_unk_23C = 0;
    CommsLog(1, "Comms: InitRtt for client %d, value %d\n", device, roundTrip);
}

void Comms::SendTimeSynctoClient(int device, int time)
{
    UDPPacket *packet = new UDPPacket(22);
    packet->addByte(COMMS_MESSAGE_TIME_SYNC);
    packet->addInt(m_unk_AB8[device]);
    packet->addInt(time);
    packet->packMessage();
    if (packet->isPacketError())
        CommsLog(3, "Comms: SendTimeSynctoClient memory overflow\n");

    if (PutMessageInQueue(packet->m_messageBody, packet->getMessageLen(), device, true, false, false) < 0)
        CommsLog(3, "Comms: SendTimeSynctoClient error: %d\n", errno);
    delete packet;
}

void Comms::UpdateReliableManagement()
{
    for (int i = 0; i < COMMS_MAX_DEVICES; ++i) {
        if (m_unk_D4[i] == COMMS_DEVICE_CONNECTED && SendMessageFromQueue(m_unk_43D24[i], i)) {
            if (S_GetTime() - m_unk_43B40[i] > (m_unk_4 == COMMS_STATE_IN_GAME ? 132 : 990) && SendMessageAcknowledge(m_unk_43E8C[i], i))
                m_unk_43B40[i] = S_GetTime();
        }
    }
}

bool Comms::SendMessageAcknowledge(std::vector<PacketInfo> &packets, unsigned char device)
{
    if (packets.size() == 0)
        return true;

    UDPPacket *packet = new UDPPacket(14);
    packet->addByte(COMMS_MESSAGE_ACKNOWLEDGE);
    packet->packMessage();
    if (PutMessageInQueue(packet->m_messageBody, packet->getMessageLen(), device, false, false, false) < 0) {
        CommsLog(2, "Comms SendMessageAcknowledge failed for %d\n", device);
        delete packet;
        return false;
    }
    delete packet;
    return true;
}

int Comms::PutMessageInQueue(unsigned char *data, unsigned int length, unsigned char device, bool reliable, bool broadcast, bool addHeader)
{
    if (device == COMMS_ALL_DEVICES) {
        for (unsigned char i = 0; i < COMMS_MAX_DEVICES; ++i) {
            bool reachable = false;
            if (m_unk_D4[i] == COMMS_DEVICE_CONNECTED || (broadcast && m_unk_D4[i] > COMMS_DEVICE_FREE && (!m_unk_3C || i != 0)))
                reachable = true;
            if (reachable) {
                if (PutMessageInQueue(data, length, i, reliable, broadcast, addHeader) == COMMS_LOST_CONNECTION)
                    return COMMS_LOST_CONNECTION;
            }
        }
        return 1;
    }

    bool reachable = broadcast ? IsDeviceKnown(device) : IsDeviceConnected(device);
    if (!reachable) {
        CommsLog(2, "Comms: PutMessageInQueue to not connected device id: %d, broacast: %b\n", device, broadcast);
        return -1;
    }

    unsigned char *message;
    int messageLength;
    if (addHeader) {
        COMMS_ASSERT(0, 2271);
        message = new unsigned char[COMMS_MESSAGE_SIZE];
        AddUDPHeader(message, reliable, device);
        memcpy(message + COMMS_HEADER_SIZE, data, length);
        messageLength = length + COMMS_HEADER_SIZE;
    } else {
        AddUDPHeader(data, reliable, device);
        messageLength = length;
        message = data;
    }

    if (reliable) {
        PacketData packet;
        packet.m_unk_0 = m_unk_43BB8[device];
        packet.m_unk_4 = S_GetTime();
        packet.m_unk_8 = messageLength;
        packet.m_unk_C = device;
        memcpy(packet.m_unk_10, message, messageLength);
        if (m_unk_43D24[device].size() != 0 && m_unk_43BB8[device] - m_unk_43D24[device][0].m_unk_0 > COMMS_MAX_PENDING) {
            CommsLog(1, "Comms: PutMessageInQueue send failed because we have too may messages not acked\n");
            packet.m_unk_810 = false;
        } else {
            m_unk_43B40[device] = S_GetTime();
            int result = SendData(message, messageLength, device, broadcast);
            if (result < 0) {
                const int error = result;
                return error;
            }
            packet.m_unk_810 = true;
        }
        m_unk_43D24[device].push_back(packet);
        ++m_unk_43BB8[device];
    } else {
        m_unk_43B40[device] = S_GetTime();
        int result = SendData(message, messageLength, device, broadcast);
        if (result < 0)
            return result;
    }
    return 1;
}

bool Comms::SendMessageFromQueue(std::vector<PacketData> &queue, int device)
{
    if (queue.size() == 0)
        return true;
    for (int i = 0; i < static_cast<int>(queue.size()); ++i) {
        PacketData *packet;
        if (!queue[i].m_unk_810) {
            if (queue[i].m_unk_0 - queue[0].m_unk_0 > COMMS_MAX_PENDING)
                continue;
            CommsLog(1, "Comms: send queued message to %d\n", device);
            queue[i].m_unk_810 = true;
            packet = &queue[i];
        } else {
            unsigned int time = S_GetTime();
            packet = &queue[i];
            if (time - packet->m_unk_4 <= m_unk_AB8[device] + 132)
                continue;
        }

        packet->m_unk_4 = S_GetTime();
        if (SendData(queue[i].m_unk_10, queue[i].m_unk_8, queue[i].m_unk_C, false) < 0) {
            CommsLog(2, "Comms: SendData from queue failed for %d\n", device);
            return false;
        }
    }
    return true;
}

void Comms::StartDiscoveryBT(bool)
{
    CommsLog(1, "Comms: StartDiscoveryBT...\n");
}

void Comms::CommsLog(int level, const char *format, ...)
{
    char text[1024];
    if (level >= m_unk_1C) {
        va_list arguments;
        va_start(arguments, format);
        vsprintf(text, format, arguments);
        va_end(arguments);
    }
}

int Comms::insertSorted(std::vector<PacketInfo> &packets, PacketInfo info)
{
    int result = -1;
    if (exist(packets, info.m_unk_0) == -1) {
        result = packets.size();
        if (result == 0 || packets[result - 1].m_unk_0 < info.m_unk_0) {
            packets.push_back(info);
        } else if (info.m_unk_0 < packets[0].m_unk_0) {
            packets.insert(packets.begin(), info);
            result = 0;
        } else {
            unsigned int index = 1;
            std::vector<PacketInfo>::iterator it = packets.begin();
            for (; it < packets.end(); ++it) {
                if (packets[index - 1].m_unk_0 < info.m_unk_0) {
                    result = index;
                    if (info.m_unk_0 < packets[index].m_unk_0) {
                        packets.insert(++it, info);
                        return result;
                    }
                }
                ++index;
            }
            return -1;
        }
    }
    return result;
}

void Comms::AddUDPHeader(unsigned char *data, bool reliable, int device)
{
    data[0] = reliable;
    memcpy(data + 1, &m_unk_43BB8[device], 4);
    memcpy(data + 5, &m_unk_43C30[device], 4);
    int acknowledged = getAck(m_unk_43E8C[device]);
    memcpy(data + 9, &acknowledged, 4);
}

void Comms::ReadUDPHeader(unsigned char *data, int offset, int &reliable, unsigned int &sequence, unsigned int &acknowledged, unsigned int &acknowledgedBits)
{
    reliable = data[offset];
    memcpy(&sequence, data + (offset + 1), 4);
    memcpy(&acknowledged, data + (offset + 5), 4);
    memcpy(&acknowledgedBits, data + (offset + 9), 4);
}

int Comms::remove(std::vector<PacketData> &packets, int id)
{
    int index = exist(packets, id);
    if (index != -1) {
        int i = 0;
        for (std::vector<PacketData>::iterator it = packets.begin(); it < packets.end(); ++it) {
            if (i == index) {
                packets.erase(it);
                break;
            }
            ++i;
        }
    }
    return index;
}

void Comms::CleanBT()
{
}

bool Comms::IsBTDeviceMismatch()
{
    return true;
}

bool Comms::IsBluetoothDisconnected()
{
    return true;
}

bool Comms::IsBTDeviceConnected()
{
    return true;
}

bool Comms::IsDiscoveryCanceled()
{
    return false;
}

void Comms::ResetQueue()
{
    m_unk_43B38 = 0;
    m_unk_43B34 = 0;
}

int Comms::getAck(std::vector<PacketInfo> &packets)
{
    int count = packets.size();
    int i = 0;
    int bits = 0;
    for (; i < 32 && count - i > 0; ++i) {
        int distance = packets[count - 1].m_unk_0 - packets[count - i - 1].m_unk_0;
        if (distance < 32)
            bits |= 1 << distance;
    }
    return bits;
}

int Comms::exist(std::vector<PacketData> &packets, int id)
{
    unsigned int count = packets.size();
    if (count != 0 && packets[count - 1].m_unk_0 >= id) {
        for (unsigned int i = 0; i < packets.size(); ++i) {
            if (packets[i].m_unk_0 == id)
                return i;
        }
    }
    return -1;
}

int Comms::exist(std::vector<PacketInfo> &packets, int id)
{
    unsigned int count = packets.size();
    if (count != 0 && packets[count - 1].m_unk_0 >= id) {
        unsigned int i = 0;
        do {
            if (packets[i].m_unk_0 == id)
                return i;
        } while (++i != count);
    }
    return -1;
}

int Comms::GetDeviceIdxFromMenu(int position)
{
    int known = 0;
    for (int i = 0; i < COMMS_MAX_DEVICES; ++i) {
        if (m_unk_D4[i] != COMMS_DEVICE_FREE) {
            if (known == position)
                return i;
            ++known;
        }
    }
    return -1;
}

int Comms::GetConnectedDevicesNo()
{
    int count = 0;
    for (int i = 0; i < COMMS_MAX_DEVICES; ++i) {
        if (m_unk_D4[i] == COMMS_DEVICE_CONNECTED)
            ++count;
    }
    return count;
}

int Comms::GetDevicesNo()
{
    int count = 0;
    for (int i = 0; i < COMMS_MAX_DEVICES; ++i) {
        if (m_unk_D4[i] != COMMS_DEVICE_FREE)
            ++count;
    }
    return count;
}

bool Comms::IsDeviceConnected(int device)
{
    if (static_cast<unsigned int>(device) < COMMS_MAX_DEVICES)
        return m_unk_D4[device] == COMMS_DEVICE_CONNECTED;
    return false;
}
