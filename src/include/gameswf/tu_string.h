#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
void free_internal(void *, unsigned long);
// size 0x14
struct tu_string {
    // inlined everywhere in the original (from gameswf). Up to 14 characters are kept inside the object, from the second byte on.
    FORCE_INLINE tu_string() : m_unk_0(1) { m_unk_1[0] = 0; m_hash = 0xffffff; m_flag = 0; }
    FORCE_INLINE ~tu_string() { if (using_heap()) free_internal(m_unk_C, m_unk_8); }
    FORCE_INLINE bool using_heap() const { return m_onHeap == static_cast<char>(~0); }
FORCE_INLINE int size() const { return (using_heap() == false ? m_unk_0 : m_unk_4) - 1; }
    FORCE_INLINE int length() const { return size(); }
    FORCE_INLINE int utf8_length() const { return utf8_char_count(get_buffer(), length()); }
FORCE_INLINE char *get_buffer() { if (using_heap() == false) return m_unk_1; else return m_unk_C; }
FORCE_INLINE const char *get_buffer() const { if (m_unk_0 != -1) return m_unk_1; else return m_unk_C; }
    FORCE_INLINE const char *c_str() const { return const_cast<tu_string *>(this)->get_buffer(); }
    FORCE_INLINE operator const char *() const { return c_str(); }
    FORCE_INLINE bool operator==(const char *other) const { return strcmp(c_str(), other) == 0; }
    FORCE_INLINE bool operator!=(const char *other) const { return strcmp(c_str(), other) != 0; }
    FORCE_INLINE bool operator==(const tu_string &other) const { if (this == &other) return true; return strcmp(c_str(), other.c_str()) == 0; }
    FORCE_INLINE bool operator!=(const tu_string &other) const { return !(*this == other); }
    FORCE_INLINE bool operator<(const char *other) const { return strcmp(c_str(), other) < 0; }
    FORCE_INLINE bool operator<(const tu_string &other) const { return *this < other.c_str(); }
    FORCE_INLINE bool operator>(const char *other) const { return strcmp(c_str(), other) > 0; }
    FORCE_INLINE bool operator>(const tu_string &other) const { return *this > other.c_str(); }
    FORCE_INLINE char &operator[](int index) { if (using_heap() == false) return m_unk_1[index]; else return m_unk_C[index]; }
    FORCE_INLINE const char &operator[](int index) const { return (*const_cast<tu_string *>(this))[index]; }
    FORCE_INLINE const gameswf::tu_stringi &to_tu_stringi() const { return *reinterpret_cast<const gameswf::tu_stringi *>(this); }
    FORCE_INLINE void clear() { resize(0); }

    // real functions of the program
    HEADER_INLINE tu_string(const char *); // 0x22574
    HEADER_INLINE tu_string(const gameswf::tu_string &); // 0x1a29a8
    HEADER_INLINE tu_string(const char *, int); // 0x3e1734
    HEADER_INLINE int get_hashi() const; // 0x2236e
    HEADER_INLINE void operator=(const gameswf::tu_string &); // 0x22504
    HEADER_INLINE void operator=(const char *); // 0x1a2a1c
    HEADER_INLINE void operator+=(char); // 0x3de086
    HEADER_INLINE gameswf::tu_string operator+(const char *) const; // 0x3de0f4
    static int utf8_char_count(const char *, int); // 0x3e1278
    static int stricmp(const char *, const char *); // 0x3e12b0
    void resize(int); // 0x3e12ba
    static void encode_utf8_from_wchar(gameswf::tu_string *, const unsigned short *); // 0x3e13f6
    int append_wide_char(unsigned int); // 0x3e1400
    gameswf::tu_string utf8_to_upper() const; // 0x3e1472
    char utf8_char_at(int) const; // 0x3e14d6
    gameswf::tu_string utf8_substring(int, int) const; // 0x3e150c
    gameswf::tu_string utf8_to_lower() const; // 0x3e15a8
    HEADER_INLINE void operator+=(const char *); // 0x3e16ca
    HEADER_INLINE void operator+=(const gameswf::tu_string &); // 0x402aba
    HEADER_INLINE void erase(int, int); // 0x42b49e
    HEADER_INLINE void insert(int, char); // 0x42b664

    union {
        struct {
            char m_unk_0; // +0x0 size + 1, or -1 when the text is on the heap
            char m_unk_1[15]; // +0x1 the text, when it is not on the heap
        };
        struct {
            char m_onHeap; // +0x0 -1 when the text is on the heap
            int m_unk_4; // +0x4 heap: size + 1
            int m_unk_8; // +0x8 heap: capacity
            char *m_unk_C; // +0xC heap: text
        };
    };
    union {
        mutable unsigned int m_unk_10; // +0x10 hash and flag as one word
        struct {
            mutable unsigned int m_hash : 24; // 0xffffff when it is not computed yet
            mutable unsigned int m_flag : 1;
        };
    };
};
}
SIZE_IS(gameswf::tu_string, 0x14);
AT(gameswf::tu_string, m_unk_0, 0x0);
AT(gameswf::tu_string, m_unk_10, 0x10);
