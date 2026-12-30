#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/video/CMaterialRenderer.h"

namespace glitch { namespace core { namespace detail { namespace sidedcollection {
// size not seen
struct SValueTraits {
    static int getUseCount(const glitch::IReferenceCounted *object) { return reinterpret_cast<const SReferenceCountedLayout *>(object)->m_refCounter; }
    static int getUseCount(const glitch::video::CMaterialRenderer *renderer) { return renderer->m_unk_0; }
    template<typename T> static bool isSet(const T &value) { return value != 0; }
    template<typename T> static bool isUnused(const T &value) { return getUseCount(value.get()) == 1; }
};
}}}}
