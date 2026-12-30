#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/ref_counted.h"

namespace gameswf {
// size not seen, from gameswf::smart_ptr<gameswf::traits_info>
template<typename T0> struct smart_ptr {
    // inlined everywhere in the original (from gameswf). T0 derives from ref_counted, which is always its first base.
    FORCE_INLINE smart_ptr() : m_traits_info(NULL) {}
    FORCE_INLINE smart_ptr(T0 *ptr) : m_traits_info(ptr) { if (m_traits_info) counted()->add_ref(); }
    FORCE_INLINE smart_ptr(const smart_ptr<T0> &other) : m_traits_info(other.m_traits_info) { if (m_traits_info) counted()->add_ref(); }
    FORCE_INLINE ~smart_ptr() { if (m_traits_info) counted()->drop_ref(); }
    FORCE_INLINE void operator=(const smart_ptr<T0> &other) { set_ref(other.m_traits_info); }
    FORCE_INLINE void operator=(T0 *ptr) { set_ref(ptr); }
    FORCE_INLINE T0 *operator->() const { return m_traits_info; }
    FORCE_INLINE T0 *get_ptr() const { return m_traits_info; }
    FORCE_INLINE bool operator==(const smart_ptr<T0> &other) const { return m_traits_info == other.m_traits_info; }
    FORCE_INLINE bool operator!=(const smart_ptr<T0> &other) const { return m_traits_info != other.m_traits_info; }
    FORCE_INLINE bool operator==(T0 *ptr) const { return m_traits_info == ptr; }
    FORCE_INLINE bool operator!=(T0 *ptr) const { return m_traits_info != ptr; }
    FORCE_INLINE ref_counted *counted() const { return (ref_counted *)m_traits_info; }

    // real function of the program, one per type
    HEADER_INLINE void set_ref(T0 *) throw(); // 0x3e6d6a

    T0 *m_traits_info; // +0x0
};
}
