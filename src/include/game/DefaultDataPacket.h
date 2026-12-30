#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/DataPacket.h"

// size 0x101C
struct DefaultDataPacket : DataPacket {
    virtual ~DefaultDataPacket(); // slot +0x00 0x2080d2
    virtual bool addByte(unsigned char); // slot +0x08 0x2078d6
    virtual bool getByte(unsigned char &); // slot +0x0C 0x207902
    virtual bool addInt(int); // slot +0x10 0x2079d4
    virtual bool getInt(int &); // slot +0x14 0x207a1c
    virtual bool addFloat(float); // slot +0x18 0x207a96
    virtual bool getFloat(float &); // slot +0x1C 0x207adc
    virtual bool addShort(short); // slot +0x20 0x20793a
    virtual bool getShort(short &); // slot +0x24 0x207972
    virtual bool addByteLenString(const char *, unsigned char); // slot +0x28 0x207de0
    virtual bool getByteLenString(char *&, unsigned char &); // slot +0x2C 0x207f48
    virtual bool addByteLenWideString(const wchar_t *, unsigned char); // slot +0x30 0x207d58
    virtual bool getByteLenWideString(wchar_t *&, unsigned char &); // slot +0x34 0x207e9e
    HEADER_INLINE virtual bool addQueryString(const char *, short); // slot +0x38 0x2081e8
    HEADER_INLINE virtual bool addShortLenString(const char *, short); // slot +0x3C 0x2081f0
    HEADER_INLINE virtual bool getShortLenString(char *&, short &); // slot +0x40 0x2081f8
    HEADER_INLINE virtual bool addShortLenWideString(const wchar_t *, unsigned char); // slot +0x44 0x208200
    HEADER_INLINE virtual bool getShortLenWideString(wchar_t *&, unsigned char &); // slot +0x48 0x208208
    virtual void addPacket(DataPacket *); // slot +0x54 0x207cac
    virtual void getPacket(DataPacket *&); // slot +0x58 0x20812c
    virtual void packMessage(); // slot +0x5C 0x207b5c
    virtual int getMessageLen(); // slot +0x60 0x207b42
    virtual glitch::core::stringw *getMessageBody(); // slot +0x64 0x207b50
    virtual void setMessageBody(unsigned char *, int); // slot +0x68 0x207d18
    virtual DataPacket *getNextPacket(); // slot +0x6C 0x207b62
    virtual void setNextPacket(DataPacket *); // slot +0x70 0x207b70
    virtual int getDataType(); // slot +0x74 0x207bb8
    virtual void setDataType(int); // slot +0x78 0x207bc6
    virtual int getPort(); // slot +0x7C 0x207bd8
    virtual void setPort(int); // slot +0x80 0x207be6
    virtual int getIP(); // slot +0x84 0x207bf8
    virtual void setIP(char *); // slot +0x88 0x207e60
    virtual int IsSendByTcp(); // slot +0x8C 0x207b82
    virtual bool IsSendByUdp(); // slot +0x90 0x207ba2
    virtual void Packet2String(char *, int &); // slot +0x94 0x207c52
    virtual int String2Packet(char *, int); // slot +0x98 0x207c06

    DefaultDataPacket(); // 0x207fde

    char pad_24[4064]; // +0x24
    int m_unk_1004; // +0x1004
    int m_messageLen; // +0x1008
    DataPacket *m_nextPacket; // +0x100C
    int m_dataType; // +0x1010
    int m_ip; // +0x1014
    int m_port; // +0x1018
};
SIZE_IS(DefaultDataPacket, 0x101C);
AT(DefaultDataPacket, m_unk_1004, 0x1004);
AT(DefaultDataPacket, m_dataType, 0x1010);
AT(DefaultDataPacket, m_port, 0x1018);
