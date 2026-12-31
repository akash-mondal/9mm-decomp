#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"
#include "game/GyroscopeControl.h"

// size 0x20; id 0x10
struct EvAcceleration : IEvent {
    HEADER_INLINE virtual int GetSize() const; // slot +0x00 0x634f6

    EvAcceleration(GyroscopeControl::SAxes acceleration, GyroscopeControl::SAxes rotation)
        : IEvent(0x10), m_unk_8(acceleration), m_unk_14(rotation) {}

    GyroscopeControl::SAxes m_unk_8; // +0x8
    GyroscopeControl::SAxes m_unk_14; // +0x14
};
SIZE_IS(EvAcceleration, 0x20);
AT(EvAcceleration, m_unk_14, 0x14);
