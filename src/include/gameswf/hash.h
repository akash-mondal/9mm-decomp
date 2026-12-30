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
    // size about 0x2C (never allocated alone), from gameswf::hash<gameswf::tu_stringi, gameswf::as_object::as_watch, gameswf::stringi_hash_functor<gameswf::tu_stringi> >::entry
    struct entry {
        entry(const typename gameswf::hash<T0, T1, T2>::entry &); // 0x40dc00
        entry(const T0 &, const T1 &, int, int); // 0x40dcb6
        void make_tombstone(); // 0x40dd0a
        void clear(); // 0x40dd44

        int m_unk_0; // +0x0
        int m_unk_4; // +0x4
        gameswf::tu_string m_tu_string; // +0x8
        int m_unk_1C; // +0x1C
        gameswf::as_value m_as_value; // +0x20
    };
    // size about 0x8 (never allocated alone), from gameswf::hash<gameswf::tu_stringi, gameswf::as_object::as_watch, gameswf::stringi_hash_functor<gameswf::tu_stringi> >::iterator
    struct iterator {

        int m_unk_0; // +0x0
        int m_unk_4; // +0x4
    };
    int find_index(const T0 &) const; // 0x40daa2
    gameswf::hash<T0, T1, T2> *find(const T0 &); // 0x40db72
    bool get(const T0 &, T1 *) const; // 0x40dba8
    void erase(const T0 &); // 0x40de1c
    void erase(const typename gameswf::hash<T0, T1, T2>::iterator &); // 0x40dd84
    void clear(); // 0x40de66
    void set_raw_capacity(int); // 0x40ded2
    void check_expand(); // 0x40e024
    void add(const T0 &, const T1 &); // 0x40e060
    void set(const T0 &, const T1 &); // 0x40e1fe
    int operator[](const T0 &); // 0x3f9702
    void operator=(const gameswf::hash<T0, T1, T2> &); // 0x40e294
    void set_capacity(int); // 0x414584
    int compute_hash(const T0 &) const; // 0x3f55c8

    int m_unk_0; // +0x0
};
}
