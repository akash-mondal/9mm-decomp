#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
void free_internal(void *, unsigned long);
// size about 0x8 (never allocated alone)
struct weak_proxy {
    FORCE_INLINE weak_proxy() : m_unk_0(0), m_unk_4(true) {}
    FORCE_INLINE bool is_alive() const { return m_unk_4; }
    FORCE_INLINE void notify_object_died() { m_unk_4 = false; }
    FORCE_INLINE void add_ref() { ++m_unk_0; }
    FORCE_INLINE void drop_ref() { if (--m_unk_0 == 0) free_internal(this, 0); }
    int m_unk_0; // +0x0 number of references
    bool m_unk_4; // +0x4 the object still exists
    char pad_5[3]; // +0x5
};
}
SIZE_IS(gameswf::weak_proxy, 0x8); // estimated
AT(gameswf::weak_proxy, m_unk_0, 0x0);
AT(gameswf::weak_proxy, m_unk_4, 0x4);
