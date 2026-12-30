#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size 0x10; id 0xE; the payload is never set
struct EvStickReleased : IEvent {
    HEADER_INLINE virtual int GetSize() const; // slot +0x00 0x400dc

    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
};
SIZE_IS(EvStickReleased, 0x10);
AT(EvStickReleased, m_unk_C, 0xC);
