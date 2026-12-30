#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x24 (never allocated alone)
struct DataPacket {
    HEADER_INLINE virtual ~DataPacket() HEADER_EMPTY_BODY // slot +0x00 0x208230
    virtual bool addByte(unsigned char) = 0; // slot +0x08
    virtual bool getByte(unsigned char &) = 0; // slot +0x0C
    virtual bool addInt(int) = 0; // slot +0x10
    virtual bool getInt(int &) = 0; // slot +0x14
    virtual bool addFloat(float) = 0; // slot +0x18
    virtual bool getFloat(float &) = 0; // slot +0x1C
    virtual bool addShort(short) = 0; // slot +0x20
    virtual bool getShort(short &) = 0; // slot +0x24
    virtual bool addByteLenString(const char *, unsigned char) = 0; // slot +0x28
    virtual bool getByteLenString(char *&, unsigned char &) = 0; // slot +0x2C
    virtual bool addByteLenWideString(const wchar_t *, unsigned char) = 0; // slot +0x30
    virtual bool getByteLenWideString(wchar_t *&, unsigned char &) = 0; // slot +0x34
    virtual bool addQueryString(const char *, short) = 0; // slot +0x38
    virtual bool addShortLenString(const char *, short) = 0; // slot +0x3C
    virtual bool getShortLenString(char *&, short &) = 0; // slot +0x40
    virtual bool addShortLenWideString(const wchar_t *, unsigned char) = 0; // slot +0x44
    virtual bool getShortLenWideString(wchar_t *&, unsigned char &) = 0; // slot +0x48
    HEADER_INLINE virtual bool addBlob(char *, short); // slot +0x4C 0x2081b8
    HEADER_INLINE virtual bool getBlob(char *&, short &); // slot +0x50 0x2081c0
    virtual void addPacket(DataPacket *) = 0; // slot +0x54
    virtual void getPacket(DataPacket *&) = 0; // slot +0x58
    virtual void packMessage() = 0; // slot +0x5C
    virtual int getMessageLen() = 0; // slot +0x60
    virtual glitch::core::stringw *getMessageBody() = 0; // slot +0x64
    virtual void setMessageBody(unsigned char *, int) = 0; // slot +0x68
    virtual DataPacket *getNextPacket() = 0; // slot +0x6C
    virtual void setNextPacket(DataPacket *) = 0; // slot +0x70
    virtual int getDataType() = 0; // slot +0x74
    virtual void setDataType(int) = 0; // slot +0x78
    virtual int getPort() = 0; // slot +0x7C
    virtual void setPort(int) = 0; // slot +0x80
    virtual int getIP() = 0; // slot +0x84
    virtual void setIP(char *) = 0; // slot +0x88
    virtual int IsSendByTcp() = 0; // slot +0x8C
    virtual bool IsSendByUdp() = 0; // slot +0x90
    virtual void Packet2String(char *, int &) = 0; // slot +0x94
    virtual int String2Packet(char *, int) = 0; // slot +0x98
    HEADER_INLINE virtual void InitMessage(int); // slot +0x9C 0x2081c8
    HEADER_INLINE virtual unsigned int GetMessageType(); // slot +0xA0 0x2081ce
    HEADER_INLINE virtual void InitMMOMessage(short); // slot +0xA4 0x2081d8
    HEADER_INLINE virtual int GetMMOMessageType(); // slot +0xA8 0x2081de

    int m_messageBody; // +0x4
    glitch::core::stringw *m_messageBody_8; // +0x8
    int m_unk_C; // +0xC
    int m_messageLen; // +0x10
    DataPacket *m_nextPacket; // +0x14
    int m_dataType; // +0x18
    int m_ip; // +0x1C
    int m_port; // +0x20
};
SIZE_IS(DataPacket, 0x24); // estimated
AT(DataPacket, m_messageBody, 0x4);
AT(DataPacket, m_nextPacket, 0x14);
AT(DataPacket, m_port, 0x20);
