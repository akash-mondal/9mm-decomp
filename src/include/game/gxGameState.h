#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/TouchScreenBase.h"

// size about 0x10 (never allocated alone)
struct gxGameState {
    virtual ~gxGameState(); // slot +0x00 0x6c40
    virtual bool isKindOf(int); // slot +0x08 0x6b7e
    virtual bool Create(); // slot +0x0C 0x6b86
    virtual void Release(); // slot +0x10 0x6b8e
    virtual void Update() = 0; // slot +0x14
    virtual void Render() = 0; // slot +0x18
    virtual void Pause(); // slot +0x1C 0x6b94
    virtual void Resume(); // slot +0x20 0x6b9a
    virtual void SwitchOrientation(); // slot +0x24 0x6ba0

    gxGameState(); // 0x6ba6
    void ResetControls(); // 0x6bc4
    gxGameState *GetParent(int); // 0x6bf0

    std::list<TouchScreenBase *> m_unk_4; // +0x4
    gxGameState *m_unk_C; // +0xC
};
SIZE_IS(gxGameState, 0x10); // estimated
AT(gxGameState, m_unk_4, 0x4);
AT(gxGameState, m_unk_C, 0xC);
