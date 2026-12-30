#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashCharacter.h"
#include "game/IEventRecv.h"
#include "game/gxGameState.h"

// size 0x48
struct GS_FlashMainMenu : gxGameState, IEventRecv {
    virtual ~GS_FlashMainMenu(); // slot +0x00 0x17e342
    HEADER_INLINE virtual bool isKindOf(int); // slot +0x08 0x17fcec
    virtual int Create(); // slot +0x0C 0x17e4fa
    virtual void Release(); // slot +0x10 0x17e21c
    virtual void Update(); // slot +0x14 0x17e42e
    virtual void Render(); // slot +0x18 0x17e18c
    virtual void Resume(); // slot +0x20 0x17e15e
    virtual void onEvent(const IEvent *, const EventManager *); // slot +0x28 0x17e16e

    GS_FlashMainMenu(bool); // 0x17e1aa
    void StopUpdateAndRender(); // 0x17e174
    void StartUpdateAndRender(); // 0x17e180

    static bool s_showIntro; // 0x518e39
    static bool s_showSplash; // 0x518e38
    static bool s_showCredits; // 0x518e3a
    static unsigned char s_showDisplay[5]; // 0x518e3b

    CLevel *m_level; // +0x14
    int m_unk_18; // +0x18
    bool m_unk_1C; // +0x1C
    bool m_unk_1D; // +0x1D
    FlashCharacter m_flashCharacter; // +0x20
};
SIZE_IS(GS_FlashMainMenu, 0x48);
AT(GS_FlashMainMenu, m_level, 0x14);
AT(GS_FlashMainMenu, m_unk_1C, 0x1C);
AT(GS_FlashMainMenu, m_flashCharacter, 0x20);
