#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/GLXPlayerObserver.h"
#include "game/_FRIEND_LIST.h"

// size 0x138
struct CGLLive : GLXPlayerObserver {
    virtual void OnNetworkError(); // slot +0x00 0x1346e4
    virtual void OnRequestTimeout(int); // slot +0x04 0x1348fc
    virtual void OnRequestSuccess(int, char *, int); // slot +0x08 0x1349a4
    virtual void OnRequestFailure(int, int); // slot +0x0C 0x1348aa
    virtual ~CGLLive(); // slot +0x14 0x134d44
    virtual void Update(); // slot +0x1C 0x133fda
    HEADER_INLINE virtual void StartLobbyConnect(); // slot +0x20 0x13511c
    virtual bool IsHandleEventLogin(); // slot +0x24 0x1347fa
    virtual bool IsHandleEventRegister(); // slot +0x28 0x13478a
    virtual void IsHandleEventGetLobbyServer(); // slot +0x2C 0x13476e
    virtual void IsHandleEventGetFriendList(); // slot +0x30 0x13473e
    virtual void IsHandleEventSetUserState(int); // slot +0x34 0x134722
    virtual void IsHandleEventBack(bool); // slot +0x38 0x13493c

    CGLLive(); // 0x1343de
    void SetOnlineState(LiveState, LiveState); // 0x13400c
    void SetPassword(char *); // 0x1342d2
    void SetUserName(char *); // 0x134358

    GLXPlayerLogin *m_unk_4; // +0x4
    GLXPlayerUser *m_unk_8; // +0x8
    GLXPlayerUserFriend *m_glxPlayerUserFriend; // +0xC
    _FRIEND_LIST m__FRIEND_LIST; // +0x10
    char m_unk_28; // +0x28
    char pad_29[15]; // +0x29
    char m_unk_38; // +0x38
    char pad_39[15]; // +0x39
    char m_unk_48; // +0x48
    char pad_49[99]; // +0x49
    unsigned long m_unk_AC; // +0xAC
    int m_unk_B0; // +0xB0
    char pad_B4[100]; // +0xB4
    char *m_unk_118; // +0x118
    char *m_unk_11C; // +0x11C
    bool m_unk_120; // +0x120
    LiveState m_unk_124; // +0x124
    LiveState m_unk_128; // +0x128
    int m_unk_12C; // +0x12C
    int m_unk_130; // +0x130
    int m_unk_134; // +0x134
};
SIZE_IS(CGLLive, 0x138);
AT(CGLLive, m_glxPlayerUserFriend, 0xC);
AT(CGLLive, m_unk_118, 0x118);
AT(CGLLive, m_unk_134, 0x134);
