#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "game/IEvent.h"

// size 0x18; id 0x24
struct EvMakeNoise : IEvent {
    HEADER_INLINE virtual int GetSize() const; // slot +0x00 0x10d81e

    glitch::core::vector3df m_position; // +0x8
    int m_unk_14; // +0x14
};
SIZE_IS(EvMakeNoise, 0x18);
AT(EvMakeNoise, m_unk_14, 0x14);
