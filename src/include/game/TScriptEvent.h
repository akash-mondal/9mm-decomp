#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x10
struct TScriptEvent {

    int m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    bool m_unk_C; // +0xC
};
SIZE_IS(TScriptEvent, 0x10);
AT(TScriptEvent, m_unk_0, 0x0);
AT(TScriptEvent, m_unk_C, 0xC);
