#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/GLXPlayerWebComponent.h"

// size 0x74
struct GLXPlayerUserFriend : GLXPlayerWebComponent {
    virtual ~GLXPlayerUserFriend(); // slot +0x00 0x201f54
    virtual bool OnUpdateSuccess(int); // slot +0x1C 0x201e60

    GLXPlayerUserFriend(); // 0x201f96
    int GetFriendsCount(); // 0x201098
    wchar_t *GetName(int); // 0x2010a4
    wchar_t *GetState(int); // 0x2010ce
    void clearFriendsList(); // 0x2010f6
    int processFriendsList(char *); // 0x20139c
    bool sendGetUserFriends(int, int); // 0x201c36
    bool sendAddUserFriend(char *, char *, bool); // 0x201cf0

    GLXPlayerHttp *m_glxPlayerHttp; // +0x20
    char *m_unk_24; // +0x24
    char pad_28[20]; // +0x28
    int m_friendsCount; // +0x3C
    glitch::core::stringw *m_unk_40; // +0x40
    glitch::core::stringw *m_unk_44; // +0x44
    glitch::core::stringw *m_unk_48; // +0x48
    glitch::core::stringw *m_unk_4C; // +0x4C
    glitch::core::stringw *m_unk_50; // +0x50
    glitch::core::stringw *m_unk_54; // +0x54
    glitch::core::stringw *m_unk_58; // +0x58
    glitch::core::stringw *m_unk_5C; // +0x5C
    glitch::core::stringw *m_unk_60; // +0x60
    glitch::core::stringw *m_unk_64; // +0x64
    glitch::core::stringw *m_unk_68; // +0x68
    glitch::core::stringw *m_unk_6C; // +0x6C
    glitch::core::stringw *m_unk_70; // +0x70
};
SIZE_IS(GLXPlayerUserFriend, 0x74);
AT(GLXPlayerUserFriend, m_glxPlayerHttp, 0x20);
AT(GLXPlayerUserFriend, m_unk_54, 0x54);
AT(GLXPlayerUserFriend, m_unk_70, 0x70);
