#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x14 (never allocated alone)
struct GenericDataPacket {
    virtual ~GenericDataPacket(); // slot +0x00 0x38c86

    void addByte(unsigned char); // 0x387ee
    wchar_t *getByte(); // 0x38814
    bool addInt(int); // 0x38834
    int getInt(); // 0x388a4
    void packMessage(); // 0x3891a
    std::map<unsigned int, std::set<IEventRecv *> > *getMessageLen(); // 0x38928
    glitch::core::stringw *getMessageBody(); // 0x38934
    bool isPacketError(); // 0x38940
    bool getBytes(unsigned char *, unsigned char); // 0x3894c
    bool addBytes(unsigned char *, unsigned char); // 0x38996
    int getShort(); // 0x389e6
    float getFloat16(); // 0x38a56
    bool addShort(unsigned short); // 0x38aea
    int addFloat16(float); // 0x38b64

    glitch::core::stringw *m_messageBody; // +0x4
    int m_unk_8; // +0x8
    std::map<unsigned int, std::set<IEventRecv *> > *m_messageLen; // +0xC
    bool m_unk_10; // +0x10
    bool m_isPacketError; // +0x11
    char pad_12[2]; // +0x12
};
SIZE_IS(GenericDataPacket, 0x14); // estimated
AT(GenericDataPacket, m_messageBody, 0x4);
AT(GenericDataPacket, m_messageLen, 0xC);
AT(GenericDataPacket, m_isPacketError, 0x11);
