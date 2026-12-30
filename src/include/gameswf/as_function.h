#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_object.h"

namespace gameswf {
// size about 0x38 (never allocated alone)
struct as_function : gameswf::as_object {
    as_function(gameswf::player *player) : gameswf::as_object(player) {}
    HEADER_INLINE virtual ~as_function(); // slot +0x00 0x3fd74c
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3fd5fa
    HEADER_INLINE virtual const char *to_string(); // slot +0x0C 0x3fd71c
    HEADER_INLINE virtual const char *_typeof(); // slot +0x18 0x3fd614
    HEADER_INLINE virtual bool set_member(const gameswf::tu_stringi &, const gameswf::as_value &); // slot +0x1C 0x3fd96a
    HEADER_INLINE virtual bool get_member(const gameswf::tu_stringi &, gameswf::as_value *); // slot +0x20 0x3fd660
    HEADER_INLINE virtual void clear_refs(gameswf::hash<gameswf::as_object *, bool, gameswf::fixed_size_hash<gameswf::as_object *> > *, gameswf::as_object *); // slot +0x40 0x3fd898
    HEADER_INLINE virtual void this_alive(); // slot +0x44 0x3fdafa
    virtual void operator()(const gameswf::fn_call &) = 0; // slot +0x64

    gameswf::smart_ptr<gameswf::as_object> m_unk_38; // +0x38
};
}
SIZE_IS(gameswf::as_function, 0x3C); // estimated
AT(gameswf::as_function, m_unk_38, 0x38);
