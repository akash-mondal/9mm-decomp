#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/detail/SSharedStringHeapEntry.h"

namespace glitch { namespace core {
// size 0x4
struct SSharedString {
    SSharedString() {}
    explicit SSharedString(const char *text, bool create = true) : m_data(detail::SSharedStringHeapEntry::SData::get(text, create)) {}
    HEADER_INLINE glitch::core::SSharedString &operator=(const char *); // 0x37e048

    const char *c_str() const { return m_data ? reinterpret_cast<const char *>(&m_data->m_unk_4) : 0; }
    bool operator<(const SSharedString &other) const { return strcmp(c_str(), other.c_str()) < 0; }

    boost::intrusive_ptr<glitch::core::detail::SSharedStringHeapEntry::SData> m_data; // +0x0
};
}}
SIZE_IS(glitch::core::SSharedString, 0x4);
AT(glitch::core::SSharedString, m_data, 0x0);
