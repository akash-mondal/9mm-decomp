#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/as_object.h"
#include "gameswf/as_value.h"
#include "gameswf/tu_string.h"

namespace gameswf {
// size 0x5C
struct as_array : gameswf::as_object {
    HEADER_INLINE virtual ~as_array(); // slot +0x00 0x3d410c
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3d3ff2
    virtual const char *to_string(); // slot +0x0C 0x3d2d6c
    virtual bool set_member(const gameswf::tu_stringi &, const gameswf::as_value &); // slot +0x1C 0x3d2e0a
    virtual bool get_member(const gameswf::tu_stringi &, gameswf::as_value *); // slot +0x20 0x3d2e8e
    virtual bool set_member(int, const gameswf::as_value &); // slot +0x24 0x3d2bd2
    virtual bool get_member(int, gameswf::as_value *); // slot +0x28 0x3d2c26
    virtual void enumerate(gameswf::as_environment *) throw(); // slot +0x30 0x3d2b8e
    virtual void clear_refs(gameswf::hash<gameswf::as_object *, bool, gameswf::fixed_size_hash<gameswf::as_object *> > *, gameswf::as_object *); // slot +0x40 0x3d2c5e
    virtual void this_alive(); // slot +0x44 0x3d2ce6

    as_array(gameswf::player *); // 0x3d2afc
    void pop(gameswf::as_value *); // 0x3d2f56

    gameswf::tu_string m_tu_string; // +0x38
    gameswf::array<gameswf::as_value> m_unk_4C; // +0x4C
};
}
SIZE_IS(gameswf::as_array, 0x5C);
AT(gameswf::as_array, m_tu_string, 0x38);
AT(gameswf::as_array, m_unk_4C, 0x4C);
