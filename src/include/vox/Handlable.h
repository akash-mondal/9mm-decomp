#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/Mutex.h"

namespace vox {
// size about 0x40 (never allocated alone)
struct Handlable {
    HEADER_INLINE virtual ~Handlable() HEADER_EMPTY_BODY // slot +0x00 0x1d5928
    virtual void Retain(); // slot +0x08 0x1cf3d4
    virtual void Release(); // slot +0x0C 0x1cf3a0

    Handlable(long long id) : m_id(id), m_refCount(0) {}

    long long GetId() const { return m_id; }

    long long m_id; // +0x4
    int m_refCount; // +0xC
    unsigned int m_timeStampGroup; // +0x10
    vox::Mutex m_mutex; // +0x14
};
}
SIZE_IS(vox::Handlable, 0x40);
AT(vox::Handlable, m_id, 0x4);
AT(vox::Handlable, m_mutex, 0x14);
