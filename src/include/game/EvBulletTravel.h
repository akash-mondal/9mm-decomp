#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size about 0x38 (never allocated alone)
struct EvBulletTravel : IEvent {
    virtual int GetSize() const; // slot +0x00 0x75a42

    EvBulletTravel(const glitch::core::vector3df &, const glitch::core::vector3df &, float, int, float, void *, void *, int); // 0x75c12
};
SIZE_IS(EvBulletTravel, 0x38); // estimated
