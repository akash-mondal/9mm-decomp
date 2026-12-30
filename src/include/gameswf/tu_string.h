#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

namespace gameswf {
int free_internal(void *, unsigned long);
// size 0x14
struct tu_string {
    tu_string()
    {
        unsigned char *storage = reinterpret_cast<unsigned char *>(this);
        storage[0] = 1;
        storage[1] = 0;
        m_unk_10 = 0x00ffffff;
    }
    ~tu_string()
    {
        if (reinterpret_cast<const unsigned char *>(this)[0] == 0xff) {
            free_internal(const_cast<char *>(m_unk_C), static_cast<unsigned long>(reinterpret_cast<const unsigned int &>(m_unk_0.Z)));
        }
    }

    const char *c_str() const
    {
        const unsigned char *storage = reinterpret_cast<const unsigned char *>(this);
        return storage[0] == 0xff ? m_unk_C
                                  : reinterpret_cast<const char *>(storage + 1);
    }

    tu_string(const char *); // 0x22574
    tu_string(const gameswf::tu_string &); // 0x1a29a8
    tu_string(const char *, int); // 0x3e1734
    int get_hashi() const; // 0x2236e
    void operator=(const gameswf::tu_string &); // 0x22504
    void operator=(const char *); // 0x1a2a1c
    void operator+=(char); // 0x3de086
    gameswf::tu_string operator+(const char *) const; // 0x3de0f4
    static int utf8_char_count(const char *, int); // 0x3e1278
    static gameswf::as_object *stricmp(const char *, const char *); // 0x3e12b0
    void resize(int); // 0x3e12ba
    static void encode_utf8_from_wchar(gameswf::tu_string *, const unsigned short *); // 0x3e13f6
    int append_wide_char(unsigned int); // 0x3e1400
    gameswf::tu_string utf8_to_upper() const; // 0x3e1472
    char utf8_char_at(int) const; // 0x3e14d6
    gameswf::tu_string utf8_substring(int, int) const; // 0x3e150c
    gameswf::tu_string utf8_to_lower() const; // 0x3e15a8
    void operator+=(const char *); // 0x3e16ca
    void operator+=(const gameswf::tu_string &); // 0x402aba
    void erase(int, int); // 0x42b49e
    void insert(int, char); // 0x42b664

    glitch::core::vector3df m_unk_0; // +0x0
    const char *m_unk_C; // +0xC
    int m_unk_10; // +0x10
};
}
SIZE_IS(gameswf::tu_string, 0x14);
AT(gameswf::tu_string, m_unk_0, 0x0);
AT(gameswf::tu_string, m_unk_10, 0x10);
