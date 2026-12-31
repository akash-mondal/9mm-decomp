#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"

namespace gameswf {
// size 0x2C
struct stream {
    stream(gameswf::tu_file *, bool); // 0x4208cc
    ~stream(); // 0x420aba
    HEADER_INLINE int read_variable_count(); // 0x40668a
    float read_fixed(); // 0x42083e
    double read_double(); // 0x42087c
    void align(); // 0x4208a8
    int get_position(); // 0x4208b8
    signed char read_s8(); // 0x420934
    void set_position(int); // 0x420966
    int get_tag_end_position(); // 0x420988
    float read_float16(); // 0x42099a
    unsigned int read_u32(); // 0x4209fa
    float read_float(); // 0x420a2a
    unsigned short read_u16(); // 0x420a56
    short read_s16(); // 0x420a88
    unsigned char read_u8(); // 0x420aea
    int read_uint(int); // 0x420b1c
    int read_sint(int); // 0x420ba8
    bool read_bool(); // 0x420be0
    void close_tag(); // 0x420c04
    int open_tag(); // 0x420c52
    unsigned int read_vu32(); // 0x420ce4
    void read_string(gameswf::tu_string *); // 0x420e00
    void read_string_with_length(int, gameswf::tu_string *); // 0x420ecc
    void read_string_with_length(gameswf::tu_string *); // 0x420f9c

    bool m_unk_0; // +0x0
    gameswf::tu_file *m_tu_file; // +0x4
    unsigned char m_unk_8; // +0x8
    unsigned char m_unk_9; // +0x9
    gameswf::array<int> m_unk_C; // +0xC
    gameswf::array<char> m_unk_1C; // +0x1C
};
}
SIZE_IS(gameswf::stream, 0x2C);
AT(gameswf::stream, m_unk_0, 0x0);
AT(gameswf::stream, m_unk_9, 0x9);
AT(gameswf::stream, m_unk_1C, 0x1C);
