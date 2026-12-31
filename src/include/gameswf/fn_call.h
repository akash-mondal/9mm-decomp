#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/as_environment.h"
#include "gameswf/as_value.h"

namespace gameswf {
// size about 0x1C (never allocated alone)
struct fn_call {
    fn_call() {}
    // from gameswf; this_value is null_value or an object
    FORCE_INLINE fn_call(gameswf::as_value *result, const gameswf::as_value &this_value, gameswf::as_environment *env, int nargs, int first_arg, const char *name)
        : m_unk_0(result), m_unk_8(&this_value), m_as_environment(env), m_unk_10(nargs), m_unk_14(first_arg), m_unk_18(name) { m_as_object = this_value.to_object(); }

    HEADER_INLINE gameswf::root *get_root() const; // 0x3d9a24

    const gameswf::as_value &arg(int n) const { return m_as_environment->bottom(m_unk_14 - n); }

    gameswf::as_value *m_unk_0; // +0x0
    gameswf::as_object *m_as_object; // +0x4
    const gameswf::as_value *m_unk_8; // +0x8 the this value: number, string or boolean
    gameswf::as_environment *m_as_environment; // +0xC
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
    const char *m_unk_18; // +0x18 name of the called function
};
}
SIZE_IS(gameswf::fn_call, 0x1C); // estimated
AT(gameswf::fn_call, m_unk_0, 0x0);
AT(gameswf::fn_call, m_as_environment, 0xC);
AT(gameswf::fn_call, m_unk_14, 0x14);
