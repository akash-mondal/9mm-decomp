#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IEvent.h"

// size 0xC
struct EvGenericParam : IEvent {
    EvGenericParam() {}
    EvGenericParam(unsigned int id) : IEvent(id) {}
    EvGenericParam(unsigned int id, const void *param) : IEvent(id), m_param(param) {}
    HEADER_INLINE virtual int GetSize() const; // slot +0x00 0x110214

    const void *m_param; // +0x8
};
SIZE_IS(EvGenericParam, 0xC);
