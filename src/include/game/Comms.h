#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/DeviceDetails.h"
#include "game/PacketData.h"
#include "game/PacketInfo.h"

// size 0x43FF4
struct Comms {
    virtual void UpdateDiscoverPacket(); // slot +0x00 0x3b942
    virtual int SendData(unsigned char *, unsigned int, unsigned char, bool); // slot +0x04 0x3c584

    ~Comms(); // 0x3a63a
    Comms(); // 0x3a74c
    bool IsDeviceConnected(int); // 0x38e92
    int GetDevicesNo(); // 0x38eb2
    int GetConnectedDevicesNo(); // 0x38ed0
    int GetDeviceIdxFromMenu(int); // 0x38ef6
    int exist(std::vector<PacketInfo> &, int); // 0x38f22
    int exist(std::vector<PacketData> &, int); // 0x38f5c
    int getAck(std::vector<PacketInfo> &); // 0x38fa8
    void ResetQueue(); // 0x39004
    bool IsDiscoveryCanceled(); // 0x39020
    bool IsBTDeviceConnected(); // 0x39028
    bool IsBluetoothDisconnected(); // 0x39032
    bool IsBTDeviceMismatch(); // 0x3903c
    void CleanBT(); // 0x39046
    int remove(std::vector<PacketData> &, int); // 0x3904c
    void ReadUDPHeader(unsigned char *, int, int &, unsigned int &, unsigned int &, unsigned int &); // 0x390a6
    void AddUDPHeader(unsigned char *, bool, int); // 0x390d8
    int insertSorted(std::vector<PacketInfo> &, PacketInfo); // 0x3912e
    void CommsLog(int, const char *, ...); // 0x391f8
    void StartDiscoveryBT(bool); // 0x39252
    bool SendMessageFromQueue(std::vector<PacketData> &, int); // 0x39276
    int PutMessageInQueue(unsigned char *, unsigned int, unsigned char, bool, bool, bool); // 0x393b0
    bool SendMessageAcknowledge(std::vector<PacketInfo> &, unsigned char); // 0x39754
    void UpdateReliableManagement(); // 0x39844
    void SendTimeSynctoClient(int, int); // 0x398d8
    void InitRtt(int, int); // 0x399f0
    bool AnswerPingPachet(int, int); // 0x39a32
    bool SendPingPachet(unsigned char); // 0x39b6c
    void SetLocalDeviceName(char *); // 0x39cfc
    void SendServerFull(int); // 0x39d72
    void ResetDiscover(); // 0x39e4a
    void ManageAttemptReconnect(); // 0x39e82
    bool IsConnected(); // 0x39ed2
    int *RecvData(unsigned int &, unsigned char &); // 0x39efc
    char *GetLocalDeviceName(); // 0x39f58
    int HandlePing(unsigned char *, int); // 0x3a078
    void RemoveDevice(unsigned int); // 0x3a232
    void ClearDevicesList(); // 0x3a300
    void CleanUp(bool); // 0x3a352
    bool ConnectToLobbyServer(); // 0x3a414
    int HandleLowLevelMsg(unsigned char *, int, int); // 0x3a9e2
    void CheckAndRemoveIdleDevices(); // 0x3ae32
    void UpdatePing(); // 0x3aede
    void InitCommsForBTClient(); // 0x3af80
    void StartClient_BT(); // 0x3b00c
    void InitCommsForBTServer(); // 0x3b046
    void StartServer_BT(); // 0x3b13e
    bool InitDiscoverOnlineServer(); // 0x3b178
    bool QueuePut(unsigned char *, unsigned int, unsigned char); // 0x3b39c
    bool IsLocal(); // 0x3b4a8
    bool SendDiscoverPacket_WiFi(); // 0x3b52a
    void InitServerAdress(); // 0x3b750
    int OnDataRecv(unsigned char *, unsigned int, int, const sockaddr *); // 0x3b980
    bool HandleConnectServerMessages(); // 0x3bee8
    bool UpdateDiscoverServers_WIFI(); // 0x3c22e
    int SendDeviceDetails(int); // 0x3c9cc
    int UpdateAcceptConnection(const sockaddr_in &, unsigned char *, int, int); // 0x3cb40
    bool UpdateInGameCommunication(); // 0x3ce36
    bool UpdateConnectToServer_LocalWIFI(int); // 0x3d2c6
    bool update(); // 0x3d352
    bool ConnectToServer_LocalWiFi(int); // 0x3d426
    bool InitDiscover_WiFi(bool); // 0x3d594
    bool StartClient_WiFi(bool); // 0x3d8e0
    bool StartServer_WiFi(bool); // 0x3d982

    static int LOBBY_PORT; // 0x5166a4
    static const char *LOBBY_IP; // 0x5166a0

    // these have no copy of their own in the program
    int AddDevice(DeviceDetails *);
    int FindDevice(const sockaddr_in &);
    bool IsDeviceKnown(int);
    void SetError(int);

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    union {
        DeviceDetails::SAddress m_info; // +0x24
        struct {
            unsigned char m_unk_24; // +0x24
            unsigned char m_unk_25; // +0x25
            unsigned char m_unk_26; // +0x26
            unsigned short m_unk_28; // +0x28
            unsigned char m_unk_2A; // +0x2A
        };
    };
    char *m_unk_2C; // +0x2C
    char *m_unk_30; // +0x30
    int m_unk_34; // +0x34
    int m_unk_38; // +0x38
    bool m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    int m_unk_44; // +0x44
    int m_unk_48; // +0x48
    int m_unk_4C; // +0x4C
    bool m_unk_50; // +0x50
    int m_unk_54; // +0x54
    char *m_unk_58; // +0x58
    DeviceDetails *m_unk_5C[30]; // +0x5C
    int m_unk_D4[30]; // +0xD4
    int m_unk_14C[30]; // +0x14C
    int m_unk_1C4[30]; // +0x1C4
    int m_unk_23C; // +0x23C
    int m_unk_240[30]; // +0x240
    unsigned char m_unk_2B8[2048]; // +0x2B8
    int m_unk_AB8[30]; // +0xAB8
    int m_unk_B30; // +0xB30
    unsigned char m_unk_B34[10240]; // +0xB34
    unsigned char m_unk_3334[256][1026]; // +0x3334
    unsigned char m_unk_43534[256]; // +0x43534
    int m_unk_43634[256]; // +0x43634
    char pad_43A34[256]; // +0x43A34
    unsigned int m_unk_43B34; // +0x43B34
    unsigned int m_unk_43B38; // +0x43B38
    unsigned int m_unk_43B3C; // +0x43B3C
    int m_unk_43B40[30]; // +0x43B40
    unsigned int m_unk_43BB8[30]; // +0x43BB8
    unsigned int m_unk_43C30[30]; // +0x43C30
    int m_unk_43CA8[30]; // +0x43CA8
    int m_unk_43D20; // +0x43D20
    std::vector<PacketData> m_unk_43D24[30]; // +0x43D24
    std::vector<PacketInfo> m_unk_43E8C[30]; // +0x43E8C
};
SIZE_IS(Comms, 0x43FF4);
AT(Comms, m_unk_4, 0x4);
AT(Comms, m_unk_40, 0x40);
AT(Comms, m_unk_43B40, 0x43B40);
