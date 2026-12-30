#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size 0x20; id 0x10
struct EvAcceleration : IEvent {
    HEADER_INLINE virtual int GetSize() const; // slot +0x00 0x634f6

    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    float m_unk_1C; // +0x1C
};
SIZE_IS(EvAcceleration, 0x20);
AT(EvAcceleration, m_unk_1C, 0x1C);
