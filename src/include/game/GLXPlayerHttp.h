#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/GLXPlayerSocketObserver.h"

// size 0x428
struct GLXPlayerHttp : GLXPlayerSocketObserver {
    virtual char *GetRequestData(); // slot +0x00 0x2021ce
    virtual int GetRequestLength(); // slot +0x04 0x202590
    virtual void SetResponseData(char *, int); // slot +0x08 0x2025b4
    virtual void SetResponseLen(int); // slot +0x0C 0x20224e
    virtual ~GLXPlayerHttp(); // slot +0x10 0x202702
    virtual char *GetResponse(); // slot +0x18 0x202232
    virtual int GetResponseLen(); // slot +0x1C 0x202240
    virtual void sendByGetWithNoVer(char *, char *); // slot +0x20 0x203310
    virtual void sendByGet(char *, char *); // slot +0x24 0x202fbe
    virtual void sendByPost(char *, char *); // slot +0x28 0x2027da
    virtual void sendVideoByPost(char *, char *, char *, int &, char *); // slot +0x2C 0x202b8a
    virtual void downloadFile(char *, char *, char *, char *, long, long); // slot +0x30 0x2022be
    virtual void UpdateRequest(); // slot +0x34 0x2021ea
    virtual void Cancel(); // slot +0x38 0x202260
    virtual bool IsInProgress(); // slot +0x3C 0x2021fe
    virtual bool IsErrorOccurred(); // slot +0x40 0x202218
    HEADER_INLINE virtual bool IsSendByPost(); // slot +0x44 0x203712
    HEADER_INLINE virtual void Start(); // slot +0x48 0x203722
    HEADER_INLINE virtual char *GetServerAddress(); // slot +0x4C 0x203736
    HEADER_INLINE virtual unsigned int GetSendPercentage(); // slot +0x50 0x203744

    GLXPlayerHttp(char *, char *, char *); // 0x203632

    CIPhoneSocket *m_ciPhoneSocket; // +0x4
    char pad_8[1024]; // +0x8
    char *m_response; // +0x408
    int m_responseLen; // +0x40C
    char *m_serverAddress; // +0x410
    char *m_unk_414; // +0x414
    char *m_unk_418; // +0x418
    char *m_unk_41C; // +0x41C
    int m_unk_420; // +0x420
    bool m_isSendByPost; // +0x424
};
SIZE_IS(GLXPlayerHttp, 0x428);
AT(GLXPlayerHttp, m_ciPhoneSocket, 0x4);
AT(GLXPlayerHttp, m_unk_414, 0x414);
AT(GLXPlayerHttp, m_isSendByPost, 0x424);
