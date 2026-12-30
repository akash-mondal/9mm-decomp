#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0xC (never allocated alone)
struct as_value {
    as_value(const gameswf::as_value &, const gameswf::as_value &); // 0x413e86
    as_value(const wchar_t *); // 0x42f426
    void operator/=(double); // 0x3ec93c
    void operator*=(double); // 0x3ec978
    void operator-=(double); // 0x3ec9b4
    void operator+=(double); // 0x3ec9f0
    void operator|=(int); // 0x3eca2c
    void operator&=(int); // 0x3eceb2
    void lsr(int); // 0x3ecee8
    void asr(int); // 0x3ecf5e
    void shl(int); // 0x3ecf96
    void operator^=(int); // 0x3ecfce
    gameswf::tu_string *to_tu_string() const; // 0x42b586
    gameswf::tu_string *get_property_target() const; // 0x42ecca
    void get_property(const gameswf::as_value &, gameswf::as_value *) const; // 0x42ed3c
    void set_property_target(gameswf::as_object *); // 0x42ed4e
    const char *to_string() const; // 0x42ed82
    gameswf::as_property *to_property() const; // 0x42eda0
    bool is_instance_of(const gameswf::as_function *) const; // 0x42ee3e
    bool is_function() const; // 0x42eefe
    gameswf::tu_string *to_function() const; // 0x42ef3e
    void drop_refs(); // 0x42f02c
    void set_string(gameswf::as_string *); // 0x42f0ac
    void set_tu_string(const gameswf::tu_string &); // 0x42f0e4
    void set_bool(bool); // 0x42f156
    void set_double(double); // 0x42f182
    void set_as_object(gameswf::as_object *); // 0x42f1be
    void set_as_c_function(void (*)(const gameswf::fn_call &)); // 0x42f206
    void set_string(const char *); // 0x42f37a
    double to_number() const; // 0x42f46e
    gameswf::tu_string *to_string(gameswf::tu_string &) const; // 0x42f58c
    const char *_typeof() const; // 0x42f730
    void operator=(const gameswf::as_value &); // 0x42f7c4
    void set_property(const gameswf::as_value &); // 0x42f9fc
    gameswf::tu_string *to_bool() const; // 0x42fa20
    int get_member(const gameswf::tu_string &, gameswf::as_value *); // 0x42fad8
    bool operator==(const gameswf::as_value &) const; // 0x42fbfe
    bool operator!=(const gameswf::as_value &) const; // 0x43001c

    unsigned char m_unk_0; // +0x0
    unsigned char m_unk_1; // +0x1
    gameswf::tu_string *m_tu_string; // +0x4
    gameswf::as_property *m_as_property; // +0x8
};
}
SIZE_IS(gameswf::as_value, 0xC); // estimated
AT(gameswf::as_value, m_unk_0, 0x0);
AT(gameswf::as_value, m_as_property, 0x8);
