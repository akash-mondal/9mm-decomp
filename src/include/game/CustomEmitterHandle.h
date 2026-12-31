#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/EmitterHandle.h"

// size about 0x20 (never allocated alone)
struct CustomEmitterHandle : vox::EmitterHandle {
    CustomEmitterHandle() {}
    long long GetHandleId() const { return m_id; }
    CustomEmitterHandle(const vox::EmitterHandle &h) : vox::EmitterHandle(h) {}
    HEADER_INLINE virtual ~CustomEmitterHandle() HEADER_EMPTY_BODY // slot +0x00 0x702b6
};
SIZE_IS(CustomEmitterHandle, 0x20); // estimated
