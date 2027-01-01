#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_object_interface.h"
#include "gameswf/as_value.h"
#include "gameswf/hash.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/smart_ptr_proxy.h"
#include "gameswf/string_pointer_hash_functor.h"
#include "gameswf/stringi_pointer.h"
#include "gameswf/weak_ptr.h"

namespace gameswf {
// size 0x38
struct as_object : gameswf::as_object_interface {
    struct as_watch;
    // size about 0x10 (never allocated alone)
    struct as_watch {

        FORCE_INLINE as_watch() : m_unk_0(NULL) {}

        gameswf::as_function *m_unk_0; // +0x0
        gameswf::as_value m_as_value; // +0x4 passed on to the function
    };
    virtual ~as_object(); // slot +0x00 0x40bde0
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x40d4f2
    HEADER_INLINE virtual const char *to_string(); // slot +0x0C 0x401f90
    virtual double to_number(); // slot +0x10 0x40b864
    HEADER_INLINE virtual bool to_bool(); // slot +0x14 0x401f9a
    HEADER_INLINE virtual const char *_typeof(); // slot +0x18 0x401fa4
    virtual bool set_member(const gameswf::tu_stringi &, const gameswf::as_value &); // slot +0x1C 0x40c2ea
    virtual bool get_member(const gameswf::tu_stringi &, gameswf::as_value *); // slot +0x20 0x40b908
    virtual bool set_member(int, const gameswf::as_value &); // slot +0x24 0x40b6f8
    virtual bool get_member(int, gameswf::as_value *); // slot +0x28 0x40b700
    virtual bool on_event(const gameswf::event_id &); // slot +0x2C 0x40c8e2
    virtual void enumerate(gameswf::as_environment *) throw(); // slot +0x30 0x40caa0
    virtual gameswf::as_object *get_proto() const; // slot +0x34 0x40b708
    virtual int watch(const gameswf::tu_string &, gameswf::as_function *, const gameswf::as_value &); // slot +0x38 0x40c210
    virtual int unwatch(const gameswf::tu_string &); // slot +0x3C 0x40be78
    virtual void clear_refs(gameswf::hash<gameswf::as_object *, bool, gameswf::fixed_size_hash<gameswf::as_object *> > *, gameswf::as_object *); // slot +0x40 0x40cb4a
    virtual void this_alive(); // slot +0x44 0x40d334
    virtual void copy_to(gameswf::as_object *); // slot +0x48 0x40bc96
    virtual void dump(gameswf::tu_string &); // slot +0x4C 0x40d038
    virtual int dump(); // slot +0x50 0x40c87a
    virtual gameswf::root *get_root() const; // slot +0x54 0x40ca5c
    HEADER_INLINE virtual gameswf::as_environment *get_environment(); // slot +0x58 0x401fae
    HEADER_INLINE virtual void advance(float); // slot +0x5C 0x413800
    HEADER_INLINE virtual void notify_set_member(const gameswf::tu_stringi &, const gameswf::as_value &); // slot +0x60 0x401fb6

    as_object(gameswf::player *); // 0x40ba2c
    void builtin_member(const gameswf::tu_stringi &, const gameswf::as_value &); // 0x40b6de
    void set_ctor(const gameswf::as_value &); // 0x40b714
    bool get_ctor(gameswf::as_value *) const; // 0x40b726
    bool is_instance_of(const gameswf::as_function *) const; // 0x40b75e
    gameswf::as_object *get_global() const; // 0x40bf6a
    gameswf::as_object *find_target(const char *); // 0x40bfae
    gameswf::as_object *find_target(const gameswf::as_value &); // 0x40c146
    gameswf::as_object *create_proto(const gameswf::as_value &); // 0x40cd5a

    gameswf::hash<gameswf::stringi_pointer, gameswf::as_value, gameswf::string_pointer_hash_functor<gameswf::stringi_pointer> > m_unk_C; // +0xC
    gameswf::as_value m_as_value; // +0x10
    gameswf::hash<gameswf::tu_stringi, gameswf::as_object::as_watch, gameswf::stringi_hash_functor<gameswf::tu_stringi> > *m_as_object; // +0x1C watched members
    gameswf::weak_ptr<gameswf::as_object> m_unk_20; // +0x20
    gameswf::smart_ptr<gameswf::as_object> m_proto; // +0x28
    gameswf::weak_ptr<gameswf::player> m_smart_ptr_proxy; // +0x2C
    int m_unk_34; // +0x34
};
}
SIZE_IS(gameswf::as_object, 0x38);
AT(gameswf::as_object, m_unk_C, 0xC);
AT(gameswf::as_object, m_unk_20, 0x20);
AT(gameswf::as_object, m_unk_34, 0x34);
SIZE_IS(gameswf::as_object::as_watch, 0x10); // estimated
AT(gameswf::as_object::as_watch, m_unk_0, 0x0);
AT(gameswf::as_object::as_watch, m_as_value, 0x4);
