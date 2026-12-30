#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x38 (never allocated alone)
struct gxStateStack {
    void ClearStateStack(); // 0x6d30
    gxGameState *CurrentState(); // 0x6d62
    void ResetTouch(); // 0x6d76
    void PopState(); // 0x6d7c
    void PushState(gxGameState *); // 0x6e00

    union {
        gxGameState *m_states[13]; // +0x0
        int m_unk_0; // +0x0
    };
    int m_unk_34; // +0x34
};
SIZE_IS(gxStateStack, 0x38); // estimated
AT(gxStateStack, m_unk_0, 0x0);
AT(gxStateStack, m_unk_34, 0x34);
