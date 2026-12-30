#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/as_object.h"
#include "gameswf/as_value.h"

namespace gameswf {
// size 0x68
struct as_timer : gameswf::as_object {
    virtual ~as_timer(); // slot +0x00 0x3e0544
    HEADER_INLINE virtual bool is(int) const; // slot +0x08 0x3e09d2
    virtual void clear_refs(gameswf::hash<gameswf::as_object *, bool, gameswf::fixed_size_hash<gameswf::as_object *> > *, gameswf::as_object *); // slot +0x40 0x3e0826
    virtual void advance(float); // slot +0x5C 0x3e0706

    as_timer(gameswf::as_value &, gameswf::as_value &, double, const gameswf::fn_call &, int); // 0x3e05d2
    void clear(); // 0x3e051a

    float m_unk_38; // +0x38
    gameswf::as_value m_unk_3C; // +0x3C
    gameswf::as_value m_unk_48; // +0x48
    float m_unk_54; // +0x54
    gameswf::array<gameswf::as_value> m_unk_58; // +0x58
};
}
SIZE_IS(gameswf::as_timer, 0x68);
AT(gameswf::as_timer, m_unk_38, 0x38);
AT(gameswf::as_timer, m_unk_48, 0x48);
AT(gameswf::as_timer, m_unk_58, 0x58);
