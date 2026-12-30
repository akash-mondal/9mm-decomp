#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x2050
struct Connection {
    virtual ~Connection(); // slot +0x00 0x20784c
    virtual void sendData(); // slot +0x08 0x207670
    virtual int receiveDataLen(); // slot +0x0C 0x207354
    virtual void sendEstablishConnectionPackage(); // slot +0x10 0x206e94
    virtual void sendFinishConnectionPackage(); // slot +0x14 0x206e18

    Connection(char *, int); // 0x207004
    DataPacket *getNextIncomingPacket(); // 0x206c84
    bool isConnected(); // 0x206cd4
    void cleanRetryData(); // 0x206ce0
    void addIncomingPacket(DataPacket *); // 0x206d0c
    void addOutgoingPacket(DataPacket *); // 0x206d7e
    void setName(char *); // 0x206fc6
    bool connect(); // 0x207144
    void disconnect(); // 0x207234

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    char pad_C[2]; // +0xC
    bool m_isConnected; // +0xE
    unsigned char m_unk_F; // +0xF
    unsigned char m_unk_10; // +0x10
    unsigned char m_unk_11; // +0x11
    char pad_12[4094]; // +0x12
    unsigned char m_unk_1010; // +0x1010
    char pad_1011[4099]; // +0x1011
    CIPhoneSocket *m_ciPhoneSocket; // +0x2014
    DataPacket *m_unk_2018; // +0x2018
    char *m_unk_201C; // +0x201C
    int m_unk_2020; // +0x2020
    DataPacket *m_unk_2024; // +0x2024
    DataPacket *m_unk_2028; // +0x2028
    DataPacket *m_unk_202C; // +0x202C
    DataPacket *m_unk_2030; // +0x2030
    int m_unk_2034; // +0x2034
    int m_unk_2038; // +0x2038
    DataPacketLobby *m_dataPacketLobby; // +0x203C
    char *m_unk_2040; // +0x2040
    int m_unk_2044; // +0x2044
    int m_unk_2048; // +0x2048
    int m_unk_204C; // +0x204C
};
SIZE_IS(Connection, 0x2050);
AT(Connection, m_unk_4, 0x4);
AT(Connection, m_unk_2024, 0x2024);
AT(Connection, m_unk_204C, 0x204C);
