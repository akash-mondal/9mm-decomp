#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch {
// size about 0x8 (never allocated alone)
struct IReferenceCounted {
    IReferenceCounted() : m_refCounter(1) {}
    HEADER_INLINE virtual ~IReferenceCounted() HEADER_EMPTY_BODY // slot +0x00 0x2918c
    HEADER_INLINE virtual void onDelete(); // slot +0x08 0x290e0

    HEADER_INLINE bool drop() const; // 0x5f0e
    void grab() const { ++m_refCounter; }

    mutable int m_refCounter; // +0x4
};
}
SIZE_IS(glitch::IReferenceCounted, 0x8); // estimated
AT(glitch::IReferenceCounted, m_refCounter, 0x4);
