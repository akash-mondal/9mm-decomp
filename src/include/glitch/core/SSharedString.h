#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/detail/SSharedStringHeapEntry.h"

namespace glitch { namespace core {
// size 0x4
struct SSharedString {
    HEADER_INLINE glitch::core::SSharedString &operator=(const char *); // 0x37e048

    glitch::core::detail::SSharedStringHeapEntry::SData *m_data; // +0x0
};
}}
SIZE_IS(glitch::core::SSharedString, 0x4);
AT(glitch::core::SSharedString, m_data, 0x0);
