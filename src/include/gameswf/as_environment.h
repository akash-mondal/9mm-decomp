#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/as_object.h"
#include "gameswf/as_value.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/smart_ptr_proxy.h"
#include "gameswf/tu_string.h"

namespace gameswf {
// size 0x6C
struct as_environment {
    struct frame_slot;
    // size about 0x20 (never allocated alone)
    struct frame_slot : gameswf::tu_string {
        frame_slot(const gameswf::tu_string &, const gameswf::as_value &); // 0x3f6ec6
        frame_slot(const gameswf::as_environment::frame_slot &); // 0x3fd7c8
        ~frame_slot(); // 0x403b4c

        gameswf::as_value m_as_value; // +0x14
    };
    ~as_environment(); // 0x403dc4
    as_environment(gameswf::player *); // 0x403e46
    gameswf::as_value pop(); // 0x3ece64
    void set_target(gameswf::character *); // 0x3f5b3c
    gameswf::character *find_target(const gameswf::as_value &) const; // 0x3f5b4e
    static bool parse_path(const gameswf::tu_string &, gameswf::tu_string *, gameswf::tu_string *); // 0x3f5b68
    int find_local(const gameswf::tu_string &, bool) const; // 0x3f5cb0
    bool get_member(const gameswf::tu_stringi &, gameswf::as_value *); // 0x3f5d40
    bool set_member(const gameswf::tu_stringi &, const gameswf::as_value &); // 0x3f5d6e
    void clear_refs(gameswf::hash<gameswf::as_object *, bool, gameswf::fixed_size_hash<gameswf::as_object *> > *, gameswf::as_object *); // 0x3f5d9c
    int add_local(const gameswf::tu_string &, const gameswf::as_value &); // 0x3f6064
    void declare_local(const gameswf::tu_string &); // 0x3f60ca
    void set_local(const gameswf::tu_string &, const gameswf::as_value &); // 0x3f6126
    void set_variable_raw(const gameswf::tu_string &, const gameswf::as_value &, const gameswf::array<gameswf::with_stack_entry> &); // 0x3f618c
    gameswf::as_object *get_target() const; // 0x3f62a0
    int set_variable(const gameswf::tu_string &, const gameswf::as_value &, const gameswf::array<gameswf::with_stack_entry> &); // 0x3f62d2
    int set_target(gameswf::as_value &, gameswf::character *); // 0x3f6434
    gameswf::as_value get_variable_raw(const gameswf::tu_string &, const gameswf::array<gameswf::with_stack_entry> &, int *) const; // 0x3f6550
    gameswf::generic_character *load_file(const char *, const gameswf::as_value &); // 0x3f67f6
    gameswf::as_value get_variable(const gameswf::tu_string &, const gameswf::array<gameswf::with_stack_entry> &, int *) const; // 0x3f6c3a
    int add_frame_barrier(); // 0x3fda06
    gameswf::root *get_root() const; // 0x3fdb62

    gameswf::as_value *m_as_value; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    bool m_unk_C; // +0xC
    char pad_D[3]; // +0xD
    bool m_unk_10; // +0x10
    bool m_unk_11; // +0x11
    gameswf::as_object *m_as_object; // +0x14
    char pad_18[4]; // +0x18
    bool m_unk_1C; // +0x1C
    bool m_unk_1D; // +0x1D
    char pad_1E[10]; // +0x1E
    bool m_unk_28; // +0x28
    bool m_unk_29; // +0x29
    char pad_2A[10]; // +0x2A
    bool m_unk_34; // +0x34
    bool m_unk_35; // +0x35
    char pad_36[10]; // +0x36
    gameswf::array<gameswf::as_value> m_unk_40; // +0x40
    gameswf::smart_ptr<gameswf::as_object> m_unk_50; // +0x50
    gameswf::array<gameswf::as_environment::frame_slot> m_unk_54; // +0x54
    gameswf::smart_ptr_proxy m_smart_ptr_proxy; // +0x64
};
}
SIZE_IS(gameswf::as_environment, 0x6C);
AT(gameswf::as_environment, m_as_value, 0x0);
AT(gameswf::as_environment, m_unk_1D, 0x1D);
AT(gameswf::as_environment, m_smart_ptr_proxy, 0x64);
SIZE_IS(gameswf::as_environment::frame_slot, 0x20); // estimated
AT(gameswf::as_environment::frame_slot, m_as_value, 0x14);
