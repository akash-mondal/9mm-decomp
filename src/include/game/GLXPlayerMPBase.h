#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x74 (never allocated alone)
struct GLXPlayerMPBase {
    virtual ~GLXPlayerMPBase(); // slot +0x00 0x208330
    virtual void Update() = 0; // slot +0x08
    virtual void mpSendEstablishConnection(); // slot +0x0C 0x2083f4
    HEADER_INLINE virtual bool mpPrepareGameData() HEADER_BODY({ return false; }) // slot +0x10 0x20bebe
    virtual void mpSendDisconnect(); // slot +0x14 0x20838e
    virtual void mpDisconnect() = 0; // slot +0x18
    HEADER_INLINE virtual void mpSendKickOutPlayer(char *) HEADER_EMPTY_BODY // slot +0x1C 0x20bec6
    HEADER_INLINE virtual void mpSendKickOutPlayer(unsigned short *) HEADER_EMPTY_BODY // slot +0x20 0x20becc
    HEADER_INLINE virtual void mpSendLeaveGame() HEADER_EMPTY_BODY // slot +0x24 0x20bed2
    HEADER_INLINE virtual void mpSendStartGame() HEADER_EMPTY_BODY // slot +0x28 0x20bed8
    HEADER_INLINE virtual void mpSendFinishGame() HEADER_EMPTY_BODY // slot +0x2C 0x20bede
    virtual bool mpIsInSession() = 0; // slot +0x30
    virtual bool mpIsInRoom() = 0; // slot +0x34
    virtual bool mpIsInGame() = 0; // slot +0x38
    virtual bool mpIsMaster() = 0; // slot +0x3C
    HEADER_INLINE virtual void mpSendUPnPPortMapping() HEADER_EMPTY_BODY // slot +0x40 0x20bee4
    virtual bool mpProcessIncomingMessages() = 0; // slot +0x44
    HEADER_INLINE virtual void mpProcessPushMessages() HEADER_EMPTY_BODY // slot +0x48 0x20beea

    GLXPlayerMPBase(GLXPlayerMPBaseObserver *); // 0x2084a8
    void setErrMsg(); // 0x20824a

    GLXPlayerMPBaseObserver *m_glxPlayerMPBaseObserver; // +0x4
    char m_unk_8; // +0x8
    char pad_9[63]; // +0x9
    int m_unk_48; // +0x48
    char *m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    Connection *m_connection; // +0x54
    char *m_unk_58; // +0x58
    int m_unk_5C; // +0x5C
    unsigned char m_unk_60; // +0x60
    unsigned char m_unk_61; // +0x61
    bool m_unk_62; // +0x62
    unsigned char m_unk_63; // +0x63
    unsigned char m_unk_64; // +0x64
    DataPacket *m_dataPacket; // +0x68
    int m_unk_6C; // +0x6C
    bool m_unk_70; // +0x70
    bool m_unk_71; // +0x71
    char pad_72[2]; // +0x72
};
SIZE_IS(GLXPlayerMPBase, 0x74); // estimated
AT(GLXPlayerMPBase, m_glxPlayerMPBaseObserver, 0x4);
AT(GLXPlayerMPBase, m_unk_60, 0x60);
AT(GLXPlayerMPBase, m_unk_71, 0x71);
