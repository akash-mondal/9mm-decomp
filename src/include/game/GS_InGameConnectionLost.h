#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/gxGameState.h"

// size 0x18
struct GS_InGameConnectionLost : gxGameState {
    virtual ~GS_InGameConnectionLost(); // slot +0x00 0x1b412c
    HEADER_INLINE virtual bool isKindOf(int); // slot +0x08 0x1b48b0
    virtual int Create(); // slot +0x0C 0x1b428a
    virtual void Release(); // slot +0x10 0x1b4172
    virtual void Update(); // slot +0x14 0x1b40d4
    virtual void Render(); // slot +0x18 0x1b40b0
    virtual void Pause(); // slot +0x1C 0x1b4088
    virtual void Resume(); // slot +0x20 0x1b408e

    GS_InGameConnectionLost(); // 0x1b414c
    void SetModalType(int); // 0x1b4094

    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
};
SIZE_IS(GS_InGameConnectionLost, 0x18);
AT(GS_InGameConnectionLost, m_unk_10, 0x10);
AT(GS_InGameConnectionLost, m_unk_14, 0x14);
