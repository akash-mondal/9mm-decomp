#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size 0x28
struct tu_file {
    // inlined everywhere in the original (from gameswf); the files are little endian
    FORCE_INLINE int read_bytes(void *dst, int count) { return m_unk_8(dst, count, m_unk_0); }
    FORCE_INLINE int write_bytes(const void *src, int count) { return m_unk_C(src, count, m_unk_0); }
    FORCE_INLINE unsigned int read_le32() { unsigned int u; m_unk_8(&u, 4, m_unk_0); return u; }
    FORCE_INLINE unsigned short read_le16() { unsigned short u; m_unk_8(&u, 2, m_unk_0); return u; }
    FORCE_INLINE unsigned char read_byte() { unsigned char u; m_unk_8(&u, 1, m_unk_0); return u; }
    FORCE_INLINE void write_le32(unsigned int u) { m_unk_C(&u, 4, m_unk_0); }
    FORCE_INLINE void write_le16(unsigned short u) { m_unk_C(&u, 2, m_unk_0); }
    FORCE_INLINE void write_byte(unsigned char u) { m_unk_C(&u, 1, m_unk_0); }
    FORCE_INLINE float read_float32() { union { float f; unsigned int i; } u; u.i = read_le32(); return u.f; }
    FORCE_INLINE void write_float32(float value) { union { float f; unsigned int i; } u; u.f = value; write_le32(u.i); }
    FORCE_INLINE int get_position() const { return m_unk_18(m_unk_0); }
    FORCE_INLINE void set_position(int position) { m_unk_10(position, m_unk_0); }
    FORCE_INLINE void go_to_end() { m_unk_14(m_unk_0); }
    FORCE_INLINE bool get_eof() { return m_unk_1C(m_unk_0); }
    FORCE_INLINE int get_error() { return m_unk_24; }

    // real functions of the program
    tu_file(void *, int (*)(void *, int, void *), int (*)(const void *, int, void *), int (*)(int, void *), int (*)(void *), int (*)(const void *), bool (*)(void *), int (*)(void *)); // 0x4357c2
    tu_file(const char *, const char *); // 0x435800
    ~tu_file(); // 0x435bb6
    void read_fully(gameswf::membuf *, int); // 0x4358fa

    void *m_unk_0; // +0x0
    int m_unk_4; // +0x4
    int (*m_unk_8)(void *, int, void *); // +0x8
    int (*m_unk_C)(const void *, int, void *); // +0xC
    int (*m_unk_10)(int, void *); // +0x10
    int (*m_unk_14)(void *); // +0x14
    int (*m_unk_18)(const void *); // +0x18
    bool (*m_unk_1C)(void *); // +0x1C
    int (*m_unk_20)(void *); // +0x20
    int m_unk_24; // +0x24
};
}
SIZE_IS(gameswf::tu_file, 0x28);
AT(gameswf::tu_file, m_unk_0, 0x0);
AT(gameswf::tu_file, m_unk_14, 0x14);
AT(gameswf::tu_file, m_unk_24, 0x24);
