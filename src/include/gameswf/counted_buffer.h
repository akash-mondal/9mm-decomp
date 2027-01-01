#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/membuf.h"
#include "gameswf/smart_ptr.h"

namespace gameswf {
template<typename T> void destruct(const T *);

// size about 0x24 (never allocated alone)
struct counted_buffer : gameswf::membuf {
    FORCE_INLINE counted_buffer() : m_ref_count(0) {}
    HEADER_INLINE ~counted_buffer(); // 0x403340
    FORCE_INLINE void add_ref() { ++m_ref_count; }
    FORCE_INLINE void drop_ref() { if (--m_ref_count == 0) destruct(this); }

    int m_ref_count; // +0x10
    gameswf::array<const gameswf::tu_string *> m_unk_14; // +0x14
};

// The buffer carries its own counter: it does not derive from ref_counted.
template<> struct smart_ptr<counted_buffer> {
    FORCE_INLINE smart_ptr() : m_traits_info(NULL) {}
    FORCE_INLINE smart_ptr(counted_buffer *ptr) : m_traits_info(ptr) { if (m_traits_info) m_traits_info->add_ref(); }
    FORCE_INLINE smart_ptr(const smart_ptr &other) : m_traits_info(other.m_traits_info) { if (m_traits_info) m_traits_info->add_ref(); }
    FORCE_INLINE ~smart_ptr() { if (m_traits_info) m_traits_info->drop_ref(); }
    FORCE_INLINE void operator=(const smart_ptr &other) { set_ref(other.m_traits_info); }
    FORCE_INLINE void operator=(counted_buffer *ptr) { set_ref(ptr); }
    FORCE_INLINE counted_buffer *operator->() const { return m_traits_info; }
    FORCE_INLINE counted_buffer &operator*() const { return *m_traits_info; }
    FORCE_INLINE counted_buffer *get_ptr() const { return m_traits_info; }
    FORCE_INLINE bool operator==(const smart_ptr &other) const { return m_traits_info == other.m_traits_info; }
    FORCE_INLINE bool operator!=(const smart_ptr &other) const { return m_traits_info != other.m_traits_info; }
    FORCE_INLINE void set_ref(counted_buffer *ptr)
    {
        if (ptr != m_traits_info) {
            if (m_traits_info) m_traits_info->drop_ref();
            m_traits_info = ptr;
            if (m_traits_info) m_traits_info->add_ref();
        }
    }

    counted_buffer *m_traits_info; // +0x0
};
}
SIZE_IS(gameswf::counted_buffer, 0x24); // estimated
AT(gameswf::counted_buffer, m_unk_14, 0x14);
