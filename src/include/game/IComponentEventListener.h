#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x4 (never allocated alone)
struct IComponentEventListener {
    IComponentEventListener() {}
    HEADER_INLINE virtual ~IComponentEventListener() HEADER_EMPTY_BODY // slot +0x00 0x6573a
    HEADER_INLINE virtual void OnEvent(int, const void *); // slot +0x08 0x653fe
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0x65404
};
SIZE_IS(IComponentEventListener, 0x4); // estimated
