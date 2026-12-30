#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch {
// size about 0x8 (never allocated alone)
struct IReferenceCounted {
    IReferenceCounted() : m_refCounter(1) {}
    virtual ~IReferenceCounted(); // slot +0x00 0x2918c
    virtual bool onDelete(); // slot +0x08 0x290e0

    bool drop() const; // 0x5f0e

    int m_refCounter; // +0x4
};
}
SIZE_IS(glitch::IReferenceCounted, 0x8); // estimated
AT(glitch::IReferenceCounted, m_refCounter, 0x4);
