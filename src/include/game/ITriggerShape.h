#pragma once
#include "std.h"
#include "fwd.h"

// size 0x4, base of the three trigger shapes; the name is not in the original
struct ITriggerShape {
    virtual bool IntersectWith(const Capsule &) = 0; // slot +0x00
};
