#pragma once
#include "std.h"
#include "gameswf/ref_counted.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace gameswf {
// size about 0xC (never allocated alone)
struct as_value {
    FORCE_INLINE as_value() : m_unk_0(0), m_unk_1(0) {}
    FORCE_INLINE bool is_string() const { return m_unk_1 >= 3 && m_unk_1 <= 4; }
    FORCE_INLINE bool is_object() const { return m_unk_1 == 5; }
    FORCE_INLINE gameswf::as_object *to_object() const { return is_object() ? reinterpret_cast<gameswf::as_object *>(m_tu_string) : NULL; }
    FORCE_INLINE as_value(const gameswf::as_value &other) : m_unk_0(0), m_unk_1(0) { operator=(other); }
    FORCE_INLINE ~as_value() { drop_refs(); }
    // the original copies the number byte by byte (it is not aligned to 8)
    FORCE_INLINE double get_number() const { double value; __builtin_memcpy(&value, &m_number, sizeof(value)); return value; }
    HEADER_INLINE as_value(const gameswf::as_value &, const gameswf::as_value &); // 0x413e86
    as_value(const wchar_t *); // 0x42f426
    FORCE_INLINE as_value(as_object *obj) : m_unk_0(0), m_unk_1(5), m_tu_string(reinterpret_cast<tu_string *>(obj)) { if (obj) reinterpret_cast<ref_counted *>(obj)->add_ref(); }
    FORCE_INLINE explicit as_value(bool b) : m_unk_0(0), m_unk_1(1), m_bool(b) {}
    FORCE_INLINE explicit as_value(int v) : m_unk_0(0), m_unk_1(2) { double d = static_cast<double>(v); __builtin_memcpy(&m_number, &d, sizeof(d)); }
    FORCE_INLINE explicit as_value(float v) : m_unk_0(0), m_unk_1(2) { double d = static_cast<double>(v); __builtin_memcpy(&m_number, &d, sizeof(d)); }
    FORCE_INLINE explicit as_value(double v) : m_unk_0(0), m_unk_1(2) { __builtin_memcpy(&m_number, &v, sizeof(v)); }
    FORCE_INLINE explicit as_value(const char *s) : m_unk_0(0), m_unk_1(0) { set_string(s); }
    FORCE_INLINE explicit as_value(const tu_string *s) : m_unk_0(0), m_unk_1(3), m_tu_string(const_cast<tu_string *>(s)) { m_as_property = 0; }
    FORCE_INLINE as_value(gameswf::as_s_function *function) : m_unk_0(0), m_unk_1(0) { set_as_object(reinterpret_cast<gameswf::as_object *>(function)); }
    FORCE_INLINE bool is_undefined() const { return m_unk_1 == 0; }
    FORCE_INLINE bool is_number() const { if (m_unk_1 != 2) return false; const double number = get_number(); return number == number; }
    FORCE_INLINE bool is_property() const { return m_unk_1 == 6; }
    enum { DONT_ENUM = 1, DONT_DELETE = 2, READ_ONLY = 4 };
    FORCE_INLINE bool is_enum() const { return m_unk_0 & DONT_ENUM ? false : true; }
    FORCE_INLINE bool is_readonly() const { return m_unk_0 & READ_ONLY ? true : false; }
    FORCE_INLINE bool is_protected() const { return m_unk_0 & DONT_DELETE ? true : false; }
    FORCE_INLINE int get_flags() const { return m_unk_0; }
    FORCE_INLINE void set_flags(int flags) const { m_unk_0 = flags; }
    FORCE_INLINE void set_undefined() { drop_refs(); m_unk_1 = 0; }
    FORCE_INLINE int to_int() const { return static_cast<int>(to_number()); }
    FORCE_INLINE float to_float() const { return static_cast<float>(to_number()); }
    FORCE_INLINE void set_int(int value) { set_double(value); }
    FORCE_INLINE bool operator<(double value) const { return to_number() < value; }
    HEADER_INLINE void operator/=(double); // 0x3ec93c
    HEADER_INLINE void operator*=(double); // 0x3ec978
    HEADER_INLINE void operator-=(double); // 0x3ec9b4
    HEADER_INLINE void operator+=(double); // 0x3ec9f0
    HEADER_INLINE void operator|=(int); // 0x3eca2c
    HEADER_INLINE void operator&=(int); // 0x3eceb2
    HEADER_INLINE void lsr(int); // 0x3ecee8
    HEADER_INLINE void asr(int); // 0x3ecf5e
    HEADER_INLINE void shl(int); // 0x3ecf96
    HEADER_INLINE void operator^=(int); // 0x3ecfce
    HEADER_INLINE gameswf::tu_string *to_tu_string() const; // 0x42b586
    gameswf::tu_string *get_property_target() const; // 0x42ecca
    void get_property(const gameswf::as_value &, gameswf::as_value *) const; // 0x42ed3c
    void set_property_target(gameswf::as_object *); // 0x42ed4e
    const char *to_string() const; // 0x42ed82
    gameswf::as_property *to_property() const; // 0x42eda0
    bool is_instance_of(const gameswf::as_function *) const; // 0x42ee3e
    bool is_function() const; // 0x42eefe
    gameswf::as_function *to_function() const; // 0x42ef3e
    void drop_refs() throw(); // 0x42f02c
    void set_string(gameswf::as_string *); // 0x42f0ac
    void set_tu_string(const gameswf::tu_string &); // 0x42f0e4
    void set_bool(bool); // 0x42f156
    void set_double(double); // 0x42f182
    void set_as_object(gameswf::as_object *) throw(); // 0x42f1be
    void set_as_c_function(void (*)(const gameswf::fn_call &)); // 0x42f206
    void set_string(const char *); // 0x42f37a
    double to_number() const; // 0x42f46e
    const gameswf::tu_string &to_string(gameswf::tu_string &) const; // 0x42f58c
    const char *_typeof() const; // 0x42f730
    void operator=(const gameswf::as_value &) throw(); // 0x42f7c4
    void set_property(const gameswf::as_value &); // 0x42f9fc
    bool to_bool() const; // 0x42fa20
    bool get_member(const gameswf::tu_string &, gameswf::as_value *); // 0x42fad8
    bool operator==(const gameswf::as_value &) const; // 0x42fbfe
    bool operator!=(const gameswf::as_value &) const; // 0x43001c

    mutable char m_unk_0; // +0x0 flags: DONT_ENUM, DONT_DELETE, READ_ONLY
    char m_unk_1; // +0x1 type of the value: 0 undefined, 1 bool, 2 number, 3 and 4 string, 5 object, 6 property
    // which of these is valid depends on the type in m_unk_1
    union {
        gameswf::tu_string *m_tu_string; // +0x4 types 3 and 4
        bool m_bool; // +0x4 type 1
        double m_number; // +0x4 type 2
        gameswf::as_object *m_object; // +0x4 type 5
        struct {
            gameswf::as_object *m_property_target; // +0x4 type 6
            gameswf::as_property *m_as_property; // +0x8 type 6
        };
    };
};
}
SIZE_IS(gameswf::as_value, 0xC); // estimated
AT(gameswf::as_value, m_unk_0, 0x0);
AT(gameswf::as_value, m_as_property, 0x8);
