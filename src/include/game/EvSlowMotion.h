#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size 0x14; id 0x1B
struct EvSlowMotion : IEvent {
    HEADER_INLINE virtual int GetSize() const; // slot +0x00 0x6147c

    bool m_isActive; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
};
SIZE_IS(EvSlowMotion, 0x14);
AT(EvSlowMotion, m_unk_10, 0x10);
