#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/GLXPlayerWebComponent.h"

// size 0xB8
struct GLXPlayerMessage : GLXPlayerWebComponent {
    virtual ~GLXPlayerMessage(); // slot +0x00 0x206b04
    virtual bool OnUpdateSuccess(int); // slot +0x1C 0x206956

    GLXPlayerMessage(); // 0x206b5c
    void processMsgCount(char *); // 0x205798
    void clearMessageList(); // 0x205974
    int processMySentMsgHeaderList(char *); // 0x205b8e
    int processMsgHeaderList(char *); // 0x20604a
    bool SendOnlineMessage(char *, int, char *, char *, int, bool); // 0x206634

    GLXPlayerHttp *m_glxPlayerHttp; // +0x20
    char pad_24[24]; // +0x24
    glitch::core::stringw *m_unk_3C; // +0x3C
    glitch::core::stringw *m_unk_40; // +0x40
    glitch::core::stringw *m_unk_44; // +0x44
    glitch::core::stringw *m_unk_48; // +0x48
    glitch::core::stringw *m_unk_4C; // +0x4C
    glitch::core::stringw *m_unk_50; // +0x50
    glitch::core::stringw *m_unk_54; // +0x54
    glitch::core::stringw *m_unk_58; // +0x58
    glitch::core::stringw *m_unk_5C; // +0x5C
    unsigned long m_unk_60; // +0x60
    int m_unk_64; // +0x64
    int m_unk_68; // +0x68
    int m_unk_6C; // +0x6C
    int m_unk_70; // +0x70
    int m_unk_74; // +0x74
    char pad_78[60]; // +0x78
    int m_unk_B4; // +0xB4
};
SIZE_IS(GLXPlayerMessage, 0xB8);
AT(GLXPlayerMessage, m_glxPlayerHttp, 0x20);
AT(GLXPlayerMessage, m_unk_58, 0x58);
AT(GLXPlayerMessage, m_unk_B4, 0xB4);
