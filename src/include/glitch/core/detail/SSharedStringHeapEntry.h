#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core { namespace detail {
// size about 0x4 (never allocated alone)
struct SSharedStringHeapEntry {
    struct SData;
    // size about 0x8 (never allocated alone)
    struct SData {
        static void release(glitch::core::detail::SSharedStringHeapEntry::SData *); // 0x2f26e0
        static glitch::core::detail::SSharedStringHeapEntry::SData *get(const char *, bool); // 0x2f27e4

        // the text follows the counter; a key for a search has no text of its own and points to it instead
        explicit SData(int references) : m_unk_0(references), m_unk_4(0) {}
        explicit SData(const char *text) : m_externalText(text), m_unk_4(0) {}
        const char *getText() const { return m_unk_4 == 0 ? m_externalText : reinterpret_cast<const char *>(&m_unk_4); }

        union { int m_unk_0; const char *m_externalText; }; // +0x0
        int m_unk_4; // +0x4
    };
    SSharedStringHeapEntry(glitch::core::detail::SSharedStringHeapEntry::SData *data) : m_unk_0(data) {}
    void commit() const; // 0x2f2788

    mutable glitch::core::detail::SSharedStringHeapEntry::SData *m_unk_0; // +0x0
};
}}}
namespace glitch { namespace core { namespace detail {
inline void intrusive_ptr_add_ref(SSharedStringHeapEntry::SData *data) { ++data->m_unk_0; }
inline void intrusive_ptr_release(SSharedStringHeapEntry::SData *data) { if (--data->m_unk_0 == 0) SSharedStringHeapEntry::SData::release(data); }
}}}
SIZE_IS(glitch::core::detail::SSharedStringHeapEntry, 0x4); // estimated
AT(glitch::core::detail::SSharedStringHeapEntry, m_unk_0, 0x0);
SIZE_IS(glitch::core::detail::SSharedStringHeapEntry::SData, 0x8); // estimated
AT(glitch::core::detail::SSharedStringHeapEntry::SData, m_unk_0, 0x0);
AT(glitch::core::detail::SSharedStringHeapEntry::SData, m_unk_4, 0x4);
