#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_value.h"
#include "gameswf/tu_string.h"

namespace gameswf {
// size not seen, from gameswf::hash<gameswf::tu_stringi, gameswf::as_object::as_watch, gameswf::stringi_hash_functor<gameswf::tu_stringi> >
template<typename T0, typename T1, typename T2> struct hash {
    struct entry;
    struct iterator;
    struct table;
    // size about 0x2C (never allocated alone), from gameswf::hash<gameswf::tu_stringi, gameswf::as_object::as_watch, gameswf::stringi_hash_functor<gameswf::tu_stringi> >::entry
    struct entry {
        FORCE_INLINE bool is_empty() const { return m_unk_0 == -2; }
        FORCE_INLINE bool is_end_of_chain() const { return m_unk_0 == -1; }
        FORCE_INLINE bool is_tombstone() const { return m_unk_4 == -1; }

        // real functions of the program
        HEADER_INLINE entry(const typename gameswf::hash<T0, T1, T2>::entry &); // 0x40dc00
        HEADER_INLINE entry(const T0 &, const T1 &, int, int); // 0x40dcb6
        HEADER_INLINE void make_tombstone(); // 0x40dd0a
        HEADER_INLINE void clear(); // 0x40dd44

        int m_unk_0; // +0x0 next entry of the chain, -1 at its end, -2 when empty
        int m_unk_4; // +0x4 hash value, -1 for a removed entry
        T0 first; // +0x8
        T1 second;
    };
    struct table {
        int m_unk_0; // +0x0 number of entries
        int m_unk_4; // +0x4 number of places - 1
    };
    // size 0x8, returned in registers
    struct const_iterator {
        FORCE_INLINE const entry &operator*() const { return m_unk_0->E(m_unk_4); }
        FORCE_INLINE const entry *operator->() const { return &(operator*()); }
        FORCE_INLINE void operator++()
        {
            if (m_unk_4 <= m_unk_0->m_unk_0->m_unk_4) {
                m_unk_4++;
                while (m_unk_4 <= m_unk_0->m_unk_0->m_unk_4 && (m_unk_0->E(m_unk_4).is_empty() || m_unk_0->E(m_unk_4).is_tombstone()))
                    m_unk_4++;
            }
        }
        FORCE_INLINE bool operator==(const const_iterator &other) const
        {
            if (is_end() && other.is_end())
                return true;
            else
                return m_unk_0 == other.m_unk_0 && m_unk_4 == other.m_unk_4;
        }
        FORCE_INLINE bool operator!=(const const_iterator &other) const { return !(*this == other); }
        FORCE_INLINE bool is_end() const { return m_unk_0 == NULL || m_unk_0->m_unk_0 == NULL || m_unk_4 > m_unk_0->m_unk_0->m_unk_4; }
        FORCE_INLINE const_iterator(const hash<T0, T1, T2> *owner, int index) : m_unk_0(owner), m_unk_4(index) {}

        const hash<T0, T1, T2> *m_unk_0; // +0x0
        int m_unk_4; // +0x4
    };
    struct iterator : const_iterator {
        FORCE_INLINE iterator(hash<T0, T1, T2> *owner, int index) : const_iterator(owner, index) {}
        FORCE_INLINE entry &operator*() const { return const_cast<hash<T0, T1, T2> *>(const_iterator::m_unk_0)->E(const_iterator::m_unk_4); }
        FORCE_INLINE entry *operator->() const { return &(operator*()); }
    };

    // inlined everywhere in the original (from gameswf)
    FORCE_INLINE hash() : m_unk_0(NULL) {}
    FORCE_INLINE hash(const hash<T0, T1, T2> &other) : m_unk_0(NULL) { operator=(other); }
    FORCE_INLINE ~hash() throw() { clear(); }
    FORCE_INLINE int size() const { return m_unk_0 ? m_unk_0->m_unk_0 : 0; }
    FORCE_INLINE bool is_empty() const { return m_unk_0 == NULL || m_unk_0->m_unk_0 == 0; }
    FORCE_INLINE entry &E(int index) { return *(((entry *)(m_unk_0 + 1)) + index); }
    FORCE_INLINE const entry &E(int index) const { return *(((entry *)(m_unk_0 + 1)) + index); }
    FORCE_INLINE iterator begin()
    {
        if (m_unk_0 == NULL)
            return iterator(NULL, 0);
        int i = 0;
        while (i <= m_unk_0->m_unk_4 && (E(i).is_empty() || E(i).is_tombstone()))
            i++;
        return iterator(this, i);
    }
    FORCE_INLINE iterator end() { return iterator(NULL, 0); }
    FORCE_INLINE const_iterator begin() const { return const_cast<hash<T0, T1, T2> *>(this)->begin(); }
    FORCE_INLINE const_iterator end() const { return const_cast<hash<T0, T1, T2> *>(this)->end(); }

    // find_index, clear, set_raw_capacity, check_expand and add are functions of the program for nearly every type; the others only for some: bodies below
    HEADER_INLINE int find_index(const T0 &) const; // 0x40daa2
    HEADER_INLINE typename gameswf::hash<T0, T1, T2>::iterator find(const T0 &); // 0x40db72
    FORCE_INLINE const_iterator find(const T0 &key) const { return const_cast<hash<T0, T1, T2> *>(this)->find(key); }
    HEADER_INLINE bool get(const T0 &, T1 *) const; // 0x40dba8
    HEADER_INLINE void erase(const T0 &); // 0x40de1c
    HEADER_INLINE void erase(const typename gameswf::hash<T0, T1, T2>::iterator &); // 0x40dd84
    HEADER_INLINE void clear() throw(); // 0x40de66
    HEADER_INLINE void set_raw_capacity(int); // 0x40ded2
    HEADER_INLINE void check_expand(); // 0x40e024
    HEADER_INLINE void add(const T0 &, const T1 &); // 0x40e060
    HEADER_INLINE void set(const T0 &, const T1 &); // 0x40e1fe
    HEADER_INLINE T1 &operator[](const T0 &); // 0x3f9702
    HEADER_INLINE void operator=(const gameswf::hash<T0, T1, T2> &); // 0x40e294
    HEADER_INLINE void set_capacity(int); // 0x414584
    HEADER_INLINE int compute_hash(const T0 &) const; // 0x3f55c8

    table *m_unk_0; // +0x0 the entries follow behind it
};
#define GAMESWF_HASH template<typename T0, typename T1, typename T2> FORCE_INLINE
GAMESWF_HASH void hash<T0, T1, T2>::entry::clear()
{
    first.~T0();
    second.~T1();
    m_unk_0 = -2;
    m_unk_4 = 0;
}
GAMESWF_HASH void hash<T0, T1, T2>::entry::make_tombstone()
{
    first.~T0();
    second.~T1();
    m_unk_4 = -1;
}
GAMESWF_HASH typename hash<T0, T1, T2>::iterator hash<T0, T1, T2>::find(const T0 &key)
{
    const int index = find_index(key);
    return index >= 0 ? iterator(this, index) : iterator(NULL, 0);
}
GAMESWF_HASH bool hash<T0, T1, T2>::get(const T0 &key, T1 *value) const
{
    const int index = find_index(key);
    if (index < 0)
        return false;
    if (value)
        *value = E(index).second;
    return true;
}
GAMESWF_HASH void hash<T0, T1, T2>::set(const T0 &key, const T1 &value)
{
    const int index = find_index(key);
    if (index >= 0)
        E(index).second = value;
    else
        add(key, value);
}
GAMESWF_HASH T1 &hash<T0, T1, T2>::operator[](const T0 &key)
{
    int index = find_index(key);
    if (index < 0) {
        add(key, T1());
        index = find_index(key);
    }
    return E(index).second;
}
GAMESWF_HASH void hash<T0, T1, T2>::set_capacity(int count)
{
    if (count < size())
        count = size();
    set_raw_capacity(count * 3 / 2);
}
GAMESWF_HASH void hash<T0, T1, T2>::operator=(const hash<T0, T1, T2> &other)
{
    clear();
    if (!other.is_empty()) {
        set_capacity(other.size());
        for (const_iterator it = other.begin(); it != other.end(); ++it)
            add(it->first, it->second);
    }
}
GAMESWF_HASH void hash<T0, T1, T2>::erase(const iterator &position)
{
    if (position.is_end() || position.m_unk_0 != this)
        return;
    const int naturalIndex = position->m_unk_4 & m_unk_0->m_unk_4;
    if (position.m_unk_4 != naturalIndex) {
        entry *previous = &E(naturalIndex);
        while (previous->m_unk_0 != position.m_unk_4)
            previous = &E(previous->m_unk_0);
        previous->m_unk_0 = position->m_unk_0;
        position->clear();
    } else if (!position->is_end_of_chain())
        position->make_tombstone();
    else
        position->clear();
    --m_unk_0->m_unk_0;
}
GAMESWF_HASH void hash<T0, T1, T2>::erase(const T0 &key)
{
    const iterator it = find(key);
    if (it != end())
        erase(it);
}
#undef GAMESWF_HASH
}
