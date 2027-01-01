#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/ref_counted.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/smart_ptr_proxy.h"
#include "gameswf/weak_proxy.h"

namespace gameswf {
// size not seen, from gameswf::weak_ptr<gameswf::player>
template<typename T0> struct weak_ptr {
    // inlined in the original (from gameswf)
    FORCE_INLINE weak_ptr() : m_unk_0(NULL), m_player(NULL) {}
    FORCE_INLINE weak_ptr(T0 *ptr) : m_unk_0(NULL), m_player(NULL) { operator=(ptr); }
    FORCE_INLINE weak_ptr(const smart_ptr<T0> &ptr) : m_unk_0(NULL), m_player(NULL) { operator=(ptr.get_ptr()); }
    FORCE_INLINE weak_ptr(const weak_ptr<T0> &other) : m_unk_0(other.m_unk_0), m_player(other.m_player) { if (m_unk_0) m_unk_0->add_ref(); }
    FORCE_INLINE ~weak_ptr() { if (m_unk_0) m_unk_0->drop_ref(); }
    FORCE_INLINE void operator=(const weak_ptr<T0> &other) { proxy().set_ref(other.m_unk_0); m_player = other.m_player; }
    FORCE_INLINE void operator=(const smart_ptr<T0> &ptr) { operator=(ptr.get_ptr()); }
    FORCE_INLINE T0 *operator->() const { check_proxy(); return m_player; }
    FORCE_INLINE T0 *get_ptr() const { check_proxy(); return m_player; }
    FORCE_INLINE bool operator==(T0 *ptr) const { check_proxy(); return m_player == ptr; }
    FORCE_INLINE bool operator!=(T0 *ptr) const { check_proxy(); return m_player != ptr; }
    FORCE_INLINE bool operator==(const smart_ptr<T0> &ptr) const { check_proxy(); return m_player == ptr.get_ptr(); }
    FORCE_INLINE bool operator!=(const smart_ptr<T0> &ptr) const { check_proxy(); return m_player != ptr.get_ptr(); }
    FORCE_INLINE smart_ptr_proxy &proxy() const { return *reinterpret_cast<smart_ptr_proxy *>(&m_unk_0); }

    // functions of the program for some types, inlined for the others: bodies below
    HEADER_INLINE void check_proxy() const; // 0x415892
    HEADER_INLINE void operator=(T0 *); // 0x43518a
    HEADER_INLINE operator gameswf::smart_ptr<T0>(); // 0x3fdaa4

    mutable gameswf::weak_proxy *m_unk_0; // +0x0
    mutable T0 *m_player; // +0x4
};
template<typename T0> FORCE_INLINE void weak_ptr<T0>::check_proxy() const
{
    if (m_player) {
        if (m_unk_0->is_alive() == false) {
            proxy().set_ref(NULL);
            m_player = NULL;
        }
    }
}
template<typename T0> FORCE_INLINE void weak_ptr<T0>::operator=(T0 *ptr)
{
    m_player = ptr;
    proxy().set_ref(ptr ? ((ref_counted *)ptr)->get_weak_proxy() : NULL);
}
template<typename T0> FORCE_INLINE weak_ptr<T0>::operator gameswf::smart_ptr<T0>()
{
    check_proxy();
    return smart_ptr<T0>(m_player);
}
}
