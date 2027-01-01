#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/DataPacket.h"

// size 0x24
struct DataPacketLobby : DataPacket {
    virtual ~DataPacketLobby(); // slot +0x00 0x216176
    virtual bool addByte(unsigned char); // slot +0x08 0x215d74
    virtual bool getByte(unsigned char &); // slot +0x0C 0x2157b2
    virtual bool addInt(int); // slot +0x10 0x216038
    virtual bool getInt(int &); // slot +0x14 0x21583c
    virtual bool addFloat(float); // slot +0x18 0x215fd4
    virtual bool getFloat(float &); // slot +0x1C 0x2158ac
    virtual bool addShort(short); // slot +0x20 0x2160b0
    virtual bool getShort(short &); // slot +0x24 0x2157e2
    HEADER_INLINE virtual bool addByteLenString(const char *, unsigned char) HEADER_BODY({ return false; }) // slot +0x28 0x21626a
    HEADER_INLINE virtual bool getByteLenString(char *&, unsigned char &) HEADER_BODY({ return false; }) // slot +0x2C 0x216272
    HEADER_INLINE virtual bool addByteLenWideString(const wchar_t *, unsigned char) HEADER_BODY({ return false; }) // slot +0x30 0x21627a
    HEADER_INLINE virtual bool getByteLenWideString(wchar_t *&, unsigned char &) HEADER_BODY({ return false; }) // slot +0x34 0x216282
    virtual bool addQueryString(const char *, short); // slot +0x38 0x215ee8
    virtual bool addShortLenString(const char *, short); // slot +0x3C 0x215e64
    virtual bool getShortLenString(char *&, short &); // slot +0x40 0x215afc
    HEADER_INLINE virtual bool addShortLenWideString(const wchar_t *, unsigned char) HEADER_BODY({ return false; }) // slot +0x44 0x21628a
    HEADER_INLINE virtual bool getShortLenWideString(wchar_t *&, unsigned char &) HEADER_BODY({ return false; }) // slot +0x48 0x216292
    virtual bool addBlob(char *, short); // slot +0x4C 0x215f50
    virtual bool getBlob(char *&, short &); // slot +0x50 0x215bba
    virtual void addPacket(DataPacket *); // slot +0x54 0x215dbc
    virtual void getPacket(DataPacket *&); // slot +0x58 0x2161e0
    virtual void packMessage(); // slot +0x5C 0x21592e
    virtual int getMessageLen(); // slot +0x60 0x215916
    virtual unsigned char *getMessageBody(); // slot +0x64 0x215922
    virtual void setMessageBody(unsigned char *, int); // slot +0x68 0x215a8e
    virtual DataPacket *getNextPacket(); // slot +0x6C 0x215954
    virtual void setNextPacket(DataPacket *); // slot +0x70 0x215960
    virtual int getDataType(); // slot +0x74 0x21599c
    virtual void setDataType(int); // slot +0x78 0x2159a8
    virtual int getPort(); // slot +0x7C 0x2159b6
    virtual void setPort(int); // slot +0x80 0x2159c2
    virtual char *getIP(); // slot +0x84 0x2159d0
    virtual void setIP(char *); // slot +0x88 0x215ac8
    virtual bool IsSendByTcp(); // slot +0x8C 0x21596e
    virtual bool IsSendByUdp(); // slot +0x90 0x21598a
    virtual void Packet2String(char *, int &); // slot +0x94 0x215a40
    virtual int String2Packet(char *, int); // slot +0x98 0x2159dc
    virtual void InitMessage(int); // slot +0x9C 0x21570e
    virtual unsigned int GetMessageType(); // slot +0xA0 0x21576a
    virtual void InitMMOMessage(short); // slot +0xA4 0x215754
    virtual int GetMMOMessageType(); // slot +0xA8 0x21578e

    DataPacketLobby(); // 0x215cda
    bool AllocateMoreMomery(); // 0x215c5c

    int m_capacity; // +0x4
    unsigned char *m_messageBody; // +0x8
    int m_offset; // +0xC, for reading and for writing
    int m_messageLen; // +0x10
    DataPacket *m_nextPacket; // +0x14
    int m_dataType; // +0x18
    char *m_ip; // +0x1C
    int m_port; // +0x20
};
SIZE_IS(DataPacketLobby, 0x24);
AT(DataPacketLobby, m_messageBody, 0x8);
AT(DataPacketLobby, m_port, 0x20);
