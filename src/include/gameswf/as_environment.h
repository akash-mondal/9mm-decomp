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
#include "gameswf/weak_ptr.h"
#include "gameswf/tu_string.h"

namespace gameswf {
// size 0x6C
struct as_environment {
    struct frame_slot;
    // size about 0x20 (never allocated alone)
    struct frame_slot {
        frame_slot() : m_name(), m_as_value() {}
        HEADER_INLINE frame_slot(const gameswf::tu_string &, const gameswf::as_value &) throw(); // 0x3f6ec6
        HEADER_INLINE frame_slot(const gameswf::as_environment::frame_slot &); // 0x3fd7c8
        HEADER_INLINE ~frame_slot() throw(); // 0x403b4c

        gameswf::tu_string m_name; // +0x0
        gameswf::as_value m_as_value; // +0x14
    };
    HEADER_INLINE ~as_environment(); // 0x403dc4
    HEADER_INLINE as_environment(gameswf::player *); // 0x403e46
    HEADER_INLINE gameswf::as_value pop(); // 0x3ece64
    void set_target(gameswf::character *) throw(); // 0x3f5b3c
    gameswf::as_object *find_target(const gameswf::as_value &) const; // 0x3f5b4e
    FORCE_INLINE gameswf::as_object *find_target(const char *path) const { if (m_unk_50 != 0) return m_unk_50->find_target(path); return 0; }
    static bool parse_path(const gameswf::tu_string &, gameswf::tu_string *, gameswf::tu_string *); // 0x3f5b68
    int find_local(const gameswf::tu_string &, bool) const; // 0x3f5cb0
    bool get_member(const gameswf::tu_stringi &, gameswf::as_value *); // 0x3f5d40
    bool set_member(const gameswf::tu_stringi &, const gameswf::as_value &); // 0x3f5d6e
    void clear_refs(gameswf::hash<gameswf::as_object *, bool, gameswf::fixed_size_hash<gameswf::as_object *> > *, gameswf::as_object *); // 0x3f5d9c
    void add_local(const gameswf::tu_string &, const gameswf::as_value &) throw(); // 0x3f6064
    void declare_local(const gameswf::tu_string &); // 0x3f60ca
    void set_local(const gameswf::tu_string &, const gameswf::as_value &); // 0x3f6126
    void set_variable_raw(const gameswf::tu_string &, const gameswf::as_value &, const gameswf::array<gameswf::with_stack_entry> &); // 0x3f618c
    gameswf::character *get_target() const; // 0x3f62a0
    int set_variable(const gameswf::tu_string &, const gameswf::as_value &, const gameswf::array<gameswf::with_stack_entry> &); // 0x3f62d2
    void set_target(gameswf::as_value &, gameswf::character *); // 0x3f6434
    gameswf::as_value get_variable_raw(const gameswf::tu_string &, const gameswf::array<gameswf::with_stack_entry> &, int *) const; // 0x3f6550
    gameswf::character *load_file(const char *, const gameswf::as_value &); // 0x3f67f6
    gameswf::as_value get_variable(const gameswf::tu_string &, const gameswf::array<gameswf::with_stack_entry> &, int *) const; // 0x3f6c3a
    FORCE_INLINE void push(const gameswf::as_value &value) throw() { m_as_value.push_back(value); }
    template<typename T0> FORCE_INLINE void push(T0 value) throw() { m_as_value.push_back(value); }
    FORCE_INLINE void drop(int count) { m_as_value.resize(m_as_value.size() - count); }
    FORCE_INLINE gameswf::as_value &top(int dist) { return m_as_value[m_as_value.size() - 1 - dist]; }
    FORCE_INLINE gameswf::as_value &bottom(int index) { return m_as_value[index]; }
    FORCE_INLINE int get_top_index() const { return m_as_value.size() - 1; }
    FORCE_INLINE gameswf::as_value &local_register(int reg) { return m_unk_40[m_unk_40.size() - reg - 1]; }
    FORCE_INLINE gameswf::player *get_player() const { return m_smart_ptr_proxy.get_ptr(); }
    HEADER_INLINE void add_frame_barrier(); // 0x3fda06
    HEADER_INLINE gameswf::root *get_root() const; // 0x3fdb62

    gameswf::array<gameswf::as_value> m_as_value; // +0x0
    gameswf::as_value m_unk_10[4]; // +0x10 the global registers
    gameswf::array<gameswf::as_value> m_unk_40; // +0x40
    gameswf::smart_ptr<gameswf::as_object> m_unk_50; // +0x50
    gameswf::array<gameswf::as_environment::frame_slot> m_unk_54; // +0x54
    gameswf::weak_ptr<gameswf::player> m_smart_ptr_proxy; // +0x64 the player
};
}
SIZE_IS(gameswf::as_environment, 0x6C);
AT(gameswf::as_environment, m_as_value, 0x0);
AT(gameswf::as_environment, m_unk_10, 0x10);
AT(gameswf::as_environment, m_smart_ptr_proxy, 0x64);
SIZE_IS(gameswf::as_environment::frame_slot, 0x20); // estimated
AT(gameswf::as_environment::frame_slot, m_as_value, 0x14);
