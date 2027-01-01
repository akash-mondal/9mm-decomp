#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch {
// size about 0x8 (never allocated alone)
struct SReferenceCount { // the counter is set before the vtable pointer: it lives in a base class
    SReferenceCount(int references) : m_refCounter(references) {}

    mutable int m_refCounter;
};

struct IReferenceCounted : SReferenceCount {
    IReferenceCounted(int references = 1) : SReferenceCount(references) {}
    HEADER_INLINE virtual ~IReferenceCounted() HEADER_EMPTY_BODY // slot +0x00 0x2918c
    HEADER_INLINE virtual void onDelete(); // slot +0x08 0x290e0

    HEADER_INLINE bool drop() const; // 0x5f0e
    void grab() const { ++m_refCounter; }
};

inline void intrusive_ptr_add_ref(const IReferenceCounted *object)
{
    object->grab();
}

inline void intrusive_ptr_release(const IReferenceCounted *object)
{
    object->drop();
}
}
SIZE_IS(glitch::IReferenceCounted, 0x8); // estimated
AT(glitch::IReferenceCounted, m_refCounter, 0x4);
